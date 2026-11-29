// Panel -> Home Assistant ueber MQTT-Discovery. Siehe ha_mqtt.h.
#include "ha_mqtt.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <algorithm>
#include <map>
#include <set>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "app_config.h"
#include "audio.h"
#include "board.h"
#include "net.h"
#include "settings.h"
#include "z2m.h"
#include "zb_direct.h"
#include "ui/ui.h"

namespace {

SemaphoreHandle_t s_mx = nullptr;
struct Lock {
  Lock() { xSemaphoreTake(s_mx, portMAX_DELAY); }
  ~Lock() { xSemaphoreGive(s_mx); }
};

std::string s_id, s_base;
bool s_all = false;                     // alles neu melden (unter Sperre)
std::set<std::string> s_dirty;          // Zigbee-Geraete mit neuen Werten (unter Sperre)
bool s_panel_dirty = false;
// Beschreibungen, die der Broker noch von uns gespeichert hat (unter Sperre). Gehoert eine zu einem Geraet, das es am
// Zigbee-Modul nicht mehr gibt, wird sie geloescht – sonst legt Home Assistant das Geraet immer wieder an.
std::set<std::string> s_broker_cfg;
uint32_t s_conn_ms = 0;
bool s_cleaned = false;
// nur im MQTT-Arbeitstask:
std::set<std::string> s_cfg_sent;       // gemeldete Discovery-Themen
std::map<std::string, std::vector<std::string>> s_dev_cfg;   // ieee -> Discovery-Themen (zum Abmelden)
uint32_t s_sig = 0;
bool s_disp_on = true;
int s_disp_pct = -1;

const char *DISC = "homeassistant";
// Kennungen vor der Umbenennung in open-simple-HA: was der Broker davon noch gespeichert hat, wird geloescht,
// damit das alte Geraet aus Home Assistant verschwindet und nichts doppelt steht
const char *OLD_NODE = "hadi" "sp_";
const char *OLD_BASE = "hadi" "splay";

std::string base() {
  if (s_base.empty()) {
    std::string b = settings_copy().mqtt_base.c_str();
    while (!b.empty() && b.back() == '/') b.pop_back();
    // nie in den Bereich von Zigbee2MQTT schreiben; "hadisplay" war die Vorgabe vor der Umbenennung (2026-11-26)
    if (b.empty() || b == "zigbee2mqtt" || b == "hadisplay") b = "open-simple-ha";
    s_base = b + "/" + s_id;
  }
  return s_base;
}

std::string safe(const std::string &s) {   // fuer Themen/Kennungen: nur a-z, 0-9, _ und -
  std::string r;
  for (char c : s) r += (isalnum((unsigned char)c) || c == '_' || c == '-') ? c : '_';
  return r;
}

void pub(const std::string &topic, const JsonDocument &d) {
  std::string s;
  serializeJson(d, s);
  z2m_publish_retained(topic, s);
}

void panel_device(JsonObject dev) {
  dev["identifiers"].to<JsonArray>().add("osha_" + s_id);
  std::string host = settings_copy().hostname.c_str();
  dev["name"] = host.empty() ? std::string(FW_NAME) : host;
  dev["manufacturer"] = "cyclemat";
  dev["model"] = FW_NAME;
  dev["sw_version"] = FW_VERSION;
  String ip = net_ip();
  if (ip.length()) dev["configuration_url"] = std::string("http://") + ip.c_str() + "/";
}

void common(JsonDocument &d, const std::string &uid) {
  d["unique_id"] = uid;
  d["availability_topic"] = base() + "/status";
  d["origin"]["name"] = FW_NAME;
  d["origin"]["sw_version"] = FW_VERSION;
}

// Attribut "open_simple_ha" an der Entitaet: daran erkennt der Editor die eigenen Geraete
void mark_own(JsonDocument &d, const std::string &state_topic) {
  d["json_attributes_topic"] = state_topic;
  d["json_attributes_template"] = "{{ {'open_simple_ha': '" + s_id + "'} | tojson }}";
}

bool send_cfg(const std::string &topic, const JsonDocument &d, const std::string &ieee = "") {
  if (s_cfg_sent.count(topic)) return false;
  s_cfg_sent.insert(topic);
  if (!ieee.empty()) {
    auto &v = s_dev_cfg[ieee];
    if (std::find(v.begin(), v.end(), topic) == v.end()) v.push_back(topic);
  }
  pub(topic, d);
  return true;
}

// ---------------------------------------------------------------- das Panel selbst
void publish_panel_state() {
  JsonDocument d;
  int pct = s_disp_pct >= 0 ? s_disp_pct : g_settings.brightness;
  d["state"] = s_disp_on ? "ON" : "OFF";
  d["brightness"] = std::max(1, pct * 255 / 100);
  pub(base() + "/display", d);
#if WITH_AUDIO
  z2m_publish_retained(base() + "/volume", std::to_string(audio_cfg().alert_vol));
#endif
}

void publish_panel() {
  const std::string b = base(), node = "osha_" + s_id;
  {
    JsonDocument d;
    d["name"] = "Display";
    d["schema"] = "json";
    d["state_topic"] = b + "/display";
    d["command_topic"] = b + "/display/set";
    d["brightness"] = true;
    d["supported_color_modes"].to<JsonArray>().add("brightness");
    d["icon"] = "mdi:tablet-dashboard";
    common(d, node + "_display");
    mark_own(d, b + "/display");
    panel_device(d["device"].to<JsonObject>());
    send_cfg(std::string(DISC) + "/light/" + node + "/display/config", d);
  }
  {   // Hinweis ueber den ganzen Bildschirm (Text, wahlweise mit Kamerabild) – z. B. fuer die Tuerklingel
    JsonDocument d;
    d["name"] = "Hinweis";
    d["command_topic"] = b + "/alert/set";
    d["icon"] = "mdi:message-alert";
    common(d, node + "_alert");
    panel_device(d["device"].to<JsonObject>());
    send_cfg(std::string(DISC) + "/notify/" + node + "/alert/config", d);
  }
#if WITH_AUDIO
  {
    JsonDocument d;
    d["name"] = "Ton";
    d["command_topic"] = b + "/sound/set";
    d["icon"] = "mdi:bell-ring";
    common(d, node + "_sound");
    panel_device(d["device"].to<JsonObject>());
    send_cfg(std::string(DISC) + "/notify/" + node + "/sound/config", d);
  }
  {
    JsonDocument d;
    d["name"] = "Lautstärke Hinweistöne";
    d["state_topic"] = b + "/volume";
    d["command_topic"] = b + "/volume/set";
    d["min"] = 0;
    d["max"] = 100;
    d["step"] = 5;
    d["unit_of_measurement"] = "%";
    d["entity_category"] = "config";
    d["icon"] = "mdi:volume-high";
    common(d, node + "_volume");
    mark_own(d, b + "/display");
    panel_device(d["device"].to<JsonObject>());
    send_cfg(std::string(DISC) + "/number/" + node + "/volume/config", d);
  }
#endif
  z2m_publish_retained(b + "/status", "online");
  publish_panel_state();
}

// ---------------------------------------------------------------- Zigbee-Geraete
struct PropInfo {
  const char *name, *comp, *dev_class, *unit, *state_class;
  bool diag, invert;
};
// Bekannte Werte (Namen wie bei Zigbee2MQTT). Alles andere wird nach dem Typ des Werts gemeldet.
const PropInfo PROPS[] = {
    {"temperature", "sensor", "temperature", "°C", "measurement", false, false},
    {"device_temperature", "sensor", "temperature", "°C", "measurement", true, false},
    {"local_temperature", "sensor", "temperature", "°C", "measurement", false, false},
    {"humidity", "sensor", "humidity", "%", "measurement", false, false},
    {"soil_moisture", "sensor", "moisture", "%", "measurement", false, false},
    {"pressure", "sensor", "atmospheric_pressure", "hPa", "measurement", false, false},
    {"illuminance", "sensor", "illuminance", "lx", "measurement", false, false},
    {"illuminance_lux", "sensor", "illuminance", "lx", "measurement", false, false},
    {"battery", "sensor", "battery", "%", "measurement", true, false},
    {"power", "sensor", "power", "W", "measurement", false, false},
    {"energy", "sensor", "energy", "kWh", "total_increasing", false, false},
    {"current", "sensor", "current", "A", "measurement", false, false},
    {"co2", "sensor", "carbon_dioxide", "ppm", "measurement", false, false},
    {"pm25", "sensor", "pm25", "µg/m³", "measurement", false, false},
    {"voc", "sensor", "volatile_organic_compounds_parts", "ppb", "measurement", false, false},
    {"linkquality", "sensor", "", "lqi", "measurement", true, false},
    {"occupancy", "binary_sensor", "motion", "", "", false, false},
    {"presence", "binary_sensor", "occupancy", "", "", false, false},
    {"contact", "binary_sensor", "door", "", "", false, true},   // contact true = zu
    {"water_leak", "binary_sensor", "moisture", "", "", false, false},
    {"smoke", "binary_sensor", "smoke", "", "", false, false},
    {"gas", "binary_sensor", "gas", "", "", false, false},
    {"carbon_monoxide", "binary_sensor", "carbon_monoxide", "", "", false, false},
    {"vibration", "binary_sensor", "vibration", "", "", false, false},
    {"tamper", "binary_sensor", "tamper", "", "", true, false},
    {"battery_low", "binary_sensor", "battery", "", "", true, false},
};

bool starts(const std::string &s, const char *p) { return s.compare(0, strlen(p), p) == 0; }
// Werte, die schon ueber den Schaltkanal (Licht/Schalter) laufen
bool is_ctl_prop(const std::string &n) {
  return n == "state" || starts(n, "state_") || starts(n, "brightness") || starts(n, "color") || starts(n, "hue") ||
         starts(n, "saturation") || n == "last_seen" || starts(n, "update");
}

void zb_device_block(JsonObject dev, const ZbdDevice &z) {
  dev["identifiers"].to<JsonArray>().add("osha_" + s_id + "_" + safe(z.ieee));
  dev["name"] = !z.name.empty() ? z.name : !z.desc.empty() ? z.desc : !z.model.empty() ? z.model : z.ieee;
  if (!z.mf.empty()) dev["manufacturer"] = z.mf;
  if (!z.model.empty()) dev["model"] = z.model;
  dev["via_device"] = "osha_" + s_id;
}

void publish_control(const ZbdDevice &z, const ControlView &v) {
  const std::string ch = v.ep.empty() ? "main" : safe(v.ep);
  const std::string topic = base() + "/zb/" + safe(z.ieee) + "/" + ch;
  const std::string node = "osha_" + s_id, obj = safe(z.ieee) + "_" + ch;
  bool light = v.kind == CTL_LIGHT;
  {
    JsonDocument d;
    if (v.ep.empty()) d["name"] = nullptr;   // Hauptfunktion: Name des Geraets
    else d["name"] = v.ep;
    d["state_topic"] = topic;
    d["command_topic"] = topic + "/set";
    if (light) {
      d["schema"] = "json";
      d["brightness"] = v.has_bri;
      d["brightness_scale"] = v.bri_max;
      JsonArray modes = d["supported_color_modes"].to<JsonArray>();
      if (v.color != COLOR_NONE) modes.add("hs");
      if (v.has_ct) {
        modes.add("color_temp");
        d["min_mireds"] = v.ct_min;
        d["max_mireds"] = v.ct_max;
      }
      if (!modes.size()) modes.add(v.has_bri ? "brightness" : "onoff");
    } else {
      d["value_template"] = "{{ value_json.state }}";
      d["payload_on"] = "ON";
      d["payload_off"] = "OFF";
    }
    common(d, node + "_" + obj);
    mark_own(d, topic);
    zb_device_block(d["device"].to<JsonObject>(), z);
    send_cfg(std::string(DISC) + (light ? "/light/" : "/switch/") + node + "/" + obj + "/config", d, z.ieee);
  }
  JsonDocument st;
  st["state"] = v.on ? "ON" : "OFF";
  if (light) {
    if (v.has_bri && v.bri >= 0) st["brightness"] = v.bri;
    const char *mode = (v.cmode == "color_temp" && v.has_ct) ? "color_temp" : v.color != COLOR_NONE ? "hs"
                       : v.has_ct ? "color_temp" : v.has_bri ? "brightness" : "onoff";
    st["color_mode"] = mode;
    if (v.has_ct && v.ct > 0) st["color_temp"] = v.ct;
    if (v.color != COLOR_NONE && v.hue >= 0) {
      st["color"]["h"] = v.hue;
      st["color"]["s"] = v.sat < 0 ? 100 : v.sat;
    }
  }
  if (v.known) pub(topic, st);
}

void publish_props(const ZbdDevice &z, const std::vector<std::pair<std::string, std::string>> &props) {
  const std::string topic = base() + "/zb/" + safe(z.ieee) + "/state";
  const std::string node = "osha_" + s_id;
  std::string js = "{";
  int n = 0;
  for (auto &p : props) {
    if (p.second.empty()) continue;
    if (n++) js += ",";
    JsonDocument k;
    k.set(p.first);
    std::string ks;
    serializeJson(k, ks);
    js += ks + ":" + p.second;
    if (is_ctl_prop(p.first)) continue;
    const PropInfo *pi = nullptr;
    for (auto &x : PROPS)
      if (p.first == x.name) pi = &x;
    bool is_bool = p.second == "true" || p.second == "false";
    bool is_text = p.second[0] == '"';
    const char *comp = pi ? pi->comp : is_bool ? "binary_sensor" : "sensor";
    const std::string obj = safe(z.ieee) + "_" + safe(p.first);
    const std::string ctopic = std::string(DISC) + "/" + comp + "/" + node + "/" + obj + "/config";
    if (s_cfg_sent.count(ctopic)) continue;
    JsonDocument d;
    std::string label = p.first;
    std::replace(label.begin(), label.end(), '_', ' ');
    if (!label.empty()) label[0] = toupper((unsigned char)label[0]);
    d["name"] = label;
    d["state_topic"] = topic;
    if (!strcmp(comp, "binary_sensor")) {
      // true/false, "ON"/"OFF" und 1/0 gelten; "contact" ist umgekehrt (true = geschlossen)
      std::string on = "value_json['" + p.first + "'] in [true, 'ON', 'on', 1]";
      bool inv = pi && pi->invert;
      d["value_template"] = "{{ '" + std::string(inv ? "OFF" : "ON") + "' if " + on + " else '" + (inv ? "ON" : "OFF") + "' }}";
      d["payload_on"] = "ON";
      d["payload_off"] = "OFF";
    } else {
      d["value_template"] = "{{ value_json['" + p.first + "'] }}";
      if (pi && *pi->unit) d["unit_of_measurement"] = pi->unit;
      if (pi && *pi->state_class) d["state_class"] = pi->state_class;
      else if (!pi && !is_text) d["state_class"] = "measurement";
      if (p.first == "action") d["icon"] = "mdi:gesture-double-tap";
    }
    if (pi && *pi->dev_class) d["device_class"] = pi->dev_class;
    if (pi && pi->diag) d["entity_category"] = "diagnostic";
    common(d, node + "_" + obj);
    mark_own(d, topic);
    zb_device_block(d["device"].to<JsonObject>(), z);
    send_cfg(ctopic, d, z.ieee);
  }
  js += n ? ",\"open_simple_ha\":\"" + s_id + "\"}" : "\"open_simple_ha\":\"" + s_id + "\"}";
  z2m_publish_retained(topic, js);
}

void publish_device(const ZbdDevice &z, const std::vector<ControlView> &ctl) {
  if (!z.done) return;
  for (auto &v : ctl)
    if (v.ieee == z.ieee) publish_control(z, v);
  publish_props(z, zbd_values(z.ieee));
}

// ---------------------------------------------------------------- Befehle
// Hinweis am Display. Nachricht entweder als Text – ein Wort "camera.xyz" darin waehlt das Kamerabild – oder als
// JSON: {"title":"Haustür","message":"Es klingelt","camera":"camera.hof","sound":"gong","seconds":30}.
// Leere Nachricht oder "close"/"schliessen" blendet den Hinweis aus.
void cmd_alert(const std::string &msg) {
  std::string title, text, camera, sound;
  int seconds = 0;
  if (!msg.empty() && msg[0] == '{') {
    JsonDocument d;
    if (!deserializeJson(d, msg)) {
      title = d["title"] | "";
      text = d["message"] | (d["text"] | "");
      camera = d["camera"] | "";
      sound = d["sound"] | "";
      seconds = d["seconds"] | 0;
    }
  } else if (msg != "close" && msg != "schliessen" && msg != "schließen") {
    size_t i = 0;
    while (i < msg.size()) {   // Woerter durchgehen, "camera.…" herausnehmen
      size_t j = msg.find(' ', i);
      if (j == std::string::npos) j = msg.size();
      std::string w = msg.substr(i, j - i);
      if (w.compare(0, 7, "camera.") == 0 && w.size() > 7 && camera.empty()) camera = w;
      else if (!w.empty()) text += (text.empty() ? "" : " ") + w;
      i = j + 1;
    }
  }
  ui_alert(title, text, camera, seconds);
#if WITH_AUDIO
  if (sound == "gong") audio_tone(AUDIO_TONE_GONG);
  else if (sound == "beep" || sound == "piep") audio_tone(AUDIO_TONE_BEEP);
  else if (sound == "alarm") audio_tone(AUDIO_TONE_ALARM);
  else if (!sound.empty()) audio_sound(sound);
#endif
}

void cmd_display(const char *payload, size_t len) {
  JsonDocument d;
  bool json = !deserializeJson(d, payload, len) && d.is<JsonObject>();
  std::string st = json ? std::string(d["state"] | "") : std::string(payload, len);
  if (json && d["brightness"].is<int>()) {
    s_disp_pct = std::max(1, std::min(100, (d["brightness"].as<int>() * 100 + 127) / 255));
    s_disp_on = true;
  }
  if (st == "OFF") s_disp_on = false;
  else if (st == "ON") s_disp_on = true;
  board_set_backlight(s_disp_on ? (s_disp_pct >= 0 ? s_disp_pct : g_settings.brightness) : 0);
  Lock l;
  s_panel_dirty = true;
}

void cmd_zb(const std::string &ieee_safe, const std::string &ch, const char *payload, size_t len) {
  // Geraet zur (bereinigten) Adresse suchen
  std::string key;
  std::vector<ControlView> all;
  zbd_all(all);
  for (auto &v : all)
    if (safe(v.ieee) == ieee_safe && (v.ep.empty() ? std::string("main") : safe(v.ep)) == ch) key = v.key;
  if (key.empty()) return;
  JsonDocument d;
  if (deserializeJson(d, payload, len) || !d.is<JsonObject>()) {
    std::string s(payload, len);
    if (s == "ON") zbd_set_on(key, true);
    else if (s == "OFF") zbd_set_on(key, false);
    else if (s == "TOGGLE") zbd_toggle(key);
    return;
  }
  const char *st = d["state"] | "";
  if (!strcmp(st, "OFF")) {
    zbd_set_on(key, false);
    return;
  }
  bool done = false;
  if (d["brightness"].is<int>()) {
    zbd_set_brightness_pct(key, std::max(1, std::min(100, (d["brightness"].as<int>() * 100 + 127) / 254)));
    done = true;
  }
  if (d["color_temp"].is<int>()) {
    zbd_set_ct(key, d["color_temp"].as<int>());
    done = true;
  }
  if (d["color"].is<JsonObject>() && d["color"]["h"].is<float>()) {
    zbd_set_color_hs(key, d["color"]["h"].as<float>(), d["color"]["s"] | 100.0f);
    done = true;
  }
  if (!done && !strcmp(st, "ON")) zbd_set_on(key, true);
}

}  // namespace

