// Home Assistant: WebSocket-Client, Entitaeten, Schaltbefehle, Kachel- und Bedienfenster-Daten. Siehe ha.h.
#include "ha.h"

#include <Arduino.h>
#include <Preferences.h>
#include <math.h>
#include <algorithm>
#include <deque>
#include <memory>

#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_transport.h"
#include "esp_transport_ssl.h"
#include "esp_transport_tcp.h"
#include "esp_transport_ws.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#include "app.h"
#include "app_config.h"
#include "fonts/icons.h"
#include "ha_mqtt.h"
#include "i18n/i18n.h"
#include "net.h"

namespace {

struct PsAlloc : ArduinoJson::Allocator {
  void *allocate(size_t n) override {
    void *p = heap_caps_malloc(n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    return p ? p : malloc(n);
  }
  void deallocate(void *p) override { heap_caps_free(p); }
  void *reallocate(void *p, size_t n) override {
    void *q = heap_caps_realloc(p, n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    return q ? q : realloc(p, n);
  }
};
PsAlloc s_ps;

struct Ent {
  std::string id, state;
  JsonDocument attrs{&s_ps};
  bool have = false;
  // Eigenes Geraet: per MQTT von diesem Display an HA gemeldet (Attribut "open_simple_ha" = unsere Kennung). Solche
  // Entitaeten zeigt und schaltet das Display nie ueber HA – kein Umweg Display -> HA -> MQTT -> Display.
  bool own = false;
  uint16_t edits = 0;            // Aenderungen seit dem letzten Aufraeumen (ArduinoJson gibt ersetzte Werte nicht frei)
  uint32_t pending_until = 0;    // Befehl gesendet, Rueckmeldung steht aus
};

SemaphoreHandle_t s_mx = nullptr;
struct Lock {
  Lock() { xSemaphoreTakeRecursive(s_mx, portMAX_DELAY); }
  ~Lock() { xSemaphoreGiveRecursive(s_mx); }
};

HaCfg s_cfg;
volatile uint32_t s_cfg_ver = 1;
std::vector<std::unique_ptr<Ent>> s_ents;
std::vector<std::string> s_want;
volatile uint32_t s_want_ver = 1;
std::deque<std::string> s_out;          // ausgehende Nachrichten ohne "id" (die vergibt der Task)
volatile uint32_t s_ver = 1;
volatile bool s_connected = false;
volatile bool s_task_running = false;
char s_status[96] = "Nicht eingerichtet";
// Energiefluss: Leistungssensoren aus den Energie-Einstellungen von Home Assistant (Vorzeichen +1 / −1)
struct EnergySrc {
  std::string id;
  int8_t sign = 1;
};
struct EnergyPrefs {
  bool loaded = false;     // Antwort auf energy/get_prefs liegt vor
  bool failed = false;     // Home Assistant kennt keine Energie-Einstellungen
  std::vector<EnergySrc> grid, solar, batt, home;
  std::vector<std::string> soc;
  std::string raw;         // Diagnose: energy_sources, wie Home Assistant sie geliefert hat (gekuerzt)
} s_energy;
std::string s_ha_version;

// Sprachassistent (Assist-Pipeline): Zustand unter der Sperre, gesendet wird nur im HA-Task
struct Voice {
  bool want_start = false, want_tts = true, wake = false, active = false, want_end = false, end_sent = false;
  uint32_t id = 0;
  int handler = -1;               // stt_binary_handler_id aus "run-start"
  HaVoiceCb cb;
  std::vector<uint8_t> audio;     // noch nicht gesendeter Ton (PCM 16 Bit)
};
Voice s_voice;
const size_t VOICE_BUF_MAX = 160 * 1024;   // ~5 s Ton: mehr wird nicht gepuffert

Ent *find(const std::string &id) {
  for (auto &e : s_ents)
    if (e->id == id) return e.get();
  return nullptr;
}

bool is_own(const Ent &e) {
  const char *o = e.attrs["open_simple_ha"] | (e.attrs["ha_display"] | "");   // alter Name bis zum Aufraeumen
  return *o && ha_mqtt_id() == o;
}

void set_status(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(s_status, sizeof(s_status), fmt, ap);
  va_end(ap);
  s_ver++;
}

// ---------------------------------------------------------------- Adresse
struct Url {
  bool tls = false;
  std::string host;
  int port = 8123;
};
bool parse_url(std::string u, Url &out) {
  while (!u.empty() && (u.back() == '/' || u.back() == ' ')) u.pop_back();
  while (!u.empty() && u.front() == ' ') u.erase(0, 1);
  bool had_scheme = false;
  if (u.compare(0, 8, "https://") == 0) { out.tls = true; u.erase(0, 8); had_scheme = true; }
  else if (u.compare(0, 7, "http://") == 0) { u.erase(0, 7); had_scheme = true; }
  else if (u.compare(0, 6, "wss://") == 0) { out.tls = true; u.erase(0, 6); had_scheme = true; }
  else if (u.compare(0, 5, "ws://") == 0) { u.erase(0, 5); had_scheme = true; }
  size_t slash = u.find('/');
  if (slash != std::string::npos) u.erase(slash);
  size_t colon = u.rfind(':');
  if (colon != std::string::npos) {
    out.port = atoi(u.c_str() + colon + 1);
    u.erase(colon);
  } else {
    out.port = out.tls ? 443 : 8123;
  }
  (void)had_scheme;
  out.host = u;
  return !out.host.empty() && out.port > 0 && out.port < 65536;
}

// ---------------------------------------------------------------- Sitzung
struct Session {
  esp_transport_handle_t base = nullptr, ws = nullptr;
  uint32_t next_id = 1, sub_id = 0, want_ver = 0, last_rx = 0, last_ping = 0;
  uint32_t energy_id = 0;   // laufende Nummer der Anfrage energy/get_prefs (0 = keine offen)
  bool energy_asked = false;
  uint32_t energy_at = 0;   // wann zuletzt gefragt (alle 5 min neu: Aenderungen in Home Assistant uebernehmen)
  bool authed = false, auth_bad = false;
  char *buf = nullptr;      // zusammengesetzte Nachricht (PSRAM)
  size_t len = 0, cap = 0;
};
const size_t MSG_MAX = 3 * 1024 * 1024;

bool ws_send(Session &s, const std::string &m) {
  int r = esp_transport_ws_send_raw(s.ws, (ws_transport_opcodes_t)(WS_TRANSPORT_OPCODES_TEXT | WS_TRANSPORT_OPCODES_FIN),
                                    m.data(), (int)m.size(), 5000);
  return r >= 0;
}
bool send_with_id(Session &s, const std::string &rest, uint32_t *id_out = nullptr) {
  // rest beginnt mit '{' – die laufende Nummer kommt als erstes Feld hinein
  uint32_t id = s.next_id++;
  if (id_out) *id_out = id;
  std::string m = "{\"id\":" + std::to_string(id) + "," + rest.substr(1);
  return ws_send(s, m);
}

void apply_added(JsonObjectConst a) {
  for (JsonPairConst kv : a) {
    Ent *e = find(kv.key().c_str());
    if (!e) continue;   // nur was wir bestellt haben
    JsonObjectConst o = kv.value().as<JsonObjectConst>();
    e->state = (const char *)(o["s"] | "");
    e->attrs.clear();
    if (o["a"].is<JsonObjectConst>()) e->attrs.set(o["a"]);
    else e->attrs.to<JsonObject>();
    e->have = true;
    e->own = is_own(*e);
    e->edits = 0;
    e->pending_until = 0;
  }
}
void apply_changed(JsonObjectConst c) {
  for (JsonPairConst kv : c) {
    Ent *e = find(kv.key().c_str());
    if (!e) continue;
    JsonObjectConst d = kv.value().as<JsonObjectConst>();
    JsonObjectConst plus = d["+"].as<JsonObjectConst>();
    if (!plus.isNull()) {
      if (plus["s"].is<const char *>()) e->state = plus["s"].as<const char *>();
      if (plus["a"].is<JsonObjectConst>()) {
        if (!e->attrs.is<JsonObject>()) e->attrs.to<JsonObject>();
        for (JsonPairConst av : plus["a"].as<JsonObjectConst>()) e->attrs[av.key().c_str()].set(av.value());
        e->edits++;
      }
    }
    JsonArrayConst minus = d["-"]["a"].as<JsonArrayConst>();
    if (!minus.isNull() && e->attrs.is<JsonObject>())
      for (JsonVariantConst k : minus)
        if (k.is<const char *>()) e->attrs.as<JsonObject>().remove(k.as<const char *>());
    e->have = true;
    e->own = is_own(*e);
    e->pending_until = 0;
    if (e->edits > 48) {   // Speicher der ersetzten Werte zurueckholen
      JsonDocument fresh(&s_ps);
      fresh.set(e->attrs);
      e->attrs = std::move(fresh);
      e->edits = 0;
    }
  }
}

// Leistungssensor einer Quelle: "stat_rate" (ggf. von Home Assistant erzeugt) oder aus "power_config"
void energy_add(std::vector<EnergySrc> &to, JsonObjectConst src) {
  const char *id = src["stat_rate"] | "";
  int8_t sign = 1;
  if (!*id) id = src["power_config"]["stat_rate"] | "";
  if (!*id) {
    id = src["power_config"]["stat_rate_inverted"] | "";
    sign = -1;
  }
  if (*id) {
    to.push_back({id, sign});
    return;
  }
  // zwei Sensoren: Ergebnis = von − nach
  const char *from = src["power_config"]["stat_rate_from"] | "", *dst = src["power_config"]["stat_rate_to"] | "";
  if (*from) to.push_back({from, 1});
  if (*dst) to.push_back({dst, -1});
}
void energy_parse(JsonObjectConst prefs) {
  EnergyPrefs p;
  p.loaded = true;
  serializeJson(prefs["energy_sources"], p.raw);
  if (p.raw.size() > 3000) p.raw.resize(3000);
  for (JsonObjectConst src : prefs["energy_sources"].as<JsonArrayConst>()) {
    std::string t = src["type"] | "";
    if (t == "grid") {
      energy_add(p.grid, src);
      for (JsonObjectConst pw : src["power"].as<JsonArrayConst>()) energy_add(p.grid, pw);   // aelteres Format
    } else if (t == "solar") {
      energy_add(p.solar, src);
    } else if (t == "battery") {
      energy_add(p.batt, src);
      const char *soc = src["stat_soc"] | "";
      if (*soc) p.soc.push_back(soc);
    } else if (t == "home") {
      energy_add(p.home, src);
    }
  }
  Lock l;
  auto same = [](const std::vector<EnergySrc> &a, const std::vector<EnergySrc> &b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++)
      if (a[i].id != b[i].id || a[i].sign != b[i].sign) return false;
    return true;
  };
  bool changed = !s_energy.loaded || s_energy.failed || !same(p.grid, s_energy.grid) || !same(p.solar, s_energy.solar) ||
                 !same(p.batt, s_energy.batt) || !same(p.home, s_energy.home) || p.soc != s_energy.soc;
  s_energy = std::move(p);
  if (changed) s_want_ver++;   // Sensoren abonnieren (nicht bei jeder Wiederholung der Abfrage)
  s_ver++;
}

void handle_msg(Session &s, const char *data, size_t len) {
  JsonDocument doc(&s_ps);
  if (deserializeJson(doc, data, len)) return;
  const char *type = doc["type"] | "";
  if (!strcmp(type, "result") && s.energy_id && (uint32_t)(doc["id"] | 0) == s.energy_id) {
    s.energy_id = 0;
    if (doc["success"] | false) {
      energy_parse(doc["result"].as<JsonObjectConst>());
    } else {   // keine Energie-Einstellungen in Home Assistant
      Lock l;
      s_energy = EnergyPrefs();
      s_energy.loaded = s_energy.failed = true;
      s_ver++;
    }
    return;
  }
  if (!strcmp(type, "auth_required")) {
    std::string tok;
    {
      Lock l;
      tok = s_cfg.token;
    }
    JsonDocument a;
    a["type"] = "auth";
    a["access_token"] = tok;
    std::string m;
    serializeJson(a, m);
    ws_send(s, m);
  } else if (!strcmp(type, "auth_ok")) {
    s.authed = true;
    {
      Lock l;
      s_ha_version = (const char *)(doc["ha_version"] | "");
    }
    s_connected = true;
    set_status("%s", tr("Verbunden"));
    log_i("Home Assistant verbunden (Version %s)", (const char *)(doc["ha_version"] | "?"));
  } else if (!strcmp(type, "auth_invalid")) {
    s.auth_bad = true;
    set_status("%s", tr("Token abgelehnt – in Home Assistant ein neues Token erzeugen"));
    log_w("Home Assistant: Token abgelehnt");
  } else if (!strcmp(type, "event") && s_voice.active && (uint32_t)(doc["id"] | 0) == s_voice.id) {
    JsonObjectConst ev = doc["event"].as<JsonObjectConst>();
    const char *et = ev["type"] | "";
    JsonObjectConst data = ev["data"].as<JsonObjectConst>();
    HaVoiceCb cb;
    {
      Lock l;
      if (!strcmp(et, "run-start")) s_voice.handler = data["runner_data"]["stt_binary_handler_id"] | -1;
      cb = s_voice.cb;
      if (!strcmp(et, "run-end")) {
        s_voice.active = false;
        s_voice.id = 0;
        s_voice.audio.clear();
        s_voice.audio.shrink_to_fit();
      }
    }
    if (cb) cb(et, data);
  } else if (!strcmp(type, "event")) {
    if ((uint32_t)(doc["id"] | 0) != s.sub_id) return;
    JsonObjectConst ev = doc["event"].as<JsonObjectConst>();
    Lock l;
    if (ev["a"].is<JsonObjectConst>()) apply_added(ev["a"]);
    if (ev["c"].is<JsonObjectConst>()) apply_changed(ev["c"]);
    for (JsonVariantConst r : ev["r"].as<JsonArrayConst>())
      if (Ent *e = find(r | "")) e->have = false;
    s_ver++;
  } else if (!strcmp(type, "result")) {
    if (!(doc["success"] | true) && s_voice.active && (uint32_t)(doc["id"] | 0) == s_voice.id) {
      // die Sprach-Anfrage selbst wurde abgelehnt (z. B. kein Assistent eingerichtet)
      HaVoiceCb cb;
      {
        Lock l;
        cb = s_voice.cb;
        s_voice.active = false;
        s_voice.id = 0;
      }
      JsonDocument e(&s_ps);
      e["code"] = (const char *)(doc["error"]["code"] | "");
      e["message"] = (const char *)(doc["error"]["message"] | "Fehler");
      if (cb) cb("error", e.as<JsonObjectConst>());
      return;
    }
    if (!(doc["success"] | true)) {
      const char *msg = doc["error"]["message"] | "Fehler";
      log_w("Home Assistant meldet: %s", msg);
      if ((uint32_t)(doc["id"] | 0) != s.sub_id) app_toast("Home Assistant: %s", msg);
    }
  }
}

void subscribe(Session &s) {
  std::vector<std::string> want;
  bool energy = false;
  {
    Lock l;
    s.want_ver = s_want_ver;
    want = s_want;
    // Energiefluss: der Platzhalter "energy" steht fuer die Leistungssensoren aus den Energie-Einstellungen
    auto it = std::find(want.begin(), want.end(), HA_ENERGY_ID);
    if (it != want.end()) {
      energy = true;
      want.erase(it);
      auto add = [&](const std::string &id) {
        if (!id.empty() && std::find(want.begin(), want.end(), id) == want.end()) want.push_back(id);
      };
      for (auto *list : {&s_energy.grid, &s_energy.solar, &s_energy.batt, &s_energy.home})
        for (auto &e : *list) add(e.id);
      for (auto &id : s_energy.soc) add(id);
    }
    // Bestand an die Bestellung anpassen
    for (size_t i = 0; i < s_ents.size();) {
      if (std::find(want.begin(), want.end(), s_ents[i]->id) == want.end()) s_ents.erase(s_ents.begin() + i);
      else i++;
    }
    for (auto &id : want)
      if (!find(id)) {
        s_ents.emplace_back(new Ent());
        s_ents.back()->id = id;
      }
  }
  if (s.sub_id) {
    send_with_id(s, "{\"type\":\"unsubscribe_events\",\"subscription\":" + std::to_string(s.sub_id) + "}");
    s.sub_id = 0;
  }
  s_ver++;
  if (energy && !s.energy_asked) {   // einmal je Verbindung; die Antwort bestellt die Sensoren nach
    s.energy_asked = true;
    s.energy_at = millis();
    send_with_id(s, "{\"type\":\"energy/get_prefs\"}", &s.energy_id);
  }
  if (want.empty()) return;
  JsonDocument d(&s_ps);
  d["type"] = "subscribe_entities";
  JsonArray ids = d["entity_ids"].to<JsonArray>();
  for (auto &id : want) ids.add(id);
  std::string m;
  serializeJson(d, m);
  uint32_t id = 0;
  if (send_with_id(s, m, &id)) s.sub_id = id;
}

// Sprachassistent: Anfrage starten, gepufferten Ton als Binaer-Rahmen senden ([Kennung][PCM]), Ende melden
bool voice_pump(Session &s) {
  bool start = false, tts = true, wake = false, end = false;
  int handler = -1;
  std::vector<uint8_t> audio;
  {
    Lock l;
    if (s_voice.want_start && !s_voice.active) {
      s_voice.want_start = false;
      start = true;
      tts = s_voice.want_tts;
      wake = s_voice.wake;
    }
    if (s_voice.active && s_voice.handler >= 0) {
      handler = s_voice.handler;
      audio.swap(s_voice.audio);
      if (s_voice.want_end && !s_voice.end_sent) {
        s_voice.end_sent = true;
        end = true;
      }
    }
  }
  if (start) {
    uint32_t id = 0;
    // Aufweckwort in HA: bis zu 5 min auf das Wort warten (danach startet voice.cpp die Anfrage neu)
    std::string m = std::string("{\"type\":\"assist_pipeline/run\",\"start_stage\":\"") + (wake ? "wake_word" : "stt") +
                    "\",\"end_stage\":\"" + (tts ? "tts" : "intent") + "\",\"input\":{\"sample_rate\":16000" +
                    (wake ? ",\"timeout\":300" : "") + "},\"timeout\":" + (wake ? "400" : "60") + "}";
    if (!send_with_id(s, m, &id)) return false;
    Lock l;
    s_voice.id = id;
    s_voice.active = true;
    s_voice.handler = -1;
    s_voice.want_end = s_voice.end_sent = false;
  }
  if (handler < 0) return true;
  const size_t CHUNK = 4096;
  std::string frame;
  for (size_t off = 0; off < audio.size(); off += CHUNK) {
    size_t n = std::min(CHUNK, audio.size() - off);
    frame.assign(1, (char)handler);
    frame.append((const char *)audio.data() + off, n);
    if (esp_transport_ws_send_raw(s.ws, (ws_transport_opcodes_t)(WS_TRANSPORT_OPCODES_BINARY | WS_TRANSPORT_OPCODES_FIN),
                                  frame.data(), (int)frame.size(), 5000) < 0)
      return false;
  }
  if (end) {
    char h = (char)handler;   // leerer Rahmen = Ende der Aufnahme
    if (esp_transport_ws_send_raw(s.ws, (ws_transport_opcodes_t)(WS_TRANSPORT_OPCODES_BINARY | WS_TRANSPORT_OPCODES_FIN), &h, 1, 5000) < 0)
      return false;
  }
  return true;
}

bool buf_add(Session &s, const char *p, size_t n) {
  if (s.len + n + 1 > s.cap) {
    size_t cap = std::max(s.cap * 2, s.len + n + 1024);
    if (cap > MSG_MAX) return false;
    char *nb = (char *)heap_caps_realloc(s.buf, cap, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!nb) return false;
    s.buf = nb;
    s.cap = cap;
  }
  memcpy(s.buf + s.len, p, n);
  s.len += n;
  return true;
}

// Eine Sitzung: verbinden, anmelden, lesen/schreiben, bis die Verbindung endet oder sich die Einstellungen aendern
void run_session(const HaCfg &c, uint32_t cfg_ver, bool &auth_bad) {
  Url u;
  if (!parse_url(c.url, u)) {
    set_status("%s", tr("Adresse ungültig"));
    return;
  }
  Session s;
  s.base = u.tls ? esp_transport_ssl_init() : esp_transport_tcp_init();
  if (!s.base) return;
  if (u.tls) esp_transport_ssl_crt_bundle_attach(s.base, esp_crt_bundle_attach);
  s.ws = esp_transport_ws_init(s.base);
  if (!s.ws) {
    esp_transport_destroy(s.base);
    return;
  }
  esp_transport_ws_set_path(s.ws, "/api/websocket");
  set_status(tr("Verbinde mit %s …"), u.host.c_str());
  char *rx = (char *)heap_caps_malloc(4096, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (rx && esp_transport_connect(s.ws, u.host.c_str(), u.port, 8000) >= 0) {
    s.last_rx = s.last_ping = millis();
    bool alive = true;
    while (alive && s_cfg_ver == cfg_ver && !s.auth_bad) {
      int pr = esp_transport_poll_read(s.ws, s_voice.active || s_voice.want_start ? 15 : 100);   // beim Sprechen zuegig
      if (pr < 0) break;
      if (pr > 0) {
        int off = 0, plen = 0, zero = 0;
        int op = WS_TRANSPORT_OPCODES_NONE;
        std::string ctl;   // Inhalt von Ping-Rahmen
        do {
          int r = esp_transport_read(s.ws, rx, 4096, 6000);
          if (r < 0) {
            alive = false;
            break;
          }
          plen = esp_transport_ws_get_read_payload_len(s.ws);
          op = esp_transport_ws_get_read_opcode(s.ws);
          if (r == 0) {
            if (op == WS_TRANSPORT_OPCODES_NONE || ++zero > 3) break;
            continue;
          }
          if (op == WS_TRANSPORT_OPCODES_TEXT || op == WS_TRANSPORT_OPCODES_CONT || op == WS_TRANSPORT_OPCODES_BINARY) {
            if (!buf_add(s, rx, r)) {
              log_e("Home Assistant: Nachricht zu groß, Verbindung wird neu aufgebaut");
              alive = false;
              break;
            }
          } else if (op == WS_TRANSPORT_OPCODES_PING && ctl.size() < 125) {
            ctl.append(rx, r);
          }
          off += r;
        } while (off < plen);
        if (!alive) break;
        s.last_rx = millis();
        if (op == WS_TRANSPORT_OPCODES_CLOSE) break;
        if (op == WS_TRANSPORT_OPCODES_PING) {
          esp_transport_ws_send_raw(s.ws, (ws_transport_opcodes_t)(WS_TRANSPORT_OPCODES_PONG | WS_TRANSPORT_OPCODES_FIN),
                                    ctl.data(), (int)ctl.size(), 2000);
        } else if ((op == WS_TRANSPORT_OPCODES_TEXT || op == WS_TRANSPORT_OPCODES_CONT) && esp_transport_ws_get_fin_flag(s.ws)) {
          if (s.len) handle_msg(s, s.buf, s.len);
          s.len = 0;
          if (s.cap > 256 * 1024) {   // grosser Puffer nur solange noetig
            heap_caps_free(s.buf);
            s.buf = nullptr;
            s.cap = 0;
          }
        }
      }
      if (!s.authed) {
        if (millis() - s.last_rx > 15000) break;   // HA antwortet nicht
        continue;
      }
      // Bestellung geaendert (Kachel dazu/entfernt)?
      if (s.want_ver != s_want_ver) subscribe(s);
      // ausgehende Befehle
      for (;;) {
        std::string m;
        {
          Lock l;
          if (s_out.empty()) break;
          m = std::move(s_out.front());
          s_out.pop_front();
        }
        if (!send_with_id(s, m)) {
          alive = false;
          break;
        }
      }
      if (!voice_pump(s)) break;
      if (s.energy_asked && !s.energy_id && millis() - s.energy_at > 300000) {   // Energie-Einstellungen auffrischen
        s.energy_at = millis();
        send_with_id(s, "{\"type\":\"energy/get_prefs\"}", &s.energy_id);
      }
      if (millis() - s.last_ping > 30000) {
        s.last_ping = millis();
        if (!send_with_id(s, "{\"type\":\"ping\"}")) break;
      }
      if (millis() - s.last_rx > 80000) {
        log_w("Home Assistant antwortet nicht mehr – neu verbinden");
        break;
      }
    }
    if (!s.auth_bad && s_cfg_ver == cfg_ver) set_status("%s", tr("Getrennt, verbinde neu …"));
  } else {
    set_status(tr("%s:%d nicht erreichbar"), u.host.c_str(), u.port);
  }
  auth_bad = s.auth_bad;
  s_connected = false;
  esp_transport_close(s.ws);
  esp_transport_destroy(s.ws);
  esp_transport_destroy(s.base);
  heap_caps_free(rx);
  heap_caps_free(s.buf);
  HaVoiceCb vcb;
  {
    Lock l;
    s_out.clear();
    for (auto &e : s_ents) e->pending_until = 0;
    if (s_voice.active || s_voice.want_start) vcb = s_voice.cb;   // laufende Sprach-Anfrage: Abbruch melden
    s_voice = Voice();
  }
  if (vcb) {
    JsonDocument e(&s_ps);
    e["code"] = "disconnected";
    e["message"] = tr("Verbindung zu Home Assistant getrennt");
    vcb("error", e.as<JsonObjectConst>());
  }
  s_ver++;
}

void task(void *) {
  for (;;) {
    HaCfg c;
    uint32_t cv;
    bool stop = false;
    {
      Lock l;
      c = s_cfg;
      cv = s_cfg_ver;
      if (!c.on || c.url.empty() || c.token.empty()) {
        // ausgeschaltet oder nicht eingerichtet: Task beenden, Speicher freigeben
        s_ents.clear();
        s_ents.shrink_to_fit();
        s_task_running = false;
        snprintf(s_status, sizeof(s_status), "%s", c.on ? tr("Nicht eingerichtet") : tr("Ausgeschaltet"));
        s_ver++;
        stop = true;
      }
    }
    if (stop) vTaskDelete(nullptr);   // erst nach der Sperre – sonst bliebe sie fuer immer belegt
    if (!net_connected()) {
      set_status("%s", tr("Warte auf WLAN …"));
      vTaskDelay(pdMS_TO_TICKS(1000));
      continue;
    }
    bool auth_bad = false;
    run_session(c, cv, auth_bad);
    // Pause vor dem naechsten Versuch (abgelehntes Token: erst nach neuen Einstellungen bzw. 60 s)
    uint32_t wait = auth_bad ? 60000 : 4000, t0 = millis();
    while (millis() - t0 < wait && s_cfg_ver == cv) vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void start_task_locked() {
  if (s_task_running) return;
  if (!s_cfg.on || s_cfg.url.empty() || s_cfg.token.empty()) return;
  s_task_running = true;
  if (xTaskCreatePinnedToCore(task, "ha", 8192, nullptr, 4, nullptr, 0) != pdPASS) s_task_running = false;
}

// ---------------------------------------------------------------- Hilfen fuer Kachel und Bedienfenster
const char NNBSP[] = "\xE2\x80\xAF";   // schmales Leerzeichen vor Einheiten

bool is_num(const std::string &s) {
  if (s.empty()) return false;
  char *end = nullptr;
  strtod(s.c_str(), &end);
  return end && *end == 0;
}
std::string num_text(double v, int dec) {
  char b[32];
  snprintf(b, sizeof(b), "%.*f", dec, v);
#if UI_DECIMAL_COMMA
  for (char *q = b; *q; q++)
    if (*q == '.') *q = ',';
#endif
  return b;
}
// Zahl aus HA lesbar: hoechstens zwei Nachkommastellen, grosse Werte ohne
std::string num_state(const std::string &s, const std::string &unit) {
  double v = atof(s.c_str());
  size_t dot = s.find('.');
  int dec = dot == std::string::npos ? 0 : (int)(s.size() - dot - 1);
  double a = fabs(v);
  if (a >= 1000) dec = 0;
  else if (a >= 100) dec = std::min(dec, 1);
  else dec = std::min(dec, 2);
  std::string r = num_text(v, dec);
  if (!unit.empty()) r += std::string(unit == "°" ? "" : NNBSP) + unit;
  return r;
}
std::string temp_text(double v, const std::string &unit = "°C") { return num_text(v, 1) + NNBSP + unit; }

bool in(const char *x, std::initializer_list<const char *> list) {
  for (const char *c : list)
    if (!strcmp(x, c)) return true;
  return false;
}

const uint32_t COL_GRAY = 0x9AA5B1, COL_AMBER = 0xF3A43B, COL_BLUE = 0x3C8DFF, COL_RED = 0xFF6A5C, COL_GREEN = 0x5BD38A;

// Zustand in Worten (deutsch; tr() uebersetzt)
std::string state_label(const std::string &dom, const std::string &st, const char *dc) {
  const char *s = st.c_str();
  if (st == "unavailable") return tr("nicht erreichbar");
  if (st == "unknown" || st.empty()) return "–";
  if (dom == "binary_sensor") {
    bool on = st == "on";
    if (in(dc, {"door", "window", "opening", "garage_door"})) return tr(on ? "offen" : "zu");
    if (in(dc, {"motion", "occupancy", "presence", "moving", "vibration", "sound"})) return tr(on ? "erkannt" : "ruhig");
    if (in(dc, {"moisture"})) return tr(on ? "nass" : "trocken");
    if (in(dc, {"smoke", "gas", "carbon_monoxide", "problem", "safety", "tamper", "heat", "cold"})) return tr(on ? "Alarm" : "OK");
    if (in(dc, {"battery"})) return tr(on ? "schwach" : "OK");
    if (in(dc, {"lock"})) return tr(on ? "offen" : "verriegelt");
    if (in(dc, {"connectivity"})) return tr(on ? "verbunden" : "getrennt");
    if (in(dc, {"update"})) return tr(on ? "Update da" : "aktuell");
    return tr(on ? "An" : "Aus");
  }
  if (dom == "cover" || dom == "valve") {
    if (st == "open") return tr("offen");
    if (st == "closed") return tr("zu");
    if (st == "opening") return tr("öffnet …");
    if (st == "closing") return tr("schließt …");
  }
  if (dom == "lock") {
    if (st == "locked") return tr("verriegelt");
    if (st == "unlocked") return tr("entriegelt");
    if (st == "locking") return tr("verriegelt …");
    if (st == "unlocking") return tr("entriegelt …");
    if (st == "jammed") return tr("klemmt");
    if (st == "open") return tr("offen");
  }
  if (dom == "climate" || dom == "water_heater") {
    if (st == "off") return tr("Aus");
    if (st == "heat") return tr("Heizen");
    if (st == "cool") return tr("Kühlen");
    if (st == "heat_cool") return tr("Heizen/Kühlen");
    if (st == "auto") return tr("Automatik");
    if (st == "dry") return tr("Entfeuchten");
    if (st == "fan_only") return tr("Lüften");
    if (st == "eco") return tr("Eco");
  }
  if (dom == "media_player") {
    if (st == "playing") return tr("spielt");
    if (st == "paused") return tr("Pause");
    if (st == "idle") return tr("bereit");
    if (st == "standby") return tr("Standby");
    if (st == "buffering") return tr("lädt …");
  }
  if (dom == "person" || dom == "device_tracker") {
    if (st == "home") return tr("zu Hause");
    if (st == "not_home") return tr("unterwegs");
  }
  if (dom == "alarm_control_panel") {
    if (st == "disarmed") return tr("unscharf");
    if (st == "armed_home") return tr("scharf (zu Hause)");
    if (st == "armed_away") return tr("scharf (abwesend)");
    if (st == "armed_night") return tr("scharf (Nacht)");
    if (st == "arming") return tr("wird scharf …");
    if (st == "pending") return tr("Verzögerung …");
    if (st == "triggered") return tr("ALARM");
  }
  if (dom == "vacuum" || dom == "lawn_mower") {
    if (st == "cleaning" || st == "mowing") return tr("arbeitet");
    if (st == "docked") return tr("in der Station");
    if (st == "returning") return tr("fährt zurück");
    if (st == "paused") return tr("Pause");
    if (st == "idle") return tr("bereit");
    if (st == "error") return tr("Fehler");
  }
  if (dom == "weather") {
    static const char *W[][2] = {{"sunny", "sonnig"}, {"clear-night", "klar"}, {"cloudy", "bewölkt"}, {"partlycloudy", "teils bewölkt"},
                                 {"rainy", "Regen"}, {"pouring", "Starkregen"}, {"snowy", "Schnee"}, {"snowy-rainy", "Schneeregen"},
                                 {"fog", "Nebel"}, {"windy", "windig"}, {"windy-variant", "windig"}, {"lightning", "Gewitter"},
                                 {"lightning-rainy", "Gewitter"}, {"hail", "Hagel"}, {"exceptional", "Unwetter"}};
    for (auto &w : W)
      if (st == w[0]) return tr(w[1]);
  }
  if (dom == "sun") return tr(st == "above_horizon" ? "Tag" : "Nacht");
  if (dom == "update") return tr(st == "on" ? "Update da" : "aktuell");
  if (dom == "timer") {
    if (st == "active") return tr("läuft");
    if (st == "paused") return tr("Pause");
    if (st == "idle") return tr("bereit");
  }
  if (!strcmp(s, "on")) return tr("An");
  if (!strcmp(s, "off")) return tr("Aus");
  return st;
}

const char *sensor_icon(const char *dc, const std::string &unit) {
  if (in(dc, {"temperature"}) || unit == "°C" || unit == "°F") return ICON_THERMO;
  if (in(dc, {"humidity", "moisture", "water", "precipitation", "precipitation_intensity", "volume_flow_rate"})) return ICON_DROP;
  if (in(dc, {"battery"})) return ICON_BATTERY;
  if (in(dc, {"power", "energy", "current", "voltage", "apparent_power", "reactive_power", "power_factor", "frequency"})) return ICON_LIGHTNING;
  if (in(dc, {"illuminance", "irradiance"})) return ICON_SUN;
  if (in(dc, {"wind_speed", "carbon_dioxide", "pm25", "pm10", "aqi", "volatile_organic_compounds", "pressure", "atmospheric_pressure"})) return ICON_WIND;
  if (in(dc, {"gas"})) return ICON_FLAME;
  if (in(dc, {"timestamp", "duration", "date"})) return ICON_CLOCK;
  if (in(dc, {"signal_strength"})) return ICON_WIFI;
  return ICON_INFO;
}

std::string friendly(const std::string &id, JsonObjectConst a) {
  const char *n = a["friendly_name"] | "";
  return *n ? std::string(n) : id;
}

std::string js_str(const char *s) {   // Text als JSON-Zeichenkette
  JsonDocument d;
  d.set(s);
  std::string r;
  serializeJson(d, r);
  return r;
}

}  // namespace

// ---------------------------------------------------------------- oeffentliche Funktionen
std::string ha_domain(const std::string &k) {
  size_t a = ha_is_key(k) ? 3 : 0;
  size_t dot = k.find('.', a);
  return dot == std::string::npos ? std::string() : k.substr(a, dot - a);
}

bool ha_is_ctl_key(const std::string &key) {
  if (!ha_is_key(key)) return false;
  std::string d = ha_domain(key);
  return d == "light" || d == "switch" || d == "input_boolean" || d == "siren";
}

void ha_begin() {
  s_mx = xSemaphoreCreateRecursiveMutex();
  Preferences p;
  p.begin("ha", true);
  s_cfg.on = p.getBool("on", false);
  s_cfg.url = p.getString("url", "").c_str();
  s_cfg.token = p.getString("tok", "").c_str();
  p.end();
  Lock l;
  if (!s_cfg.on) snprintf(s_status, sizeof(s_status), "%s", tr("Ausgeschaltet"));
  start_task_locked();
}

HaCfg ha_cfg() {
  Lock l;
  return s_cfg;
}

void ha_set_cfg(const HaCfg &c) {
  Preferences p;
  p.begin("ha", false);
  p.putBool("on", c.on);
  p.putString("url", c.url.c_str());
  p.putString("tok", c.token.c_str());
  p.end();
  Lock l;
  s_cfg = c;
  s_cfg_ver++;
  start_task_locked();
}

HaInfo ha_info() {
  Lock l;
  HaInfo i;
  i.on = s_cfg.on;
  i.configured = !s_cfg.url.empty() && !s_cfg.token.empty();
  i.connected = s_connected;
  i.status = s_status;
  i.version = s_ha_version;
  for (auto &e : s_ents)
    if (e->have) i.entities++;
  return i;
}

bool ha_connected() { return s_connected; }
bool ha_is_own(const std::string &entity_id) {
  if (!s_mx) return false;
  Lock l;
  Ent *e = find(entity_id);
  return e && e->have && e->own;
}
uint32_t ha_version() { return s_ver; }

std::string ha_http_base() {
  Url u;
  std::string url;
  {
    Lock l;
    url = s_cfg.url;
  }
  if (url.empty() || !parse_url(url, u)) return "";
  return std::string(u.tls ? "https://" : "http://") + u.host + ":" + std::to_string(u.port);
}
std::string ha_token() {
  Lock l;
  return s_cfg.token;
}

void ha_want(const std::vector<std::string> &ids) {
  Lock l;
  std::vector<std::string> v = ids;
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  if (v == s_want) return;
  s_want = v;
  s_want_ver++;
}

bool ha_with(const std::string &id, const std::function<void(const std::string &, JsonObjectConst)> &fn) {
  if (!s_mx) return false;
  Lock l;
  Ent *e = find(id);
  if (!e || !e->have || e->own) return false;
  if (!e->attrs.is<JsonObject>()) e->attrs.to<JsonObject>();
  fn(e->state, e->attrs.as<JsonObjectConst>());
  return true;
}

bool ha_call(const char *domain, const char *service, const std::string &entity_id, const std::string &data_json) {
  if (!s_connected) return false;
  JsonDocument d(&s_ps);
  d["type"] = "call_service";
  d["domain"] = domain;
  d["service"] = service;
  if (!data_json.empty()) {
    JsonDocument sd(&s_ps);
    if (!deserializeJson(sd, data_json) && sd.is<JsonObject>()) d["service_data"] = sd;
  }
  if (!entity_id.empty()) d["target"]["entity_id"] = entity_id;
  std::string m;
  serializeJson(d, m);
  Lock l;
  if (s_out.size() > 32) return false;
  Ent *e = find(entity_id);
  if (e && e->own) return false;   // eigenes Zigbee-Geraet: nie ueber Home Assistant schalten
  s_out.push_back(std::move(m));
  if (e) e->pending_until = millis() + 3000;
  s_ver++;
  return true;
}

// ---------------------------------------------------------------- Sprachassistent
bool ha_voice_start(bool want_tts, bool wake_in_ha, HaVoiceCb cb) {
  if (!s_connected || !s_mx) return false;
  Lock l;
  if (s_voice.active || s_voice.want_start) return false;
  s_voice = Voice();
  s_voice.want_start = true;
  s_voice.want_tts = want_tts;
  s_voice.wake = wake_in_ha;
  s_voice.cb = cb;
  return true;
}
void ha_voice_audio(const int16_t *pcm, size_t samples) {
  if (!s_mx) return;
  Lock l;
  if (!(s_voice.active || s_voice.want_start) || s_voice.want_end) return;
  if (s_voice.audio.size() + samples * 2 > VOICE_BUF_MAX) return;   // HA nimmt nicht ab: nicht endlos puffern
  const uint8_t *p = (const uint8_t *)pcm;
  s_voice.audio.insert(s_voice.audio.end(), p, p + samples * 2);
}
void ha_voice_end() {
  if (!s_mx) return;
  Lock l;
  s_voice.want_end = true;
}
void ha_voice_cancel() {
  if (!s_mx) return;
  Lock l;
  s_voice.cb = nullptr;
  s_voice.want_start = false;
  s_voice.want_end = true;
}
bool ha_voice_active() {
  if (!s_mx) return false;
  Lock l;
  return s_voice.active || s_voice.want_start;
}

// ---------------------------------------------------------------- Lampen/Schalter als ControlView
bool ha_ctl_get(const std::string &key, ControlView &v) {
  std::string id = ha_entity_of(key), dom = ha_domain(key);
  if (id.empty() || !s_mx) return false;
  Lock l;
  Ent *e = find(id);
  if (!e || !e->have || e->own) return false;
  JsonObjectConst a = e->attrs.as<JsonObjectConst>();
  v = ControlView();
  v.key = key;
  v.ieee = id;
  v.name = friendly(id, a);
  v.vendor = "Home Assistant";
  v.model = dom == "light" ? tr("Licht") : tr("Schalter");
  v.kind = dom == "light" ? CTL_LIGHT : CTL_SWITCH;
  v.online = s_connected && e->state != "unavailable";
  v.known = e->state == "on" || e->state == "off";
  v.on = e->state == "on";
  v.pending = e->pending_until && (int32_t)(e->pending_until - millis()) > 0;
  if (dom == "light") {
    for (JsonVariantConst m : a["supported_color_modes"].as<JsonArrayConst>()) {
      const char *cm = m | "";
      if (in(cm, {"hs", "xy", "rgb", "rgbw", "rgbww"})) v.color = COLOR_HS;
      if (!strcmp(cm, "color_temp")) v.has_ct = true;
      if (strcmp(cm, "onoff")) v.has_bri = true;
    }
    v.bri_max = 255;
    if (a["brightness"].is<int>()) v.bri = a["brightness"].as<int>();
    int kmin = a["min_color_temp_kelvin"] | 2000, kmax = a["max_color_temp_kelvin"] | 6500;
    if (kmin > 0 && kmax > kmin) {
      v.ct_min = 1000000 / kmax;
      v.ct_max = 1000000 / kmin;
    }
    int k = a["color_temp_kelvin"] | 0;
    if (k > 0) v.ct = 1000000 / k;
    JsonArrayConst hs = a["hs_color"].as<JsonArrayConst>();
    if (!hs.isNull() && hs.size() == 2) {
      v.hue = hs[0] | 0.0f;
      v.sat = hs[1] | 0.0f;
    }
    const char *cm = a["color_mode"] | "";
    if (!strcmp(cm, "color_temp")) v.cmode = "color_temp";
    else if (v.hue >= 0 && v.color) v.cmode = "hs";
  }
  return true;
}

static const char *ctl_domain(const std::string &key) {
  return ha_domain(key) == "light" ? "light" : "homeassistant";
}
void ha_ctl_set_on(const std::string &key, bool on) { ha_call(ctl_domain(key), on ? "turn_on" : "turn_off", ha_entity_of(key)); }
void ha_ctl_toggle(const std::string &key) {
  ControlView v;
  if (ha_ctl_get(key, v) && v.known) ha_ctl_set_on(key, !v.on);
  else ha_call(ctl_domain(key), "toggle", ha_entity_of(key));
}
void ha_ctl_set_brightness_pct(const std::string &key, int pct) {
  ha_call("light", "turn_on", ha_entity_of(key), "{\"brightness_pct\":" + std::to_string(std::max(1, std::min(100, pct))) + "}");
}
void ha_ctl_set_ct(const std::string &key, int mired) {
  if (mired <= 0) return;
  ha_call("light", "turn_on", ha_entity_of(key), "{\"color_temp_kelvin\":" + std::to_string(1000000 / mired) + "}");
}
void ha_ctl_set_color_hs(const std::string &key, float hue, float sat) {
  char b[64];
  snprintf(b, sizeof(b), "{\"hs_color\":[%.1f,%.1f]}", hue, sat);
  ha_call("light", "turn_on", ha_entity_of(key), b);
}

// ---------------------------------------------------------------- Wert-Kachel
// ---- Energiefluss
std::string ha_power_text(float w) {
  float a = fabsf(w);
  if (a < 1000) return num_text(roundf(w), 0) + NNBSP + "W";
  return num_text(w / 1000.0f, a < 10000 ? 2 : 1) + NNBSP + "kW";
}
// Diagnose (serieller Befehl "energy"): was Home Assistant geliefert hat und was die Sensoren gerade melden
void ha_energy_diag(void (*line)(const char *)) {
  if (!s_mx) return;
  Lock l;
  char b[200];
  snprintf(b, sizeof(b), "Energie: %s%s", s_energy.loaded ? "Einstellungen geladen" : "noch keine Antwort",
           s_energy.failed ? " (Fehler)" : "");
  line(b);
  const char *names[] = {"Netz", "Solar", "Batterie", "Haus"};
  std::vector<EnergySrc> *lists[] = {&s_energy.grid, &s_energy.solar, &s_energy.batt, &s_energy.home};
  for (int i = 0; i < 4; i++)
    for (auto &src : *lists[i]) {
      Ent *e = find(src.id);
      std::string unit = e ? std::string(e->attrs["unit_of_measurement"] | "?") : "";
      snprintf(b, sizeof(b), "  %s %c %s = %s %s", names[i], src.sign < 0 ? '-' : '+', src.id.c_str(),
               e && e->have ? e->state.c_str() : "(kein Wert)", unit.c_str());
      line(b);
    }
  for (auto &id : s_energy.soc) {
    Ent *e = find(id);
    snprintf(b, sizeof(b), "  Ladestand %s = %s", id.c_str(), e && e->have ? e->state.c_str() : "(kein Wert)");
    line(b);
  }
  for (size_t i = 0; i < s_energy.raw.size(); i += 180) {
    snprintf(b, sizeof(b), "  roh: %s", s_energy.raw.substr(i, 180).c_str());
    line(b);
  }
}

bool ha_energy(HaEnergy &out) {
  out = HaEnergy();
  if (!s_mx) return false;
  Lock l;
  if (!s_connected) {
    out.note = tr("Home Assistant ist nicht verbunden.");
    return false;
  }
  if (!s_energy.loaded) return false;   // Anfrage laeuft
  if (s_energy.failed || (s_energy.grid.empty() && s_energy.solar.empty() && s_energy.batt.empty())) {
    out.note = tr("In Home Assistant sind unter Einstellungen > Dashboards > Energie keine Leistungssensoren eingetragen.");
    return false;
  }
  // Rechnung wie die Live-Ansicht von Home Assistant (_computePowerData in hui-power-sankey-card.ts, Apache-2.0):
  // Wert eines Sensors in Watt; false = (noch) keine Zahl -> zaehlt als 0
  auto watt = [&](const EnergySrc &src, float &v) {
    Ent *e = find(src.id);
    if (!e || !e->have || !is_num(e->state)) return false;
    v = strtof(e->state.c_str(), nullptr);
    std::string unit = e->attrs["unit_of_measurement"] | "W";
    if (unit == "kW") v *= 1000;
    else if (unit == "MW") v *= 1000000;
    else if (unit == "mW") v /= 1000;
    v *= src.sign;
    return true;
  };
  bool got_grid = false, got_solar = false, got_batt = false, got_home = false;
  float v = 0, net_batt = 0;
  for (auto &src : s_energy.solar)   // Solar zaehlt nur, solange es liefert
    if (watt(src, v)) {
      got_solar = true;
      if (v > 0) out.solar += v;
    }
  for (auto &src : s_energy.grid)    // jeder Anschluss einzeln: + = Bezug, - = Einspeisung
    if (watt(src, v)) {
      got_grid = true;
      if (v > 0) out.grid_in += v;
      else out.grid_out += -v;
    }
  for (auto &src : s_energy.batt)    // alle Batterien zusammen, dann die Richtung: + = Entladen
    if (watt(src, v)) {
      got_batt = true;
      net_batt += v;
    }
  if (net_batt > 0) out.batt_out = net_batt;
  else out.batt_in = -net_batt;
  if (!s_energy.home.empty() && watt(s_energy.home[0], v)) {
    got_home = true;
    out.home = v;
  }
  out.has_home = got_home;
  out.has_grid = !s_energy.grid.empty();
  out.has_solar = !s_energy.solar.empty();
  out.has_batt = !s_energy.batt.empty();
  for (auto &id : s_energy.soc) {
    Ent *e = find(id);
    if (e && e->have && is_num(e->state)) out.soc = constrain((int)lroundf(strtof(e->state.c_str(), nullptr)), 0, 100);
  }
  if (!got_grid && !got_solar && !got_batt) return false;   // Sensoren sind bestellt, Werte kommen gleich
  out.ready = true;
  return true;
}

bool ha_tile(const std::string &key, HaTile &t) {
  t = HaTile();
  if (ha_is_energy_key(key)) {   // eigene Zeichnung (ui/ui_energy.cpp), hier nur Name und Symbol
    t.found = true;
    t.name = tr("Energiefluss");
    t.icon = ICON_LIGHTNING;
    t.value = "";
    return true;
  }
  std::string id = ha_entity_of(key), dom = ha_domain(key);
  if (id.empty()) return false;
  t.name = id;
  t.icon = ICON_INFO;
  t.value = "–";
  t.dim = true;
  bool ok = ha_with(id, [&](const std::string &st, JsonObjectConst a) {
    t.found = true;
    t.name = friendly(id, a);
    const char *dc = a["device_class"] | "";
    std::string unit = a["unit_of_measurement"] | "";
    bool avail = st != "unavailable";
    t.dim = !avail || !s_connected;
    t.value = state_label(dom, st, dc);
    if (dom == "sensor" || dom == "number" || dom == "input_number" || dom == "counter") {
      t.icon = sensor_icon(dc, unit);
      if (is_num(st)) {
        t.value = num_state(st, unit);
        t.accent = !strcmp(dc, "temperature") ? COL_AMBER : COL_BLUE;
        if (!strcmp(dc, "battery") && unit == "%") {
          t.fill = std::max(0, std::min(100, (int)lround(atof(st.c_str()))));
          t.accent = t.fill < 15 ? COL_RED : COL_GREEN;
        }
      }
    } else if (dom == "binary_sensor") {
      bool on = st == "on";
      bool alarm = in(dc, {"smoke", "gas", "carbon_monoxide", "problem", "safety", "tamper", "moisture", "battery", "heat", "cold"});
      t.icon = in(dc, {"door", "window", "opening", "garage_door", "lock"}) ? (in(dc, {"garage_door"}) ? ICON_GARAGE : ICON_DOOR)
               : in(dc, {"motion", "occupancy", "presence", "moving"}) ? ICON_EYE
               : in(dc, {"moisture"}) ? ICON_DROP
               : in(dc, {"battery"}) ? ICON_BATTERY
               : in(dc, {"connectivity"}) ? ICON_WIFI
               : alarm ? ICON_WARNING : ICON_INFO;
      t.lit = on;
      t.accent = on ? (alarm ? COL_RED : COL_AMBER) : COL_GRAY;
    } else if (dom == "climate" || dom == "water_heater") {
      t.icon = ICON_THERMO;
      std::string tu = a["temperature_unit"] | "°C";
      if (a["current_temperature"].is<float>()) t.value = temp_text(a["current_temperature"].as<float>(), tu);
      const char *act = a["hvac_action"] | "";
      std::string sub = state_label(dom, st, dc);
      if (a["temperature"].is<float>() && st != "off") sub = std::string(tr("Ziel ")) + temp_text(a["temperature"].as<float>(), tu) + "  ·  " + sub;
      t.sub = sub;
      t.lit = !strcmp(act, "heating") || !strcmp(act, "cooling");
      t.accent = !strcmp(act, "heating") ? COL_AMBER : !strcmp(act, "cooling") ? COL_BLUE : st == "off" ? COL_GRAY : 0xE9EDF1;
    } else if (dom == "cover" || dom == "valve") {
      t.icon = in(dc, {"garage", "gate"}) ? ICON_GARAGE : in(dc, {"door"}) ? ICON_DOOR : dom == "valve" ? ICON_PIPE : ICON_LIST;
      if (a["current_position"].is<int>()) {
        int pos = a["current_position"].as<int>();
        t.sub = t.value;
        t.value = std::to_string(pos) + NNBSP + "%";
      }
      t.lit = st != "closed";
      t.accent = t.lit ? COL_BLUE : COL_GRAY;
    } else if (dom == "lock") {
      t.icon = ICON_LOCK;
      t.lit = st != "locked";
      t.accent = st == "locked" ? COL_GREEN : st == "jammed" ? COL_RED : COL_AMBER;
    } else if (dom == "media_player") {
      t.icon = in(dc, {"tv"}) ? ICON_TV : ICON_SPEAKER;
      const char *title = a["media_title"] | "";
      const char *artist = a["media_artist"] | "";
      if (*title) t.sub = *artist ? std::string(artist) + " – " + title : std::string(title);
      t.lit = st == "playing";
      t.accent = t.lit ? COL_AMBER : COL_GRAY;
      t.tap = (st == "playing" || st == "paused") ? 1 : 0;
    } else if (dom == "scene" || dom == "script" || dom == "button" || dom == "input_button" || dom == "automation") {
      t.icon = dom == "scene" ? ICON_SPARKLE : dom == "automation" ? ICON_GEAR : ICON_WAND;
      t.value = "";
      t.sub = tr("Tippen zum Starten");
      t.lit = dom == "script" && st == "on";
      if (dom == "automation" && st == "off") t.sub = tr("ausgeschaltet");
      t.accent = t.lit ? COL_AMBER : COL_BLUE;
      t.tap = 1;
    } else if (dom == "fan" || dom == "humidifier") {
      t.icon = dom == "fan" ? ICON_FAN : ICON_DROP;
      bool on = st == "on";
      if (on && a["percentage"].is<int>()) t.value = std::to_string(a["percentage"].as<int>()) + NNBSP + "%";
      if (on && dom == "humidifier" && a["humidity"].is<int>()) t.sub = std::string(tr("Ziel ")) + std::to_string(a["humidity"].as<int>()) + NNBSP + "%";
      t.lit = on;
      t.accent = on ? COL_AMBER : COL_GRAY;
      t.tap = 1;
    } else if (dom == "vacuum" || dom == "lawn_mower") {
      t.icon = ICON_REFRESH;
      t.lit = st == "cleaning" || st == "mowing";
      t.accent = st == "error" ? COL_RED : t.lit ? COL_AMBER : COL_GRAY;
      if (a["battery_level"].is<int>()) t.sub = std::string(tr("Akku ")) + std::to_string(a["battery_level"].as<int>()) + NNBSP + "%";
    } else if (dom == "person" || dom == "device_tracker") {
      t.icon = ICON_HOUSE;
      t.lit = st == "home";
      t.accent = t.lit ? COL_GREEN : COL_GRAY;
    } else if (dom == "weather") {
      t.icon = ICON_SUN;
      t.sub = t.value;
      std::string tu = a["temperature_unit"] | "°C";
      if (a["temperature"].is<float>()) t.value = temp_text(a["temperature"].as<float>(), tu);
      t.accent = COL_AMBER;
    } else if (dom == "alarm_control_panel") {
      t.icon = st == "triggered" ? ICON_SIREN : ICON_LOCK;
      t.lit = st != "disarmed";
      t.accent = st == "triggered" ? COL_RED : st == "disarmed" ? COL_GRAY : COL_GREEN;
    } else if (dom == "sun") {
      t.icon = st == "above_horizon" ? ICON_SUN : ICON_MOON;
      t.accent = COL_AMBER;
    } else if (dom == "select" || dom == "input_select") {
      t.icon = ICON_LIST;
    } else if (dom == "update") {
      t.icon = ICON_REFRESH;
      t.lit = st == "on";
      t.accent = t.lit ? COL_AMBER : COL_GRAY;
    } else if (dom == "timer" || dom == "input_datetime" || dom == "datetime" || dom == "date" || dom == "time") {
      t.icon = ICON_CLOCK;
    } else if (dom == "camera") {
      t.icon = ICON_EYE;
      t.value = "";
      t.sub = tr("Kamera");
    } else {
      t.icon = ICON_INFO;
      if (is_num(st)) t.value = num_state(st, unit);
      t.lit = st == "on";
      if (t.lit) t.accent = COL_AMBER;
    }
  });
  if (!ok) t.sub = ha_is_own(id) ? tr("eigenes Zigbee-Gerät") : s_connected ? tr("nicht in Home Assistant") : tr("Home Assistant nicht verbunden");
  return true;
}

bool ha_tile_tap(const std::string &key, std::string *msg) {
  std::string id = ha_entity_of(key), dom = ha_domain(key);
  std::string st, name;
  if (!ha_with(id, [&](const std::string &s, JsonObjectConst a) {
        st = s;
        name = friendly(id, a);
      }))
    return false;
  auto run = [&](const char *d, const char *svc, const char *text) {
    if (!ha_call(d, svc, id)) {
      if (msg) *msg = tr("Home Assistant ist nicht verbunden.");
      return true;
    }
    if (msg && text) *msg = std::string(tr(text)) + ": " + name;
    return true;
  };
  if (dom == "scene") return run("scene", "turn_on", "Szene gestartet");
  if (dom == "script") return run("script", "turn_on", "Skript gestartet");
  if (dom == "button") return run("button", "press", "Ausgelöst");
  if (dom == "input_button") return run("input_button", "press", "Ausgelöst");
  if (dom == "automation") return run("automation", "trigger", "Automation ausgelöst");
  if (dom == "fan") return run("fan", "toggle", nullptr);
  if (dom == "humidifier") return run("humidifier", "toggle", nullptr);
  if (dom == "media_player" && (st == "playing" || st == "paused")) return run("media_player", "media_play_pause", nullptr);
  return false;
}

// ---------------------------------------------------------------- Bedienfenster
HaSpec ha_spec(const std::string &key) {
  HaSpec sp;
  std::string id = ha_entity_of(key), dom = ha_domain(key);
  HaTile t;
  ha_tile(key, t);
  sp.name = t.name;
  sp.icon = t.icon;
  sp.accent = t.accent;
  sp.line = t.value.empty() ? t.sub : (t.sub.empty() ? t.value : t.value + "  ·  " + t.sub);
  auto btn = [&](std::vector<HaBtn> &list, const char *label, const char *icon, const char *domain, const char *service,
                 const std::string &data = "", bool active = false, bool confirm = false) {
    HaBtn b;
    b.label = label;
    b.icon = icon;
    b.domain = domain;
    b.service = service;
    b.data = data;
    b.active = active;
    b.confirm = confirm;
    list.push_back(b);
  };
  sp.found = ha_with(id, [&](const std::string &st, JsonObjectConst a) {
    const char *d = dom.c_str();
    int feat = a["supported_features"] | 0;
    const char *dc = a["device_class"] | "";
    std::string unit = a["unit_of_measurement"] | "";
    auto row = [&](const char *title, const std::string &v) {
      if (!v.empty()) sp.rows.push_back({tr(title), v});
    };
    auto slider = [&](const char *label, const char *u, float mn, float mx, float stp, float val, const char *domain,
                      const char *service, const char *field, float scale = 1) {
      if (!(mx > mn)) return;
      HaSlider s;
      s.label = tr(label);
      s.unit = u;
      s.min = mn;
      s.max = mx;
      s.step = stp > 0 ? stp : 1;
      s.value = std::max(mn, std::min(mx, val));
      s.domain = domain;
      s.service = service;
      s.field = field;
      s.scale = scale;
      sp.sliders.push_back(s);
    };
    if (dom == "climate" || dom == "water_heater") {
      std::string tu = a["temperature_unit"] | "°C";
      if (a["temperature"].is<float>() || (feat & 1))
        slider("Zieltemperatur", tu.c_str(), a["min_temp"] | 7.0f, a["max_temp"] | 35.0f, a["target_temp_step"] | 0.5f,
               a["temperature"] | (a["current_temperature"] | 20.0f), d, "set_temperature", "temperature");
      sp.opt_title = tr("Betriebsart");
      const char *list = dom == "climate" ? "hvac_modes" : "operation_list";
      for (JsonVariantConst m : a[list].as<JsonArrayConst>()) {
        const char *mode = m | "";
        std::string data = std::string(dom == "climate" ? "{\"hvac_mode\":" : "{\"operation_mode\":") + js_str(mode) + "}";
        btn(sp.options, state_label(dom, mode, "").c_str(), nullptr, d, dom == "climate" ? "set_hvac_mode" : "set_operation_mode", data, st == mode);
      }
      if (a["current_temperature"].is<float>()) row("Ist", temp_text(a["current_temperature"].as<float>(), tu));
      if (a["current_humidity"].is<float>()) row("Luftfeuchte", num_text(a["current_humidity"].as<float>(), 0) + NNBSP + "%");
      if (a["preset_mode"].is<const char *>()) row("Voreinstellung", a["preset_mode"].as<const char *>());
      if (a["fan_mode"].is<const char *>()) row("Lüfter", a["fan_mode"].as<const char *>());
    } else if (dom == "cover" || dom == "valve") {
      bool v = dom == "valve";
      btn(sp.buttons, "Auf", nullptr, d, v ? "open_valve" : "open_cover", "", st == "open" || st == "opening");
      if (feat & 8) btn(sp.buttons, "Stopp", nullptr, d, v ? "stop_valve" : "stop_cover");
      btn(sp.buttons, "Zu", nullptr, d, v ? "close_valve" : "close_cover", "", st == "closed" || st == "closing");
      if ((feat & 4) && a["current_position"].is<int>())
        slider("Position", "%", 0, 100, 1, a["current_position"].as<int>(), d, v ? "set_valve_position" : "set_cover_position", "position");
      if (!v && (feat & 128) && a["current_tilt_position"].is<int>())
        slider("Lamellen", "%", 0, 100, 1, a["current_tilt_position"].as<int>(), d, "set_cover_tilt_position", "tilt_position");
    } else if (dom == "lock") {
      btn(sp.buttons, "Verriegeln", ICON_LOCK, d, "lock", "", st == "locked");
      btn(sp.buttons, "Entriegeln", nullptr, d, "unlock", "", st == "unlocked", true);
      if (feat & 1) btn(sp.buttons, "Öffnen", ICON_DOOR, d, "open", "", false, true);
    } else if (dom == "media_player") {
      if (feat & 16) btn(sp.buttons, "Zurück", ICON_LEFT, d, "media_previous_track");
      if (feat & (1 | 16384)) btn(sp.buttons, st == "playing" ? "Pause" : "Abspielen", nullptr, d, "media_play_pause", "", st == "playing");
      if (feat & 32) btn(sp.buttons, "Weiter", ICON_RIGHT, d, "media_next_track");
      if (feat & (128 | 256)) btn(sp.buttons, st == "off" ? "Einschalten" : "Ausschalten", ICON_POWER, d, st == "off" ? "turn_on" : "turn_off");
      if ((feat & 4) && st != "off") slider("Lautstärke", "%", 0, 100, 1, (a["volume_level"] | 0.0f) * 100, d, "volume_set", "volume_level", 0.01f);
      if (feat & 2048) {
        sp.opt_title = tr("Quelle");
        const char *cur = a["source"] | "";
        int n = 0;
        for (JsonVariantConst m : a["source_list"].as<JsonArrayConst>()) {
          const char *src = m | "";
          if (++n > 16) break;
          btn(sp.options, src, nullptr, d, "select_source", std::string("{\"source\":") + js_str(src) + "}", !strcmp(cur, src));
        }
      }
      row("Titel", a["media_title"] | "");
      row("Interpret", a["media_artist"] | "");
      row("Album", a["media_album_name"] | "");
    } else if (dom == "fan") {
      btn(sp.buttons, st == "on" ? "Ausschalten" : "Einschalten", ICON_POWER, d, st == "on" ? "turn_off" : "turn_on", "", st == "on");
      if (feat & 1) slider("Stufe", "%", 0, 100, a["percentage_step"] | 1.0f, a["percentage"] | 0, d, "set_percentage", "percentage");
      if (a["preset_modes"].is<JsonArrayConst>()) {
        sp.opt_title = tr("Voreinstellung");
        const char *cur = a["preset_mode"] | "";
        for (JsonVariantConst m : a["preset_modes"].as<JsonArrayConst>()) {
          const char *pm = m | "";
          btn(sp.options, pm, nullptr, d, "set_preset_mode", std::string("{\"preset_mode\":") + js_str(pm) + "}", !strcmp(cur, pm));
        }
      }
    } else if (dom == "humidifier") {
      btn(sp.buttons, st == "on" ? "Ausschalten" : "Einschalten", ICON_POWER, d, st == "on" ? "turn_off" : "turn_on", "", st == "on");
      slider("Ziel-Luftfeuchte", "%", a["min_humidity"] | 0, a["max_humidity"] | 100, 1, a["humidity"] | 50, d, "set_humidity", "humidity");
      if (a["current_humidity"].is<float>()) row("Ist", num_text(a["current_humidity"].as<float>(), 0) + NNBSP + "%");
    } else if (dom == "number" || dom == "input_number") {
      slider("Wert", unit.c_str(), a["min"] | 0.0f, a["max"] | 100.0f, a["step"] | 1.0f, (float)atof(st.c_str()), d, "set_value", "value");
    } else if (dom == "select" || dom == "input_select") {
      sp.opt_title = tr("Auswahl");
      int n = 0;
      for (JsonVariantConst m : a["options"].as<JsonArrayConst>()) {
        const char *o = m | "";
        if (++n > 24) break;
        btn(sp.options, o, nullptr, d, "select_option", std::string("{\"option\":") + js_str(o) + "}", st == o);
      }
    } else if (dom == "vacuum") {
      btn(sp.buttons, "Start", nullptr, d, "start", "", st == "cleaning");
      btn(sp.buttons, "Pause", nullptr, d, "pause", "", st == "paused");
      btn(sp.buttons, "Zur Station", ICON_HOUSE, d, "return_to_base", "", st == "returning");
      if (a["battery_level"].is<int>()) row("Akku", std::to_string(a["battery_level"].as<int>()) + NNBSP + "%");
    } else if (dom == "lawn_mower") {
      btn(sp.buttons, "Start", nullptr, d, "start_mowing", "", st == "mowing");
      btn(sp.buttons, "Pause", nullptr, d, "pause", "", st == "paused");
      btn(sp.buttons, "Zur Station", ICON_HOUSE, d, "dock", "", st == "docked");
    } else if (dom == "alarm_control_panel") {
      bool code = a["code_arm_required"] | false;
      btn(sp.buttons, "Unscharf", nullptr, d, "alarm_disarm", "", st == "disarmed", true);
      if (feat & 1) btn(sp.buttons, "Zu Hause", ICON_HOUSE, d, "alarm_arm_home", "", st == "armed_home");
      if (feat & 2) btn(sp.buttons, "Abwesend", ICON_LOCK, d, "alarm_arm_away", "", st == "armed_away");
      if (feat & 4) btn(sp.buttons, "Nacht", ICON_MOON, d, "alarm_arm_night", "", st == "armed_night");
      if (code || a["code_format"].is<const char *>()) row("Hinweis", tr("Anlagen mit Code lassen sich hier nicht schalten."));
    } else if (dom == "scene" || dom == "script" || dom == "button" || dom == "input_button") {
      btn(sp.buttons, "Starten", nullptr, d, dom == "button" || dom == "input_button" ? "press" : "turn_on");
      if (dom == "script" && st == "on") btn(sp.buttons, "Stoppen", nullptr, d, "turn_off");
    } else if (dom == "automation") {
      btn(sp.buttons, "Auslösen", nullptr, d, "trigger");
      btn(sp.buttons, st == "on" ? "Ausschalten" : "Einschalten", ICON_POWER, d, st == "on" ? "turn_off" : "turn_on", "", st == "on");
    } else if (dom == "timer") {
      btn(sp.buttons, "Start", nullptr, d, "start", "", st == "active");
      btn(sp.buttons, "Pause", nullptr, d, "pause", "", st == "paused");
      btn(sp.buttons, "Abbrechen", nullptr, d, "cancel");
    } else if (dom == "counter") {
      btn(sp.buttons, "+1", nullptr, d, "increment");
      btn(sp.buttons, "−1", nullptr, d, "decrement");
      btn(sp.buttons, "Zurücksetzen", nullptr, d, "reset", "", false, true);
    } else if (dom == "update") {
      row("Installiert", a["installed_version"] | "");
      row("Verfügbar", a["latest_version"] | "");
      if (st == "on") btn(sp.buttons, "Installieren", nullptr, d, "install", "", false, true);
    } else if (dom == "weather") {
      std::string tu = a["temperature_unit"] | "°C";
      if (a["humidity"].is<float>()) row("Luftfeuchte", num_text(a["humidity"].as<float>(), 0) + NNBSP + "%");
      if (a["pressure"].is<float>()) row("Luftdruck", num_text(a["pressure"].as<float>(), 0) + NNBSP + std::string(a["pressure_unit"] | "hPa"));
      if (a["wind_speed"].is<float>()) row("Wind", num_text(a["wind_speed"].as<float>(), 0) + NNBSP + std::string(a["wind_speed_unit"] | "km/h"));
    } else {
      // Sensoren und alles Unbekannte: nur Werte
      if (*dc) row("Art", dc);
      if (a["battery_level"].is<int>()) row("Akku", std::to_string(a["battery_level"].as<int>()) + NNBSP + "%");
    }
    row("Entität", id);
  });
  if (!sp.found) sp.line = t.sub;
  return sp;
}
