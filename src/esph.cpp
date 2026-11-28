// ESPHome-kompatible Schnittstelle. Siehe esph.h.
// Rahmen (unverschluesselt): 0x00, Laenge (varint), Nachrichtentyp (varint), Inhalt (Protocol Buffers).
// Nachrichtennummern und Felder nach api.proto aus aioesphomeapi (MIT).
#include "esph.h"

#if WITH_ESPH

#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <math.h>
#include <algorithm>
#include <mutex>
#include <vector>

#include "lwip/sockets.h"
#include "mdns.h"

#include "app_config.h"
#include "audio.h"
#include "i18n/i18n.h"
#include "net.h"
#include "settings.h"
#include "voice.h"

namespace {

const uint16_t PORT = 6053;
const char *ESPH_VERSION = "2025.11.0";   // so meldet sich das Geraet bei Home Assistant
const uint32_t MP_KEY = 0x6F736D70;       // Kennung der Media-Player-Entitaet ("osmp")

// Nachrichtennummern (api.proto)
enum : uint32_t {
  M_HELLO_REQ = 1, M_HELLO_RESP = 2, M_AUTH_REQ = 3, M_AUTH_RESP = 4, M_DISC_REQ = 5, M_DISC_RESP = 6, M_PING_REQ = 7,
  M_PING_RESP = 8, M_INFO_REQ = 9, M_INFO_RESP = 10, M_LIST_REQ = 11, M_LIST_DONE = 19, M_SUB_STATES = 20,
  M_LIST_MP = 63, M_MP_STATE = 64, M_MP_CMD = 65, M_VA_SUB = 89, M_VA_REQ = 90, M_VA_RESP = 91, M_VA_EVENT = 92,
  M_VA_AUDIO = 106, M_VA_ANNOUNCE = 119, M_VA_ANNOUNCE_DONE = 120, M_VA_CFG_REQ = 121, M_VA_CFG_RESP = 122, M_VA_SET_CFG = 123,
};

// ---------------------------------------------------------------- Protocol Buffers (nur was gebraucht wird)
struct Pb {
  std::string d;
  void varint(uint64_t v) {
    while (v >= 0x80) {
      d += (char)(v | 0x80);
      v >>= 7;
    }
    d += (char)v;
  }
  void key(int f, int wt) { varint((uint64_t)f << 3 | wt); }
  void u32(int f, uint32_t v) {
    if (!v) return;
    key(f, 0);
    varint(v);
  }
  void boolean(int f, bool v) {
    if (!v) return;
    key(f, 0);
    varint(1);
  }
  void str(int f, const std::string &s) {
    if (s.empty()) return;
    key(f, 2);
    varint(s.size());
    d += s;
  }
  void bytes(int f, const uint8_t *p, size_t n) {
    key(f, 2);
    varint(n);
    d.append((const char *)p, n);
  }
  void fixed32(int f, uint32_t v) {
    key(f, 5);
    for (int i = 0; i < 4; i++) d += (char)(v >> (8 * i));
  }
  void flt(int f, float v) {
    uint32_t u;
    memcpy(&u, &v, 4);
    if (u) fixed32(f, u);
  }
  void sub(int f, const Pb &o) {
    key(f, 2);
    varint(o.d.size());
    d += o.d;
  }
};

struct PbField {
  int f = 0, wt = 0;
  uint64_t v = 0;
  const uint8_t *p = nullptr;
  size_t len = 0;
  std::string s() const { return std::string((const char *)p, len); }
  float fl() const {
    uint32_t u = (uint32_t)v;
    float x;
    memcpy(&x, &u, 4);
    return x;
  }
};

bool rd_varint(const uint8_t *p, size_t n, size_t &i, uint64_t &out) {
  out = 0;
  for (int sh = 0; sh < 64; sh += 7) {
    if (i >= n) return false;
    uint8_t b = p[i++];
    out |= (uint64_t)(b & 0x7F) << sh;
    if (!(b & 0x80)) return true;
  }
  return false;
}

template <typename F>
bool pb_each(const uint8_t *p, size_t n, F fn) {
  size_t i = 0;
  while (i < n) {
    uint64_t k;
    if (!rd_varint(p, n, i, k)) return false;
    PbField x;
    x.f = (int)(k >> 3);
    x.wt = (int)(k & 7);
    if (x.wt == 0) {
      if (!rd_varint(p, n, i, x.v)) return false;
    } else if (x.wt == 1) {
      if (i + 8 > n) return false;
      memcpy(&x.v, p + i, 8);
      i += 8;
    } else if (x.wt == 2) {
      uint64_t l;
      if (!rd_varint(p, n, i, l) || i + l > n) return false;
      x.p = p + i;
      x.len = (size_t)l;
      i += (size_t)l;
    } else if (x.wt == 5) {
      if (i + 4 > n) return false;
      uint32_t u;
      memcpy(&u, p + i, 4);
      x.v = u;
      i += 4;
    } else {
      return false;
    }
    fn(x);
  }
  return true;
}

// ---------------------------------------------------------------- Zustand
std::mutex s_m;
bool s_on = false;
volatile bool s_task = false, s_refresh = false;
bool s_connected = false, s_voice_sub = false, s_states_sub = false;
std::string s_status = "Ausgeschaltet", s_client;

// Sprach-Anfrage (Zugriff unter s_m; gesendet wird nur im Task)
struct Voice {
  bool want_start = false, wake = false, pending = false, active = false, want_end = false, end_sent = false,
       want_abort = false;
  std::string phrase;
  HaVoiceCb cb;
  std::vector<uint8_t> audio;
};
Voice s_v;
const size_t VOICE_BUF_MAX = 160 * 1024;

// Ansage aus Home Assistant (nur im Task)
bool s_ann = false, s_ann_started = false, s_ann_conv = false;
uint32_t s_ann_ms = 0;

int s_cl = -1;
uint32_t s_last_rx = 0;

void set_status(const char *s) {
  std::lock_guard<std::mutex> l(s_m);
  s_status = s;
}

std::string mac_str() {
  String m = WiFi.macAddress();
  if (m.length() != 17 || m == "00:00:00:00:00:00") {
    uint64_t e = ESP.getEfuseMac();
    char b[18];
    snprintf(b, sizeof(b), "%02X:%02X:%02X:%02X:%02X:%02X", (int)(e & 0xFF), (int)(e >> 8 & 0xFF), (int)(e >> 16 & 0xFF),
             (int)(e >> 24 & 0xFF), (int)(e >> 32 & 0xFF), (int)(e >> 40 & 0xFF));
    return b;
  }
  return m.c_str();
}
std::string dev_name() {
  std::string h = settings_copy().hostname.c_str();
  return h.empty() ? std::string(DEFAULT_HOSTNAME) : h;
}

bool voice_here() {   // Sprach-Satellit anbieten: Sprachassistent an und ueber ESPHome
  VoiceCfg c = voice_cfg();
  return c.on && c.via == VOICE_VIA_ESPHOME;
}

// ---------------------------------------------------------------- Senden (nur im Task)
void close_client();

bool send_msg(uint32_t type, const Pb &m) {
  if (s_cl < 0) return false;
  Pb h;
  h.d += (char)0;
  h.varint(m.d.size());
  h.varint(type);
  std::string f = h.d + m.d;
  size_t off = 0;
  while (off < f.size()) {
    int r = send(s_cl, f.data() + off, f.size() - off, 0);
    if (r <= 0) {
      close_client();
      return false;
    }
    off += r;
  }
  return true;
}

void send_device_info() {
  Pb m;
  std::string name = dev_name();
  m.str(2, name);
  m.str(3, mac_str());
  m.str(4, ESPH_VERSION);
  m.str(5, std::string(__DATE__) + ", " + __TIME__);
  m.str(6, "CrowPanel Advanced 7\" (ESP32-P4)");
  m.str(8, "cyclemat.open-simple-ha");
  m.str(9, FW_VERSION);
  m.u32(10, 80);
  m.str(12, "Elecrow");
  m.str(13, FW_NAME);
  // Sprach-Satellit: Assistent (1) | Ton ueber die API (4) | Ansagen (16) | Gespraech starten (32)
  if (voice_here()) m.u32(17, 1 | 4 | 16 | 32);
  send_msg(M_INFO_RESP, m);
}

void send_entities() {
  Pb m;
  m.str(1, "lautsprecher");
  m.fixed32(2, MP_KEY);
  m.str(3, "Lautsprecher");
  m.str(5, "mdi:speaker");
  m.boolean(8, true);   // Pause
  Pb f1;                // Musik: MP3 44,1 kHz Stereo (Home Assistant rechnet Streams passend um)
  f1.str(1, "mp3");
  f1.u32(2, 44100);
  f1.u32(3, 2);
  f1.u32(5, 2);
  m.sub(9, f1);
  Pb f2;                // Ansagen: MP3 22,05 kHz Mono
  f2.str(1, "mp3");
  f2.u32(2, 22050);
  f2.u32(3, 1);
  f2.u32(4, 1);
  f2.u32(5, 2);
  m.sub(9, f2);
  // Pause, Lautstaerke setzen/stumm, Medien abspielen, Stopp, Abspielen, Ansagen
  m.u32(11, (1u << 0) | (1u << 2) | (1u << 3) | (1u << 9) | (1u << 12) | (1u << 14) | (1u << 20));
  send_msg(M_LIST_MP, m);
  send_msg(M_LIST_DONE, Pb());
}

uint32_t s_mp_sig = 0;
bool s_muted = false;
int s_vol_before_mute = 40;

void send_mp_state(bool force) {
  if (!s_states_sub) return;
  AudioState st = audio_state();
  AudioCfg c = audio_cfg();
  uint32_t state = audio_speaking() ? 4 : st.playing ? 2 : st.paused ? 3 : 1;
  uint32_t sig = state * 1000 + c.vol * 2 + s_muted;
  if (!force && sig == s_mp_sig) return;
  s_mp_sig = sig;
  Pb m;
  m.fixed32(1, MP_KEY);
  m.u32(2, state);
  m.flt(3, c.vol / 100.0f);
  m.boolean(4, s_muted);
  send_msg(M_MP_STATE, m);
}

void ensure_audio_on() {
  AudioCfg c = audio_cfg();
  if (!c.on) {
    c.on = true;   // Home Assistant will etwas abspielen: Tonausgabe einschalten
    audio_set_cfg(c);
  }
}

void handle_mp_cmd(const uint8_t *p, size_t n) {
  bool has_cmd = false, has_vol = false, has_url = false, ann = false;
  uint32_t cmd = 0;
  float vol = 0;
  std::string url;
  pb_each(p, n, [&](const PbField &x) {
    if (x.f == 2) has_cmd = x.v;
    if (x.f == 3) cmd = (uint32_t)x.v;
    if (x.f == 4) has_vol = x.v;
    if (x.f == 5) vol = x.fl();
    if (x.f == 6) has_url = x.v;
    if (x.f == 7) url = x.s();
    if (x.f == 9) ann = x.v;
  });
  if (has_vol) {
    ensure_audio_on();
    audio_set_volume((int)lroundf(vol * 100));
    s_muted = false;
  }
  if (has_url && !url.empty()) {
    ensure_audio_on();
    audio_play_url(url, ann);
  }
  if (has_cmd) {
    AudioState st = audio_state();
    switch (cmd) {
      case 0:   // Abspielen
        if (st.paused) audio_toggle();
        break;
      case 1:   // Pause
        if (st.playing) audio_toggle();
        break;
      case 2:   // Stopp
        audio_stop();
        break;
      case 3:   // stumm
        if (!s_muted) {
          s_vol_before_mute = audio_cfg().vol;
          audio_set_volume(0);
          s_muted = true;
        }
        break;
      case 4:   // laut
        if (s_muted) {
          audio_set_volume(s_vol_before_mute);
          s_muted = false;
        }
        break;
      case 5:
        audio_toggle();
        break;
      case 6:
        audio_set_volume(std::min(100, audio_cfg().vol + 10));
        break;
      case 7:
        audio_set_volume(std::max(0, audio_cfg().vol - 10));
        break;
      default:
        break;
    }
  }
  send_mp_state(true);
}

void handle_announce(const uint8_t *p, size_t n) {
  std::string media, pre;
  bool conv = false;
  pb_each(p, n, [&](const PbField &x) {
    if (x.f == 1) media = x.s();
    if (x.f == 3) pre = x.s();
    if (x.f == 4) conv = x.v;
  });
  ensure_audio_on();
  if (!pre.empty()) audio_tone(AUDIO_TONE_GONG);   // Vorgong (statt der Datei aus HA)
  bool ok = !media.empty() && audio_play_url(media, true);
  s_ann = true;
  s_ann_started = ok;
  s_ann_conv = conv;
  s_ann_ms = millis();
}

void voice_cfg_resp() {
  Pb m;
  if (voice_cfg().wake == VOICE_WAKE_DEVICE) {
    // alle eingebauten Woerter anbieten, das eingestellte ist aktiv (HA kann umstellen: M_VA_SET_CFG)
    for (int i = 0; i < voice_word_count(); i++) {
      Pb w;
      w.str(1, voice_word_id(i));
      w.str(2, voice_word_name(i));
      w.str(3, "en");
      m.sub(1, w);
    }
    m.str(2, voice_word_id(voice_cfg().word));
  }
  m.u32(3, 1);
  send_msg(M_VA_CFG_RESP, m);
}

// Ereignis aus HA in die Form der Assist-Pipeline (wie ha.cpp) bringen und an voice.cpp geben
void handle_va_event(const uint8_t *p, size_t n) {
  uint32_t type = 0;
  std::vector<std::pair<std::string, std::string>> data;
  pb_each(p, n, [&](const PbField &x) {
    if (x.f == 1) type = (uint32_t)x.v;
    if (x.f == 2 && x.wt == 2) {
      std::string k, v;
      pb_each(x.p, x.len, [&](const PbField &y) {
        if (y.f == 1) k = y.s();
        if (y.f == 2) v = y.s();
      });
      data.push_back({k, v});
    }
  });
  auto get = [&](const char *k) {
    for (auto &kv : data)
      if (kv.first == k) return kv.second;
    return std::string();
  };
  HaVoiceCb cb;
  {
    std::lock_guard<std::mutex> l(s_m);
    cb = s_v.cb;
    if (type == 2) {   // Ende des Durchlaufs
      s_v.active = s_v.pending = false;
      s_v.audio.clear();
      s_v.audio.shrink_to_fit();
    }
  }
  if (!cb) return;
  JsonDocument d;
  const char *name = nullptr;
  switch (type) {
    case 0:
      name = "error";
      d["code"] = get("code");
      d["message"] = get("message");
      break;
    case 2:
      name = "run-end";
      break;
    case 4:
      name = "stt-end";
      d["stt_output"]["text"] = get("text");
      break;
    case 7:   // Beginn der Sprachausgabe: enthaelt den Antworttext
      name = "intent-end";
      d["intent_output"]["response"]["speech"]["plain"]["speech"] = get("text");
      break;
    case 8:
      name = "tts-end";
      d["tts_output"]["url"] = get("url");
      break;
    case 10:
      name = "wake_word-end";
      d["wake_word_output"]["wake_word_id"] = "ha";
      break;
    case 12:
      name = "stt-vad-end";
      break;
    default:
      break;
  }
  if (name) cb(name, d.as<JsonObjectConst>());
}

void handle(uint32_t type, const uint8_t *p, size_t n) {
  switch (type) {
    case M_HELLO_REQ: {
      std::string client;
      pb_each(p, n, [&](const PbField &x) {
        if (x.f == 1) client = x.s();
      });
      Pb m;
      m.u32(1, 1);
      m.u32(2, 12);
      m.str(3, std::string(FW_NAME) + " " + FW_VERSION);
      m.str(4, dev_name());
      send_msg(M_HELLO_RESP, m);
      std::lock_guard<std::mutex> l(s_m);
      s_client = client;
      s_connected = true;
      s_status = tr("Verbunden");
      break;
    }
    case M_AUTH_REQ:
      send_msg(M_AUTH_RESP, Pb());   // kein Passwort
      break;
    case M_DISC_REQ:
      send_msg(M_DISC_RESP, Pb());
      close_client();
      break;
    case M_PING_REQ:
      send_msg(M_PING_RESP, Pb());
      break;
    case M_INFO_REQ:
      send_device_info();
      break;
    case M_LIST_REQ:
      send_entities();
      break;
    case M_SUB_STATES:
      s_states_sub = true;
      send_mp_state(true);
      break;
    case M_MP_CMD:
      handle_mp_cmd(p, n);
      break;
    case M_VA_SUB: {
      bool sub = false;
      pb_each(p, n, [&](const PbField &x) {
        if (x.f == 1) sub = x.v;
      });
      std::lock_guard<std::mutex> l(s_m);
      s_voice_sub = sub;
      break;
    }
    case M_VA_RESP: {
      bool err = false;
      pb_each(p, n, [&](const PbField &x) {
        if (x.f == 2) err = x.v;
      });
      HaVoiceCb cb;
      {
        std::lock_guard<std::mutex> l(s_m);
        if (!s_v.pending) break;
        s_v.pending = false;
        s_v.active = !err;
        if (err) cb = s_v.cb;
      }
      if (cb) {
        JsonDocument d;
        d["code"] = "esphome";
        d["message"] = tr("Home Assistant konnte den Sprachassistenten nicht starten");
        cb("error", d.as<JsonObjectConst>());
      }
      break;
    }
    case M_VA_EVENT:
      handle_va_event(p, n);
      break;
    case M_VA_ANNOUNCE:
      handle_announce(p, n);
      break;
    case M_VA_CFG_REQ:
      voice_cfg_resp();
      break;
    case M_VA_SET_CFG: {   // Aufweckwort in Home Assistant am Geraet umgestellt (Feld 1: aktive Woerter)
      std::string id;
      pb_each(p, n, [&](const PbField &x) {
        if (x.f == 1 && x.wt == 2 && id.empty()) id.assign((const char *)x.p, x.len);
      });
      VoiceCfg c = voice_cfg();
      for (int i = 0; i < voice_word_count(); i++)
        if (id == voice_word_id(i) && c.word != i && c.wake == VOICE_WAKE_DEVICE) {
          c.word = (uint8_t)i;
          voice_set_cfg(c);
        }
      break;
    }
    default:
      break;   // Logs, Dienste, Zustaende aus HA, Zeit … braucht das Display nicht
  }
}

void close_client() {
  if (s_cl >= 0) {
    shutdown(s_cl, SHUT_RDWR);
    close(s_cl);
  }
  s_cl = -1;
  s_states_sub = false;
  s_mp_sig = 0;
  HaVoiceCb cb;
  {
    std::lock_guard<std::mutex> l(s_m);
    if (s_v.pending || s_v.active || s_v.want_start) cb = s_v.cb;
    s_v = Voice();
    s_connected = s_voice_sub = false;
    s_client.clear();
    if (s_on) s_status = tr("Wartet auf Home Assistant");
  }
  s_ann = false;
  if (cb) {
    JsonDocument d;
    d["code"] = "disconnected";
    d["message"] = tr("Verbindung zu Home Assistant getrennt");
    cb("error", d.as<JsonObjectConst>());
  }
}

// Sprach-Anfrage: starten, Ton senden, Ende bzw. Abbruch melden
void voice_pump() {
  bool start = false, wake = false, end = false, abort_ = false;
  std::string phrase;
  std::vector<uint8_t> audio;
  {
    std::lock_guard<std::mutex> l(s_m);
    if (s_v.want_abort) {
      abort_ = s_v.pending || s_v.active;
      s_v = Voice();
    } else {
      if (s_v.want_start) {
        s_v.want_start = false;
        s_v.pending = true;
        start = true;
        wake = s_v.wake;
        phrase = s_v.phrase;
      }
      if (s_v.active) {
        audio.swap(s_v.audio);
        if (s_v.want_end && !s_v.end_sent) end = s_v.end_sent = true;
      }
    }
  }
  if (abort_) {
    Pb m;   // start = false: Abbruch
    send_msg(M_VA_REQ, m);
    return;
  }
  if (start) {
    Pb m;
    m.boolean(1, true);
    m.u32(3, wake ? 2 : 0);   // Aufweckwort in Home Assistant erkennen
    Pb as;   // Filter rechnet Home Assistant: Rauschunterdrueckung Stufe 2, automatische Lautstaerke (31 dBFS)
    as.u32(1, 2);
    as.u32(2, 31);
    as.flt(3, 1.0f);
    m.sub(4, as);
    m.str(5, phrase);
    send_msg(M_VA_REQ, m);
  }
  const size_t CHUNK = 1024;
  for (size_t off = 0; off < audio.size(); off += CHUNK) {
    Pb m;
    m.bytes(1, audio.data() + off, std::min(CHUNK, audio.size() - off));
    if (!send_msg(M_VA_AUDIO, m)) return;
  }
  if (end) {
    Pb m;
    m.boolean(2, true);   // Aufnahme zu Ende
    send_msg(M_VA_AUDIO, m);
  }
}

void announce_pump() {
  if (!s_ann) return;
  uint32_t age = millis() - s_ann_ms;
  if (s_ann_started && (audio_speaking() || age < 400) && age < 300000) return;
  s_ann = false;
  Pb m;
  m.boolean(1, s_ann_started);
  send_msg(M_VA_ANNOUNCE_DONE, m);
  if (s_ann_conv) voice_trigger();   // "Gespraech starten": nach der Ansage gleich zuhoeren
}

bool s_mdns = false;
void mdns_add() {
  if (s_mdns || !net_connected()) return;
  std::string mac = mac_str(), m;
  for (char c : mac)
    if (c != ':') m += (char)tolower((unsigned char)c);
  std::string fn = FW_NAME, ver = ESPH_VERSION, pv = FW_VERSION;
  mdns_txt_item_t txt[] = {{"friendly_name", fn.c_str()}, {"version", ver.c_str()}, {"mac", m.c_str()},
                           {"platform", "ESP32"},           {"board", "esp32-p4"},    {"network", "wifi"},
                           {"project_name", "cyclemat.open-simple-ha"}, {"project_version", pv.c_str()}};
  esp_err_t e = mdns_service_add(nullptr, "_esphomelib", "_tcp", PORT, txt, sizeof(txt) / sizeof(txt[0]));
  s_mdns = e == ESP_OK;
}
void mdns_remove() {
  if (s_mdns) mdns_service_remove("_esphomelib", "_tcp");
  s_mdns = false;
}

void task(void *) {
  int ls = -1;
  std::string rx;
  uint8_t buf[1024];
  uint32_t last_mdns = 0;
  set_status(tr("Wartet auf WLAN"));
  for (;;) {
    bool on;
    {
      std::lock_guard<std::mutex> l(s_m);
      on = s_on;
    }
    if (!on) break;
    if (!net_connected()) {
      if (s_cl >= 0) close_client();
      vTaskDelay(pdMS_TO_TICKS(500));
      continue;
    }
    if (millis() - last_mdns > 5000) {
      last_mdns = millis();
      mdns_add();
    }
    if (ls < 0) {
      ls = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
      int one = 1;
      setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
      sockaddr_in a = {};
      a.sin_family = AF_INET;
      a.sin_port = htons(PORT);
      a.sin_addr.s_addr = htonl(INADDR_ANY);
      if (ls < 0 || bind(ls, (sockaddr *)&a, sizeof(a)) != 0 || listen(ls, 1) != 0) {
        if (ls >= 0) close(ls);
        ls = -1;
        set_status(tr("Port 6053 lässt sich nicht öffnen"));
        vTaskDelay(pdMS_TO_TICKS(3000));
        continue;
      }
      set_status(tr("Wartet auf Home Assistant"));
    }
    fd_set rf;
    FD_ZERO(&rf);
    FD_SET(ls, &rf);
    int mx = ls;
    if (s_cl >= 0) {
      FD_SET(s_cl, &rf);
      mx = std::max(mx, s_cl);
    }
    timeval tv = {0, 15000};
    int r = select(mx + 1, &rf, nullptr, nullptr, &tv);
    if (r > 0 && FD_ISSET(ls, &rf)) {
      sockaddr_in a;
      socklen_t al = sizeof(a);
      int c = accept(ls, (sockaddr *)&a, &al);
      if (c >= 0) {
        if (s_cl >= 0) close_client();   // Home Assistant verbindet sich neu: alte Verbindung weg
        s_cl = c;
        int one = 1;
        setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
        setsockopt(c, SOL_SOCKET, SO_KEEPALIVE, &one, sizeof(one));
        timeval to = {3, 0};
        setsockopt(c, SOL_SOCKET, SO_SNDTIMEO, &to, sizeof(to));
        rx.clear();
        s_last_rx = millis();
      }
    }
    if (r > 0 && s_cl >= 0 && FD_ISSET(s_cl, &rf)) {
      int n = recv(s_cl, buf, sizeof(buf), 0);
      if (n <= 0) {
        close_client();
      } else {
        s_last_rx = millis();
        rx.append((const char *)buf, n);
        // vollstaendige Rahmen auswerten
        for (;;) {
          if (rx.empty()) break;
          if ((uint8_t)rx[0] != 0) {   // 0x01 = verschluesselt (Noise) – wird (noch) nicht unterstuetzt
            set_status(tr("Home Assistant will verschlüsseln – bitte ohne Schlüssel einrichten"));
            close_client();
            break;
          }
          size_t i = 1;
          uint64_t len, type;
          const uint8_t *p = (const uint8_t *)rx.data();
          if (!rd_varint(p, rx.size(), i, len) || !rd_varint(p, rx.size(), i, type)) break;   // Kopf unvollstaendig
          if (len > 64 * 1024) {
            close_client();
            break;
          }
          if (i + len > rx.size()) break;
          std::string payload = rx.substr(i, (size_t)len);
          rx.erase(0, i + (size_t)len);
          handle((uint32_t)type, (const uint8_t *)payload.data(), payload.size());
          if (s_cl < 0) break;
        }
      }
    }
    if (s_cl >= 0) {
      voice_pump();
      announce_pump();
      send_mp_state(false);
      if (s_refresh) {   // Einstellungen geaendert: Home Assistant soll neu verbinden und alles neu lesen
        s_refresh = false;
        close_client();
      } else if (millis() - s_last_rx > 90000) {
        close_client();   // Home Assistant meldet sich nicht mehr (normal: Ping alle 20 s)
      }
    }
  }
  if (s_cl >= 0) close_client();
  if (ls >= 0) close(ls);
  mdns_remove();
  set_status(tr("Ausgeschaltet"));
  s_task = false;
  vTaskDelete(nullptr);
}

void start_task() {
  if (s_task) return;
  s_task = true;
  if (xTaskCreatePinnedToCore(task, "esph", 6144, nullptr, 4, nullptr, 0) != pdPASS) s_task = false;
}

}  // namespace