void ha_mqtt_begin() {
  s_mx = xSemaphoreCreateMutex();
  char b[8];
  snprintf(b, sizeof(b), "%06llx", (unsigned long long)(ESP.getEfuseMac() & 0xFFFFFF));
  s_id = b;
}

std::string ha_mqtt_id() { return s_id; }
std::string ha_mqtt_status_topic() { return base() + "/status"; }

std::vector<std::string> ha_mqtt_topics() {
  s_base.clear();   // Basis-Topic kann in den Einstellungen geaendert worden sein
  const std::string b = base();
  // homeassistant/…: nur der eigene Knoten (zum Aufraeumen) und der Status von HA – sonst wird dort nichts gelesen
  return {b + "/+/set", b + "/zb/+/+/set", std::string(DISC) + "/status", std::string(DISC) + "/+/osha_" + s_id + "/+/config",
          std::string(DISC) + "/+/" + OLD_NODE + s_id + "/+/config", std::string(OLD_BASE) + "/" + s_id + "/#"};
}

void ha_mqtt_on_connect() {
  Lock l;
  s_all = true;
  s_conn_ms = millis();
  s_cleaned = false;
  s_broker_cfg.clear();
}

bool ha_mqtt_handle(const std::string &topic, const char *payload, size_t len) {
  if (topic == std::string(DISC) + "/status") {   // Home Assistant neu gestartet: alles noch einmal melden
    if (len >= 6 && !strncmp(payload, "online", 6)) ha_mqtt_on_connect();
    return true;
  }
  {   // Reste unter den alten Kennungen: gespeicherte Nachricht beim Broker loeschen (leere Nachricht = geloescht)
    const std::string old_state = std::string(OLD_BASE) + "/" + s_id + "/";
    bool old_cfg = topic.find(std::string("/") + OLD_NODE + s_id + "/") != std::string::npos;
    bool old_st = base() + "/" != old_state && topic.compare(0, old_state.size(), old_state) == 0;
    if (old_cfg || old_st) {
      if (len > 0) z2m_publish_retained(topic, "");
      return true;
    }
  }
  const std::string own = std::string(DISC) + "/";
  if (topic.compare(0, own.size(), own) == 0) {
    // eigene Beschreibung, wie sie beim Broker liegt: nur merken (Inhalt wird nicht ausgewertet)
    if (len > 0 && topic.find("/osha_" + s_id + "/") != std::string::npos) {
      Lock l;
      if (s_broker_cfg.size() < 600) s_broker_cfg.insert(topic);
    }
    return true;
  }
  const std::string b = base() + "/";
  if (topic.compare(0, b.size(), b) != 0) return false;
  std::string rest = topic.substr(b.size());
  if (rest.size() < 5 || rest.compare(rest.size() - 4, 4, "/set") != 0) return true;
  rest.erase(rest.size() - 4);
  if (rest == "display") cmd_display(payload, len);
  else if (rest == "alert") cmd_alert(std::string(payload, len));
#if WITH_AUDIO
  else if (rest == "sound") {
    std::string s(payload, len);
    if (s == "stop" || s == "stopp") audio_stop();
    else if (s == "gong" || s.empty()) audio_tone(AUDIO_TONE_GONG);
    else if (s == "beep" || s == "piep") audio_tone(AUDIO_TONE_BEEP);
    else if (s == "alarm") audio_tone(AUDIO_TONE_ALARM);
    else audio_sound(s);   // MP3 aus /sounds auf der SD-Karte (Name ohne .mp3)
  } else if (rest == "volume") {
    AudioCfg c = audio_cfg();
    c.alert_vol = std::max(0, std::min(100, atoi(std::string(payload, len).c_str())));
    audio_set_cfg(c);
    Lock l;
    s_panel_dirty = true;
  }
#endif
  else if (rest.compare(0, 3, "zb/") == 0) {
    size_t sl = rest.find('/', 3);
    if (sl != std::string::npos) cmd_zb(rest.substr(3, sl - 3), rest.substr(sl + 1), payload, len);
  }
  return true;
}

