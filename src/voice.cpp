// Sprachassistent: Mikrofon, Aufweckwort, Ablauf mit der Assist-Pipeline von Home Assistant. Siehe voice.h.
#include "voice.h"

#if WITH_VOICE

#include <Arduino.h>
#include <Preferences.h>
#include <algorithm>
#include <mutex>

#include "driver/i2s_pdm.h"
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/task.h"

extern "C" {
#include "esp_wn_iface.h"
#include "esp_wn_models.h"
extern "C" const esp_wn_iface_t esp_sr_wakenet9_quantized;   // libwakenet.a, WakeNet 9 ("wn9_…")
#include "model_path.h"
}

#include "app_config.h"
#include "audio.h"
#include "generated/wn_model.h"
#include "ha.h"
#include "esph.h"
#include "i18n/i18n.h"

namespace {

std::mutex s_m;
VoiceCfg s_cfg;
VoiceInfo s_info;
volatile uint32_t s_ver = 1;
volatile bool s_task = false, s_trig = false, s_cancel = false;

// Ereignisse aus dem HA-Task (unter s_m), der Mikrofon-Task holt sie ab
struct Ev {
  bool wake = false, end = false, done = false, err = false;
  std::string url, err_code, err_msg;
} s_ev;

void set_state(uint8_t st, const char *status = nullptr) {
  std::lock_guard<std::mutex> l(s_m);
  s_info.state = st;
  if (status) s_info.status = status;
  s_ver++;
}

void on_event(const char *type, JsonObjectConst d) {
  std::lock_guard<std::mutex> l(s_m);
  if (!strcmp(type, "wake_word-end")) {
    if (!d["wake_word_output"].isNull()) s_ev.wake = true;
  } else if (!strcmp(type, "stt-vad-end")) {
    s_ev.end = true;
  } else if (!strcmp(type, "stt-end")) {
    s_info.heard = (const char *)(d["stt_output"]["text"] | "");
    s_ev.end = true;
    s_ver++;
  } else if (!strcmp(type, "intent-end")) {
    s_info.reply = (const char *)(d["intent_output"]["response"]["speech"]["plain"]["speech"] | "");
    s_ver++;
  } else if (!strcmp(type, "tts-end")) {
    s_ev.url = (const char *)(d["tts_output"]["url"] | "");
  } else if (!strcmp(type, "run-end")) {
    s_ev.done = true;
  } else if (!strcmp(type, "error")) {
    s_ev.err = true;
    s_ev.err_code = (const char *)(d["code"] | "");
    s_ev.err_msg = (const char *)(d["message"] | "");
  }
}

// Gesprochene Antwort (MP3) von Home Assistant holen; Besitz des Puffers geht an den Aufrufer
uint8_t *fetch_tts(const std::string &url_in, size_t &len) {
  len = 0;
  std::string url = url_in.compare(0, 4, "http") == 0 ? url_in : ha_http_base() + url_in;
  if (url.compare(0, 4, "http") != 0) return nullptr;
  esp_http_client_config_t cfg = {};
  cfg.url = url.c_str();
  cfg.timeout_ms = 8000;
  cfg.buffer_size = 4096;
  if (url.compare(0, 5, "https") == 0) cfg.crt_bundle_attach = esp_crt_bundle_attach;
  esp_http_client_handle_t c = esp_http_client_init(&cfg);
  if (!c) return nullptr;
  std::string auth = "Bearer " + ha_token();
  if (!ha_token().empty()) esp_http_client_set_header(c, "Authorization", auth.c_str());
  uint8_t *buf = nullptr;
  const size_t MAX = 2 * 1024 * 1024;
  if (esp_http_client_open(c, 0) == ESP_OK) {
    int64_t cl = esp_http_client_fetch_headers(c);
    if (esp_http_client_get_status_code(c) == 200 && cl <= (int64_t)MAX) {
      size_t cap = cl > 0 ? (size_t)cl : 128 * 1024;
      buf = (uint8_t *)heap_caps_malloc(cap, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
      while (buf) {
        if (len == cap) {
          if (cl > 0 || cap * 2 > MAX) break;
          uint8_t *nb = (uint8_t *)heap_caps_realloc(buf, cap * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
          if (!nb) break;
          buf = nb;
          cap *= 2;
        }
        int r = esp_http_client_read(c, (char *)buf + len, (int)(cap - len));
        if (r <= 0) break;
        len += r;
      }
    }
  }
  esp_http_client_close(c);
  esp_http_client_cleanup(c);
  if (buf && len < 64) {
    heap_caps_free(buf);
    buf = nullptr;
    len = 0;
  }
  return buf;
}

// Weg zu Home Assistant: Token (WebSocket) oder ESPHome-Satellit – beide liefern dieselben Ereignisse
bool v_esph(const VoiceCfg &c) { return c.via == VOICE_VIA_ESPHOME; }
bool v_ready(const VoiceCfg &c) { return v_esph(c) ? esph_voice_ready() : ha_connected(); }
bool v_start(const VoiceCfg &c, bool tts, bool wake, const char *phrase, HaVoiceCb cb) {
  return v_esph(c) ? esph_voice_start(wake, phrase, cb) : ha_voice_start(tts, wake, cb);
}
void v_audio(const VoiceCfg &c, const int16_t *pcm, size_t n) {
  if (v_esph(c)) esph_voice_audio(pcm, n);
  else ha_voice_audio(pcm, n);
}
void v_end(const VoiceCfg &c) {
  if (v_esph(c)) esph_voice_end();
  else ha_voice_end();
}
void v_cancel(const VoiceCfg &c) {
  if (v_esph(c)) esph_voice_cancel();
  else ha_voice_cancel();
}
bool v_active(const VoiceCfg &c) { return v_esph(c) ? esph_voice_active() : ha_voice_active(); }

std::string error_text(const std::string &code, const std::string &msg) {
  if (code == "stt-no-text-recognized") return tr("Ich habe nichts verstanden.");
  if (code == "stt-provider-missing" || code == "stt-provider-unsupported-metadata")
    return tr("In Home Assistant ist keine Spracherkennung eingerichtet.");
  if (code == "pipeline-not-found") return tr("In Home Assistant ist kein Sprachassistent eingerichtet.");
  if (code == "wake-provider-missing" || code == "wake-engine-missing")
    return tr("In Home Assistant ist keine Aufweckwort-Erkennung eingerichtet (openWakeWord).");
  if (code == "tts-not-supported") return tr("In Home Assistant ist keine Sprachausgabe eingerichtet.");
  if (code == "timeout") return tr("Zeit abgelaufen.");
  return msg.empty() ? std::string(tr("Fehler im Sprachassistenten")) : msg;
}

void task(void *) {
  // ---- Mikrofon: PDM auf I2S 0 (PDM-Empfang gibt es nur dort), 16 kHz mono
  i2s_chan_handle_t rx = nullptr;
  i2s_chan_config_t cc = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
  bool ok = i2s_new_channel(&cc, nullptr, &rx) == ESP_OK;
  if (ok) {
    i2s_pdm_rx_config_t pc = {};
    pc.clk_cfg = I2S_PDM_RX_CLK_DEFAULT_CONFIG(16000);
    pc.slot_cfg = I2S_PDM_RX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);
#if SOC_I2S_SUPPORTS_PDM_RX_HP_FILTER
    // Das Mikrofon ist sehr leise (gemessen 2026-11-27: Sprache nur ~10 % bei 30-facher Software-Verstaerkung):
    // schon beim Umrechnen PDM -> PCM anheben, die einstellbare Verstaerkung kommt obendrauf
    pc.slot_cfg.amplify_num = 8;
#endif
    pc.gpio_cfg.clk = (gpio_num_t)VOICE_PIN_CLK;
    pc.gpio_cfg.din = (gpio_num_t)VOICE_PIN_DIN;
    ok = i2s_channel_init_pdm_rx_mode(rx, &pc) == ESP_OK && i2s_channel_enable(rx) == ESP_OK;
  }
  if (!ok) {
    if (rx) i2s_del_channel(rx);
    set_state(VOICE_OFF, tr("Mikrofon lässt sich nicht starten"));
    log_e("Sprachassistent: Mikrofon (PDM, GPIO %d/%d) startet nicht", VOICE_PIN_CLK, VOICE_PIN_DIN);
    s_task = false;
    vTaskDelete(nullptr);
  }

  // ---- Aufweckwort am Display (nur in dieser Betriebsart geladen)
  const esp_wn_iface_t *wn = nullptr;
  model_iface_data_t *md = nullptr;
  int chunk = 512;
  uint8_t wake_mode = VOICE_WAKE_HA, word_idx = 0;
  {
    std::lock_guard<std::mutex> l(s_m);
    wake_mode = s_cfg.wake;
    word_idx = s_cfg.word;
  }
#if WN_MODEL_LEN > 0
  if (wake_mode == VOICE_WAKE_DEVICE) {
    static srmodel_list_t *models = nullptr;   // einmal einlesen (Liste zeigt in den Programmspeicher)
    if (!models) models = srmodel_load(WN_MODEL);
    if (word_idx >= WN_WORD_N) word_idx = 0;
    char *name = nullptr;
    for (int i = 0; models && i < models->num; i++)
      if (!strcmp(models->model_name[i], WN_WORDS[word_idx].id)) name = models->model_name[i];
    // Das Modell direkt ansprechen: esp_wn_handle_from_name() zoege auch WakeNet 9s/9l/10 und damit esp-dl
    // (rund 1,7 MB Programmspeicher) in die Firmware.
    if (name && strncmp(name, "wn9_", 4) == 0) wn = &esp_sr_wakenet9_quantized;
    if (wn) md = wn->create(name, DET_MODE_95);
    if (md) {
      chunk = wn->get_samp_chunksize(md);
      std::lock_guard<std::mutex> l(s_m);
      s_info.word = WN_WORDS[word_idx].word;
    } else {
      log_e("Sprachassistent: Aufweckwort-Modell laesst sich nicht laden");
    }
  }
#endif
  if (chunk < 160 || chunk > 2048) chunk = 512;
  uint8_t strict_set = 0;   // zuletzt ans Modell gegebene Stufe (0 = Vorgabe)
  int16_t *buf = (int16_t *)heap_caps_malloc(chunk * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

  uint8_t state = VOICE_IDLE;
  uint32_t t0 = millis(), last_try = 0, show_ms = 0, read_fail = 0;
  bool playing = false, pend_trig = false;
  set_state(VOICE_IDLE, wake_mode == VOICE_WAKE_DEVICE ? (md ? tr("Bereit – wartet auf das Aufweckwort") : tr("Aufweckwort-Modell fehlt"))
                                                         : tr("Bereit"));
  auto fail = [&](const std::string &text) {
    {
      std::lock_guard<std::mutex> l(s_m);
      s_info.error = text;
      s_info.state = VOICE_ERROR;
      s_ver++;
    }
    state = VOICE_ERROR;
    t0 = millis();
  };
  auto begin = [&]() {   // direkt zuhoeren (Aufweckwort am Display erkannt bzw. von Hand gestartet)
    VoiceCfg c = voice_cfg();
    {
      std::lock_guard<std::mutex> l(s_m);
      s_ev = Ev();
      s_info.heard.clear();
      s_info.reply.clear();
      s_info.error.clear();
    }
    if (!v_start(c, c.speak && audio_cfg().on, false, wake_mode == VOICE_WAKE_DEVICE ? voice_word_name(word_idx) : "", on_event)) {
      fail(v_esph(c) ? tr("Home Assistant hat das Display (ESPHome) nicht als Sprach-Satellit verbunden.")
                     : tr("Home Assistant ist nicht verbunden."));
      return;
    }
    state = VOICE_LISTEN;
    t0 = millis();
    set_state(VOICE_LISTEN);
  };

  while (buf) {
    VoiceCfg c = voice_cfg();
    if (!c.on || c.wake != wake_mode || (wake_mode == VOICE_WAKE_DEVICE && c.word != word_idx)) break;   // ausgeschaltet oder Betriebsart gewechselt: Task endet (und startet neu)
    if (md && c.strict != strict_set) {
      static const float THR[] = {0, 0.70f, 0.80f, 0.90f, 0.95f, 0.98f};
      strict_set = c.strict;
      if (strict_set == 0) wn->reset_det_threshold(md);
      else wn->set_det_threshold(md, THR[strict_set], 1);
    }
    size_t got = 0;
    if (i2s_channel_read(rx, buf, (size_t)chunk * 2, &got, pdMS_TO_TICKS(300)) != ESP_OK || got < (size_t)chunk * 2) {
      if (++read_fail == 20) set_state(state, tr("Mikrofon liefert keine Daten"));
      continue;
    }
    read_fail = 0;
    // Verstaerken (mit Begrenzung) und Pegel messen
    int peak = 0;
    for (int i = 0; i < chunk; i++) {
      int32_t v = (int32_t)buf[i] * c.gain;
      v = v > 32767 ? 32767 : v < -32768 ? -32768 : v;
      buf[i] = (int16_t)v;
      int a = v < 0 ? -v : v;
      if (a > peak) peak = a;
    }
    Ev ev;
    bool trig, cancel;
    {
      std::lock_guard<std::mutex> l(s_m);
      int lv = peak * 100 / 32767;
      s_info.level = lv > s_info.level ? lv : (s_info.level * 7 + lv) / 8;   // schnell rauf, langsam runter
      ev = s_ev;
      s_ev.wake = s_ev.end = s_ev.done = s_ev.err = false;
      trig = s_trig;
      cancel = s_cancel;
      s_trig = s_cancel = false;
    }
    uint32_t now = millis();
    bool speaking = audio_speaking();
    if (cancel && state != VOICE_IDLE) {
      v_cancel(c);
      state = VOICE_IDLE;
      set_state(VOICE_IDLE);
      continue;
    }
    if (ev.err && (state == VOICE_LISTEN || state == VOICE_THINK)) {
      fail(error_text(ev.err_code, ev.err_msg));
      continue;
    }
    switch (state) {
      case VOICE_IDLE:
        if (wake_mode == VOICE_WAKE_DEVICE) {
          bool hit = trig;
          if (!hit && md && !speaking) hit = wn->detect(md, buf) == WAKENET_DETECTED;
          if (hit) begin();
        } else {
          // Aufweckwort in Home Assistant: laufend Ton senden, HA meldet "wake_word-end"
          if (trig) pend_trig = true;
          if (!v_active(c)) {
            if (pend_trig) {
              pend_trig = false;
              begin();
            } else if (v_ready(c) && !speaking && now - last_try > 2000) {
              last_try = now;
              {
                std::lock_guard<std::mutex> l(s_m);
                s_ev = Ev();
              }
              v_start(c, c.speak && audio_cfg().on, true, "", on_event);
            }
          } else if (pend_trig) {
            v_cancel(c);   // laufende Aufweck-Anfrage beenden, dann direkt zuhoeren
          } else if (!speaking) {
            v_audio(c, buf, chunk);
          }
          if (ev.err && ev.err_code != "wake-word-timeout" && ev.err_code != "timeout" && ev.err_code != "disconnected") {
            std::lock_guard<std::mutex> l(s_m);
            s_info.status = error_text(ev.err_code, ev.err_msg);
            s_ver++;
          }
          if (ev.wake) {
            {
              std::lock_guard<std::mutex> l(s_m);
              s_info.heard.clear();
              s_info.reply.clear();
              s_info.error.clear();
              s_info.status = tr("Bereit");
            }
            state = VOICE_LISTEN;
            t0 = now;
            set_state(VOICE_LISTEN);
          }
        }
        break;
      case VOICE_LISTEN:
        v_audio(c, buf, chunk);
        if (ev.end || now - t0 > 15000) {
          v_end(c);
          state = VOICE_THINK;
          t0 = now;
          set_state(VOICE_THINK);
        }
        break;
      case VOICE_THINK:
        if (ev.done) {
          std::string url, reply;
          {
            std::lock_guard<std::mutex> l(s_m);
            url = s_ev.url;
            reply = s_info.reply;
          }
          playing = false;
          if (c.speak && !url.empty() && audio_cfg().on) {
            size_t len = 0;
            uint8_t *mp3 = fetch_tts(url, len);
            if (mp3) {
              if (audio_play_mem(mp3, len)) playing = true;
              else heap_caps_free(mp3);
            }
          }
          if (reply.empty() && !playing) {
            state = VOICE_IDLE;
            set_state(VOICE_IDLE);
          } else {
            show_ms = (uint32_t)std::min<size_t>(15000, std::max<size_t>(4000, reply.size() * 70));
            state = VOICE_SPEAK;
            t0 = millis();
            set_state(VOICE_SPEAK);
          }
        } else if (now - t0 > 40000) {
          v_cancel(c);
          fail(tr("Keine Antwort von Home Assistant."));
        }
        break;
      case VOICE_SPEAK:
        if (playing ? (!speaking && now - t0 > 1200) : now - t0 > show_ms) {
          state = VOICE_IDLE;
          set_state(VOICE_IDLE);
        }
        break;
      case VOICE_ERROR:
        if (now - t0 > 4500) {
          state = VOICE_IDLE;
          set_state(VOICE_IDLE);
        }
        break;
      default:
        break;
    }
  }
  ha_voice_cancel();
  esph_voice_cancel();
  if (md) wn->destroy(md);
  heap_caps_free(buf);
  i2s_channel_disable(rx);
  i2s_del_channel(rx);
  bool again;
  {
    std::lock_guard<std::mutex> l(s_m);
    s_info.state = VOICE_OFF;
    s_info.level = 0;
    s_info.status = tr("Ausgeschaltet");
    s_ver++;
    again = s_cfg.on;   // nur die Betriebsart wurde gewechselt
    s_task = false;
  }
  if (again) voice_set_cfg(voice_cfg());
  vTaskDelete(nullptr);
}

void start_task() {
  std::lock_guard<std::mutex> l(s_m);
  if (s_task || !s_cfg.on) return;
  s_task = true;
  // WakeNet und der HTTP-Abruf der Antwort brauchen Platz auf dem Stapel
  if (xTaskCreatePinnedToCore(task, "voice", 12288, nullptr, 5, nullptr, 1) != pdPASS) s_task = false;
}

}  // namespace

void voice_begin() {
  Preferences p;
  if (p.begin("voice", true)) {
    s_cfg.on = p.getBool("on", false);
    s_cfg.wake = p.getUChar("wake", VOICE_WAKE_DEVICE) ? VOICE_WAKE_HA : VOICE_WAKE_DEVICE;
    s_cfg.gain = (uint8_t)constrain((int)p.getUChar("gain", 8), 1, 30);
    s_cfg.speak = p.getBool("speak", true);
    s_cfg.via = p.getUChar("via", VOICE_VIA_TOKEN) ? VOICE_VIA_ESPHOME : VOICE_VIA_TOKEN;
    s_cfg.strict = (uint8_t)constrain((int)p.getUChar("strict", 0), 0, 5);
    String w = p.getString("word", "");   // als Kennung gespeichert: bleibt richtig, wenn Woerter dazukommen
    for (int i = 0; i < voice_word_count(); i++)
      if (w == voice_word_id(i)) s_cfg.word = (uint8_t)i;
    p.end();
  }
  s_info.status = tr("Ausgeschaltet");
  s_info.word = voice_word_name(s_cfg.word);
  start_task();
}

VoiceCfg voice_cfg() {
  std::lock_guard<std::mutex> l(s_m);
  return s_cfg;
}

int voice_word_count() { return WN_WORD_N; }
const char *voice_word_name(int i) {
#if WN_WORD_N > 0
  if (i >= 0 && i < WN_WORD_N) return WN_WORDS[i].word;
#endif
  return "";
}
const char *voice_word_id(int i) {
#if WN_WORD_N > 0
  if (i >= 0 && i < WN_WORD_N) return WN_WORDS[i].id;
#endif
  return "";
}

void voice_set_cfg(const VoiceCfg &in) {
  VoiceCfg c = in;
  c.gain = (uint8_t)constrain((int)c.gain, 1, 30);
  if (c.strict > 5) c.strict = 5;
  if (c.word >= voice_word_count()) c.word = 0;
  c.wake = c.wake ? VOICE_WAKE_HA : VOICE_WAKE_DEVICE;
  c.via = c.via ? VOICE_VIA_ESPHOME : VOICE_VIA_TOKEN;
  bool changed, sat;
  {
    std::lock_guard<std::mutex> l(s_m);
    changed = c.on != s_cfg.on || c.wake != s_cfg.wake || c.gain != s_cfg.gain || c.speak != s_cfg.speak || c.via != s_cfg.via ||
              c.strict != s_cfg.strict || c.word != s_cfg.word;
    // ESPHome: Home Assistant liest beim Verbinden, ob das Display Sprach-Satellit ist – dann neu verbinden lassen
    sat = c.on != s_cfg.on || c.via != s_cfg.via || c.wake != s_cfg.wake || c.word != s_cfg.word;
    if (c.word != s_cfg.word) s_info.word = voice_word_name(c.word);
    s_cfg = c;
    s_ver++;
  }
  if (changed) {
    Preferences p;
    if (p.begin("voice", false)) {
      p.putBool("on", c.on);
      p.putUChar("wake", c.wake);
      p.putUChar("gain", c.gain);
      p.putBool("speak", c.speak);
      p.putUChar("via", c.via);
      p.putUChar("strict", c.strict);
      p.putString("word", voice_word_id(c.word));
      p.end();
    }
  }
  if (sat) esph_refresh();
  start_task();
}

VoiceInfo voice_info() {
  std::lock_guard<std::mutex> l(s_m);
  VoiceInfo i = s_info;
  i.ver = s_ver;
  return i;
}
uint32_t voice_version() { return s_ver; }
void voice_trigger() { s_trig = true; }
void voice_cancel() { s_cancel = true; }

#endif   // WITH_VOICE