void esph_begin() {
  Preferences p;
  if (p.begin("esph", true)) {
    s_on = p.getBool("on", false);
    p.end();
  }
  if (s_on) start_task();
}

bool esph_enabled() {
  std::lock_guard<std::mutex> l(s_m);
  return s_on;
}

void esph_set_enabled(bool on) {
  {
    std::lock_guard<std::mutex> l(s_m);
    if (on == s_on) return;
    s_on = on;
  }
  Preferences p;
  if (p.begin("esph", false)) {
    p.putBool("on", on);
    p.end();
  }
  if (on) start_task();
}

void esph_refresh() { s_refresh = true; }

EsphInfo esph_info() {
  std::lock_guard<std::mutex> l(s_m);
  EsphInfo i;
  i.on = s_on;
  i.connected = s_connected;
  i.voice = s_voice_sub;
  i.status = s_status;
  i.client = s_client;
  return i;
}

bool esph_voice_ready() {
  std::lock_guard<std::mutex> l(s_m);
  return s_connected && s_voice_sub;
}

bool esph_voice_start(bool wake_in_ha, const char *phrase, HaVoiceCb cb) {
  std::lock_guard<std::mutex> l(s_m);
  if (!s_connected || !s_voice_sub || s_v.want_start || s_v.pending || s_v.active) return false;
  s_v = Voice();
  s_v.want_start = true;
  s_v.wake = wake_in_ha;
  s_v.phrase = phrase ? phrase : "";
  s_v.cb = cb;
  return true;
}

void esph_voice_audio(const int16_t *pcm, size_t samples) {
  std::lock_guard<std::mutex> l(s_m);
  if (!(s_v.want_start || s_v.pending || s_v.active) || s_v.want_end) return;
  if (s_v.audio.size() + samples * 2 > VOICE_BUF_MAX) return;
  const uint8_t *p = (const uint8_t *)pcm;
  s_v.audio.insert(s_v.audio.end(), p, p + samples * 2);
}

void esph_voice_end() {
  std::lock_guard<std::mutex> l(s_m);
  s_v.want_end = true;
}

void esph_voice_cancel() {
  std::lock_guard<std::mutex> l(s_m);
  s_v.cb = nullptr;
  if (s_v.pending || s_v.active || s_v.want_start) s_v.want_abort = true;
}

bool esph_voice_active() {
  std::lock_guard<std::mutex> l(s_m);
  return s_v.want_start || s_v.pending || s_v.active;
}

#endif   // WITH_ESPH