void ha_mqtt_zb_changed(const std::string &ieee) {
  if (!s_mx || ieee.empty()) return;
  Lock l;
  if (s_dirty.size() < 64) s_dirty.insert(ieee);
}

void ha_mqtt_tick() {
  static uint32_t last = 0;
  if (!s_mx || !z2m_connected() || millis() - last < 250) return;
  last = millis();
  bool all, panel;
  std::set<std::string> dirty;
  {
    Lock l;
    all = s_all;
    s_all = false;
    panel = s_panel_dirty;
    s_panel_dirty = false;
    dirty.swap(s_dirty);
  }
  std::vector<ZbdDevice> devs = zbd_devices();
  uint32_t sig = zbd_devices_version();
  for (auto &z : devs) sig = sig * 31 + z.name.size() + (z.done ? 7 : 0);
  if (all) {
    s_cfg_sent.clear();
    publish_panel();
  } else if (panel) {
    publish_panel_state();
  }
  if (all || sig != s_sig) {   // Geraete dazu/weg/umbenannt, neue Kanaele: Beschreibungen neu melden
    s_sig = sig;
    // entfernte Geraete in Home Assistant abmelden (leere Beschreibung)
    for (auto it = s_dev_cfg.begin(); it != s_dev_cfg.end();) {
      bool there = false;
      for (auto &z : devs) there |= z.ieee == it->first;
      if (!there) {
        for (auto &t : it->second) {
          z2m_publish_retained(t, "");
          s_cfg_sent.erase(t);
        }
        z2m_publish_retained(base() + "/zb/" + safe(it->first) + "/state", "");
        it = s_dev_cfg.erase(it);
      } else {
        for (auto &t : it->second) s_cfg_sent.erase(t);   // Namen koennen sich geaendert haben
        ++it;
      }
    }
    for (auto &z : devs) dirty.insert(z.ieee);
  }
  // Einmal je Verbindung, sobald das Zigbee-Modul seine Geraeteliste sicher gemeldet hat: Beschreibungen beim Broker
  // loeschen, deren Geraet es nicht mehr gibt (z. B. entfernt, waehrend das Display aus war)
  if (!s_cleaned && millis() - s_conn_ms > 90000) {
    ZbdInfo zi = zbd_info();
    if (zi.present && zi.ready) {
      s_cleaned = true;
      std::set<std::string> seen;
      {
        Lock l;
        seen.swap(s_broker_cfg);
      }
      int removed = 0;
      for (auto &t : seen) {
        size_t e = t.rfind("/config");
        size_t s = e == std::string::npos ? e : t.rfind('/', e - 1);
        if (s == std::string::npos) continue;
        std::string obj = t.substr(s + 1, e - s - 1);
        if (obj == "display" || obj == "sound" || obj == "volume" || obj == "alert") continue;
        bool known = false;
        for (auto &z : devs) {
          std::string p = safe(z.ieee) + "_";
          known |= obj.compare(0, p.size(), p) == 0;
        }
        if (!known) {
          z2m_publish_retained(t, "");
          s_cfg_sent.erase(t);
          removed++;
        }
      }
      if (removed) log_i("MQTT: %d alte Beschreibungen entfernter Zigbee-Geraete geloescht", removed);
    }
  }
  if (dirty.empty()) return;
  std::vector<ControlView> ctl;
  zbd_all(ctl);
  int n = 0;
  for (auto it = dirty.begin(); it != dirty.end();) {
    if (n >= 3) break;   // gedrosselt: der Rest kommt beim naechsten Durchlauf
    for (auto &z : devs)
      if (z.ieee == *it) publish_device(z, ctl);
    it = dirty.erase(it);
    n++;
  }
  if (!dirty.empty()) {
    Lock l;
    s_dirty.insert(dirty.begin(), dirty.end());
  }
}
