#include "web_server.h"
#include "app.h"
#include "app_config.h"
#include "board.h"
#include "layout.h"
#include "net.h"
#include "settings.h"
#include "z2m.h"
#include "zb_direct.h"
#include "power.h"
#include "audio.h"
#include "dbglog.h"
#include "tailscale.h"
#include "i18n/i18n.h"
#include "backup.h"
#include "rules.h"
#if WITH_RULES
#include "generated/blockly_gz.h"
#endif
#include "sdcard.h"
#include "user_icons.h"
#include "c6_update.h"
#include "generated/editor_html_gz.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "esp_heap_caps.h"
#include "esp_http_server.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "ha.h"
#include "ha_mqtt.h"
#include "voice.h"
#include "esph.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include <algorithm>
#include <set>
#include "ui/ui.h"
#include <Preferences.h>
#include <atomic>

static httpd_handle_t s_srv = nullptr;

// JSON der Webanfragen im PSRAM: sonst landen hunderte kleine Stuecke (Geraeteliste, Layout) im knappen internen RAM
struct WebPsramAlloc : ArduinoJson::Allocator {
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
static WebPsramAlloc s_ps;

// ---------------------------------------------------------------- Helfer
static esp_err_t send_json(httpd_req_t *req, const std::string &s, const char *status = nullptr) {
  if (status) httpd_resp_set_status(req, status);
  httpd_resp_set_type(req, "application/json");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_send(req, s.c_str(), s.size());
}

static esp_err_t send_err(httpd_req_t *req, const char *status, const std::string &msg) {
  JsonDocument d(&s_ps);
  d["error"] = msg;
  std::string s;
  serializeJson(d, s);
  return send_json(req, s, status);
}

static esp_err_t send_ok(httpd_req_t *req) { return send_json(req, "{\"ok\":true}"); }

static std::string query(httpd_req_t *req, const char *key) {
  char q[160] = {0}, v[64] = {0};
  if (httpd_req_get_url_query_str(req, q, sizeof(q)) != ESP_OK) return "";
  if (httpd_query_key_value(q, key, v, sizeof(v)) != ESP_OK) return "";
  return v;
}

static char *read_body(httpd_req_t *req, size_t max, size_t &len) {
  len = req->content_len;
  if (len == 0 || len > max) return nullptr;
  char *buf = (char *)heap_caps_malloc(len + 1, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!buf) return nullptr;
  size_t got = 0;
  while (got < len) {
    int r = httpd_req_recv(req, buf + got, len - got);
    if (r == HTTPD_SOCK_ERR_TIMEOUT) continue;
    if (r <= 0) {
      heap_caps_free(buf);
      return nullptr;
    }
    got += r;
  }
  buf[len] = 0;
  return buf;
}

// ---------------------------------------------------------------- Editor
static esp_err_t h_index(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html; charset=utf-8");
  httpd_resp_set_hdr(req, "Content-Encoding", "gzip");
  httpd_resp_set_hdr(req, "Cache-Control", "no-cache");
  return httpd_resp_send(req, (const char *)EDITOR_HTML_GZ, EDITOR_HTML_GZ_LEN);
}

// ---------------------------------------------------------------- Status
static const char *reset_text() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "Einschalten";
    case ESP_RST_SW: return "Neustart per Software";
    case ESP_RST_PANIC: return "Absturz (Panic)";
    case ESP_RST_INT_WDT: return "Absturz (Interrupt-Watchdog)";
    case ESP_RST_TASK_WDT: return "Absturz (Task-Watchdog)";
    case ESP_RST_WDT: return "Absturz (Watchdog)";
    case ESP_RST_BROWNOUT: return "Unterspannung";
    case ESP_RST_EXT: return "Reset-Taste";
    case ESP_RST_DEEPSLEEP: return "Aufwachen";
    default: return "unbekannt";
  }
}

static esp_err_t h_info(httpd_req_t *req) {
  Settings st = settings_copy();
  JsonDocument d(&s_ps);
  d["fw"] = FW_VERSION;
  {   // HA Display: Editor zeigt die Seite "Home Assistant" und die HA-Entitaeten, keine Camper-Seiten
    d["ha_display"] = true;
    d["name"] = FW_NAME;
    HaInfo hi = ha_info();
    d["hass"]["on"] = hi.on;
    d["hass"]["configured"] = hi.configured;
    d["hass"]["connected"] = hi.connected;
    d["hass"]["status"] = hi.status;
    d["hass"]["id"] = ha_mqtt_id();
  }
  d["round"] = (bool)UI_ROUND;   // rundes Display (CrowPanel 1.46"): der Editor zeigt dann Kreis und Reihenfolge
  d["lcd_w"] = LCD_H_RES;
  d["lcd_h"] = LCD_V_RES;
  d["knob"] = (bool)UI_KNOB;
  d["ledring"] = UI_LEDRING;          // Anzahl LEDs im Ring, 0 = keiner
  d["web_setup"] = (bool)UI_WEB_SETUP; // kein Einstellungsmenue am Display: alles hier im Browser
  d["lang"] = i18n_lang();   // Sprache der Oberflaeche – der Editor folgt ihr
  d["hostname"] = st.hostname;
  d["ip"] = net_ip();
  d["time_valid"] = net_time_valid();
  d["net"]["mode"] = net_mode();
  d["net"]["ap_active"] = net_ap_active();
  d["net"]["ap_ssid"] = st.ap_ssid;
  d["net"]["ap_ip"] = net_ap_ip();
  d["net"]["ap_clients"] = net_ap_clients();
  d["net"]["status"] = net_status_text();
  d["wifi"]["ssid"] = net_ssid();
  d["wifi"]["connected"] = net_connected();
  d["wifi"]["rssi"] = net_rssi();
  d["mqtt"]["connected"] = z2m_connected();
  d["mqtt"]["auto"] = settings_mqtt_auto_active();
  d["mqtt"]["status"] = z2m_status_text();
  d["mqtt"]["devlist"] = z2m_diag_text();
  d["mqtt"]["bridge"] = z2m_bridge_online();
  d["devices"] = (int)z2m_count();
  d["heap"] = (int)heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  d["heap_min"] = (int)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL);
  d["heap_block"] = (int)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL);
  d["reset"] = reset_text();
  d["psram"] = (int)heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
  d["uptime"] = (int)(millis() / 1000);
  d["battery"] = board_battery_voltage();
  PowerInfo pw = power_get();
  if (pw.has_battery) d["battery_pct"] = pw.percent;
  d["power"] = power_src_text(pw.src);
  d["touch"] = board_touch_info();
  d["fs_used"] = (int)LittleFS.usedBytes();
  d["fs_total"] = (int)LittleFS.totalBytes();
  d["sd"]["ok"] = sd_ok();
  d["sd"]["status"] = sd_status();
  d["sd"]["total"] = (double)sd_total();
  d["sd"]["free"] = (double)sd_free();
#if WITH_C6_UPDATE
  {   // Funkchip ESP32-C6: Firmware-Stand, Update nur auf Knopfdruck (POST /api/c6)
    C6Info ci = c6_info();
    d["c6"]["fw"] = ci.fw;
    d["c6"]["host"] = ci.host;
    d["c6"]["ready"] = ci.ready;
    d["c6"]["update"] = ci.update;
    d["c6"]["file"] = ci.file;
    d["c6"]["state"] = ci.state;
    d["c6"]["msg"] = ci.msg;
  }
#endif
  d["screen"]["w"] = LCD_H_RES;
  d["screen"]["h"] = LCD_V_RES;
  d["screen"]["topbar"] = st.bar_min ? 0 : UI_TOPBAR_H;
  d["bar_min"] = st.bar_min;   // schmale Kopfleiste: der Editor laesst Kacheln dann bis ganz nach oben
  // Was die Firmware kann – der Editor zeigt nur passende Einstellungsseiten
  d["feat"]["zbd"] = (bool)WITH_ZB_DIRECT;
#if WITH_AUDIO
  d["feat"]["audio"] = true;
#endif
  d["feat"]["ts"] = (bool)WITH_TAILSCALE;
  for (const char *k : {"ha", "hymer", "hobby", "bms", "sats", "shb"}) d["feat"][k] = false;   // Camper-Teile: nicht eingebaut
  d["feat"]["rules"] = (bool)WITH_RULES;
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

static esp_err_t h_devices(httpd_req_t *req) {
  auto all = z2m_all();
  Layout lay = layout_get();
  JsonDocument d(&s_ps);
  d["connected"] = z2m_connected();
  d["bridge"] = z2m_bridge_online();
  JsonArray arr = d["devices"].to<JsonArray>();
  for (auto &v : all) {
    JsonObject o = arr.add<JsonObject>();
    o["key"] = v.key;
    o["ieee"] = v.ieee;
    if (!v.ep.empty()) o["ep"] = v.ep;
    o["name"] = v.name;
    o["label"] = layout_label(lay, v);
    o["model"] = v.model;
    o["vendor"] = v.vendor;
    o["description"] = v.description;
    o["kind"] = v.kind == CTL_LIGHT ? "light" : "switch";
    o["bri"] = v.has_bri;
    if (v.has_ct) {
      JsonArray ct = o["ct"].to<JsonArray>();
      ct.add(v.ct_min);
      ct.add(v.ct_max);
    }
    if (v.color) o["color"] = (v.color & COLOR_HS) ? "hs" : "xy";
    o["online"] = v.online;
    JsonObject st = o["state"].to<JsonObject>();
    if (v.known) st["on"] = v.on;
    if (v.bri >= 0) st["bri"] = v.bri_pct();
    if (v.ct >= 0) st["ct"] = v.ct;
    if (v.hue >= 0) st["hue"] = v.hue;
    if (v.sat >= 0) st["sat"] = v.sat;
    if (v.cx >= 0) st["x"] = v.cx;
    if (v.cy >= 0) st["y"] = v.cy;
    if (!v.cmode.empty()) st["mode"] = v.cmode;
  }
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

// ---------------------------------------------------------------- Layout
static esp_err_t h_layout_get(httpd_req_t *req) { return send_json(req, layout_json()); }

static esp_err_t h_layout_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 256 * 1024, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere oder zu große Anfrage");
  std::string msg;
  int code = layout_store_json(body, len, query(req, "force") == "1", msg);
  heap_caps_free(body);
  if (code == 409) return send_err(req, "409 Conflict", msg);
  if (code != 200) return send_err(req, code == 400 ? "400 Bad Request" : "500 Internal Server Error", msg);
  app_post(EV_LAYOUT_CHANGED);
  return send_json(req, "{\"ok\":true,\"rev\":" + std::to_string(layout_get().rev) + "}");
}


// ---------------------------------------------------------------- Hintergruende
static bool valid_page(const std::string &p) {
  if (p.empty() || p.size() > 16) return false;
  for (char c : p)
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) return false;
  return true;
}

static esp_err_t h_bg_get(httpd_req_t *req) {
  std::string page = query(req, "page");
  if (!valid_page(page)) return send_err(req, "400 Bad Request", "Seite fehlt");
  std::string path = bg_jpg_path(page);
  FILE *f = path.empty() ? nullptr : fopen(path.c_str(), "rb");
  if (!f) return send_err(req, "404 Not Found", "Kein Hintergrund");
  httpd_resp_set_type(req, "image/jpeg");
  httpd_resp_set_hdr(req, "Cache-Control", "no-cache");
  char *buf = (char *)malloc(8192);
  size_t n;
  while (buf && (n = fread(buf, 1, 8192, f)) > 0) {
    if (httpd_resp_send_chunk(req, buf, n) != ESP_OK) break;
  }
  free(buf);
  fclose(f);
  return httpd_resp_send_chunk(req, nullptr, 0);
}

static esp_err_t h_bg_post(httpd_req_t *req) {
  std::string page = query(req, "page");
  if (!valid_page(page)) return send_err(req, "400 Bad Request", "Seite fehlt");
  if (query(req, "delete") == "1") {
    bg_remove(page);
    layout_refresh_bg();
    app_post(EV_BG_CHANGED, nullptr, page.c_str());
    return send_ok(req);
  }
  if (query(req, "fmt") != "jpg") return send_err(req, "400 Bad Request", "Hintergrund muss als JPEG kommen (fmt=jpg)");
  size_t len = req->content_len;
  if (len == 0 || len > BG_JPG_MAX) return send_err(req, "400 Bad Request", "Bild ist zu groß (höchstens 2 MB)");
  bool on_sd = sd_ok();
  uint64_t room = on_sd ? sd_free() : (uint64_t)(LittleFS.totalBytes() - LittleFS.usedBytes()) + std::max<long>(0, fs_size(bg_jpg_path(page)));
  if (room < len + 128 * 1024) return send_err(req, "400 Bad Request", on_sd ? "SD-Karte ist voll" : "Zu wenig Speicher im Panel – SD-Karte einstecken");
  size_t got;
  char *buf = read_body(req, BG_JPG_MAX, got);
  if (!buf) return send_err(req, "500 Internal Server Error", "Übertragung abgebrochen");
  int w, h;
  if (!bg_jpeg_size((const uint8_t *)buf, got, w, h) || w != LCD_H_RES || h != LCD_V_RES) {
    heap_caps_free(buf);
    return send_err(req, "400 Bad Request", "Bild muss ein JPEG mit 1024×600 Pixeln sein");
  }
  bg_remove(page);   // auch alte Kopien (Flash bzw. Rohbild) loswerden
  bool ok = fs_write(bg_store_path(page), buf, got);
  heap_caps_free(buf);
  layout_refresh_bg();
  app_post(EV_BG_CHANGED, nullptr, page.c_str());
  if (!ok) return send_err(req, "500 Internal Server Error", on_sd ? "Schreiben auf die SD-Karte fehlgeschlagen" : "Speichern im Flash fehlgeschlagen");
  return send_ok(req);
}

// ---------------------------------------------------------------- Eigene Kachel-Symbole (PNG)
#if WITH_USER_ICONS
static esp_err_t h_icons_get(httpd_req_t *req) { return send_json(req, user_icons_json()); }

// POST /api/icons?name=<name>  Body = PNG (vom Editor auf 96 px gebracht) -> Flash; ?delete=1 loescht (nur Flash);
// ?rescan=1 liest Flash und SD-Karte neu ein (nach Kartenwechsel)
static esp_err_t h_icons_post(httpd_req_t *req) {
  if (query(req, "rescan") == "1") {
    app_post(EV_ICONS_CHANGED);
    return send_ok(req);
  }
  std::string name = query(req, "name");
  if (!user_icons_valid_name(name.c_str())) return send_err(req, "400 Bad Request", "Name: 1–20 Zeichen aus a–z, 0–9, - und _");
  if (query(req, "delete") == "1") {
    if (!user_icons_remove(name.c_str())) return send_err(req, "404 Not Found", "Symbol liegt nicht im Flash (SD-Karte am PC bearbeiten)");
    app_post(EV_ICONS_CHANGED);
    return send_ok(req);
  }
  size_t len = req->content_len;
  if (len < 8 || len > USER_ICON_PNG_MAX) return send_err(req, "400 Bad Request", "PNG fehlt oder ist zu groß (höchstens 300 KB)");
  size_t got;
  char *buf = read_body(req, USER_ICON_PNG_MAX, got);
  if (!buf) return send_err(req, "500 Internal Server Error", "Übertragung abgebrochen");
  std::string err;
  bool ok = user_icons_store(name.c_str(), (const uint8_t *)buf, got, err);
  heap_caps_free(buf);
  if (!ok) return send_err(req, "400 Bad Request", err);
  app_post(EV_ICONS_CHANGED);
  return send_ok(req);
}

// GET /api/icon?name=<name> -> die PNG-Datei (Vorschau im Editor und in der Live-Ansicht)
static esp_err_t h_icon_file(httpd_req_t *req) {
  std::string path;
  if (!user_icons_path(query(req, "name").c_str(), path)) return send_err(req, "404 Not Found", "Unbekanntes Symbol");
  FILE *f = fopen(path.c_str(), "rb");
  if (!f) return send_err(req, "404 Not Found", "Datei fehlt");
  httpd_resp_set_type(req, "image/png");
  httpd_resp_set_hdr(req, "Cache-Control", "max-age=86400");   // der Editor haengt ?v= an, wenn sich etwas aendert
  char *buf = (char *)malloc(4096);
  size_t n;
  while ((n = fread(buf, 1, 4096, f)) > 0)
    if (httpd_resp_send_chunk(req, buf, n) != ESP_OK) break;
  free(buf);
  fclose(f);
  return httpd_resp_send_chunk(req, nullptr, 0);
}
#endif

// ---------------------------------------------------------------- Sicherung (SD-Karte)
static esp_err_t h_backup_get(httpd_req_t *req) { return send_json(req, backup_list_json()); }

static esp_err_t h_backup_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 1024, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  std::string msg;
  if (d["create"] | false) {
    std::string name;
    if (!backup_create(name, msg)) return send_err(req, "400 Bad Request", msg);
    JsonDocument r(&s_ps);
    r["ok"] = true;
    r["name"] = name;
    std::string s;
    serializeJson(r, s);
    return send_json(req, s);
  }
  if (d["restore"].is<const char *>()) {
    if (!backup_restore((const char *)d["restore"], msg)) return send_err(req, "500 Internal Server Error", msg);
    app_post(EV_REBOOT);   // Einstellungen und Layout werden beim Start neu gelesen
    return send_ok(req);
  }
  if (d["delete"].is<const char *>()) {
    if (!backup_delete((const char *)d["delete"], msg)) return send_err(req, "400 Bad Request", msg);
    return send_ok(req);
  }
  return send_err(req, "400 Bad Request", "Unbekannter Befehl");
}

// ---------------------------------------------------------------- Einstellungen
static esp_err_t h_settings_get(httpd_req_t *req) {
  Settings st = settings_copy();
  JsonDocument d(&s_ps);
  d["hostname"] = st.hostname;
  d["tz"] = st.tz;
  d["ble"].to<JsonObject>();   // Bluetooth-Geraete gibt es nicht mehr (Feld bleibt fuer den Editor)
  d["mqtt"]["on"] = st.mqtt_on;
  d["mqtt"]["host"] = st.mqtt_host;
  d["mqtt"]["port"] = st.mqtt_port;
  d["mqtt"]["user"] = st.mqtt_user;
  d["mqtt"]["base"] = st.mqtt_base;
  d["mqtt"]["has_pass"] = !st.mqtt_pass.isEmpty();
  d["mqtt"]["auto"] = st.mqtt_auto;
  d["mqd"]["avail"] = false;      // MQTT-Discovery als Eingang und eingebauter Broker: nicht eingebaut
  d["broker"]["avail"] = false;
  d["wifi"]["ssid"] = st.wifi_ssid;
  d["net"]["mode"] = st.net_mode;
  d["net"]["ap_ssid"] = st.ap_ssid;
  d["net"]["ap_pass"] = st.ap_pass;   // steht ohnehin am Panel; noetig, um es dem Nutzer anzuzeigen
  d["net"]["ap_channel"] = st.ap_channel;
  d["display"]["brightness"] = st.brightness;
  d["display"]["dim_after"] = st.dim_after;
  d["display"]["dim_level"] = st.dim_level;
  d["display"]["saver"] = st.saver;
  d["display"]["saver_recolor"] = st.saver_recolor;
  d["display"]["bar_min"] = st.bar_min;
  d["display"]["saver_logo"] = LittleFS.exists("/saver_logo.bin");
  d["net"]["web_mode"] = st.web_mode;
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

static esp_err_t h_settings_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 4096, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  Settings *st = new Settings(settings_copy());
  if (d["hostname"].is<const char *>()) st->hostname = (const char *)d["hostname"];
  if (d["tz"].is<const char *>()) st->tz = (const char *)d["tz"];
  JsonObject m = d["mqtt"];
  if (!m.isNull()) {
    if (m["host"].is<const char *>()) st->mqtt_host = (const char *)m["host"];
    if (m["port"].is<int>()) st->mqtt_port = constrain((int)m["port"], 1, 65535);
    if (m["user"].is<const char *>()) st->mqtt_user = (const char *)m["user"];
    if (m["base"].is<const char *>()) st->mqtt_base = (const char *)m["base"];
    if (m["pass"].is<const char *>() && strlen((const char *)m["pass"]) > 0) st->mqtt_pass = (const char *)m["pass"];
    if (m["clear_pass"] | false) st->mqtt_pass = "";
    if (m["auto"].is<bool>()) st->mqtt_auto = m["auto"].as<bool>();
    if (m["on"].is<bool>()) st->mqtt_on = m["on"].as<bool>();
  }
  JsonObject n = d["net"];
  if (!n.isNull()) {
    if (n["mode"].is<int>()) st->net_mode = constrain((int)n["mode"], 0, 3);
    if (n["ap_ssid"].is<const char *>() && strlen((const char *)n["ap_ssid"]) > 0)
      st->ap_ssid = String((const char *)n["ap_ssid"]).substring(0, 32);
    if (n["ap_pass"].is<const char *>()) {
      String pw = (const char *)n["ap_pass"];
      if (pw.length() > 0 && (pw.length() < 8 || pw.length() > 63)) {
        delete st;
        return send_err(req, "400 Bad Request", "Das WLAN-Passwort braucht 8 bis 63 Zeichen");
      }
      if (pw.length() >= 8) st->ap_pass = pw;
    }
    if (n["ap_channel"].is<int>()) st->ap_channel = constrain((int)n["ap_channel"], 1, 13);
    if (n["web_mode"].is<int>()) st->web_mode = UI_WEB_SETUP ? 0 : ((int)n["web_mode"] ? 1 : 0);   // ohne Menue immer an
  }
  JsonObject di = d["display"];
  if (!di.isNull()) {
    if (di["brightness"].is<int>()) st->brightness = constrain((int)di["brightness"], 3, 100);
    if (di["dim_after"].is<int>()) st->dim_after = constrain((int)di["dim_after"], 0, 7200);
    if (di["dim_level"].is<int>()) st->dim_level = constrain((int)di["dim_level"], 0, 100);
    if (di["saver"].is<int>()) st->saver = constrain((int)di["saver"], 0, 4);
    if (di["saver_recolor"].is<bool>()) st->saver_recolor = di["saver_recolor"].as<bool>();
    if (di["bar_min"].is<bool>()) st->bar_min = di["bar_min"].as<bool>();
  }
  st->hostname.trim();
  st->mqtt_host.trim();
  if (st->hostname.isEmpty()) st->hostname = DEFAULT_HOSTNAME;
  if (st->mqtt_base.isEmpty()) st->mqtt_base = DEFAULT_MQTT_BASE;
  Settings cur = settings_copy();
  bool restart = cur.net_mode != st->net_mode || cur.ap_ssid != st->ap_ssid || cur.ap_pass != st->ap_pass ||
                 cur.ap_channel != st->ap_channel || cur.hostname != st->hostname;
  if (!app_post(EV_SETTINGS_CHANGED, st)) {
    delete st;
    return send_err(req, "503 Service Unavailable", "Panel ist beschäftigt");
  }
  return send_json(req, restart ? "{\"ok\":true,\"restart\":true}" : "{\"ok\":true}");
}

static esp_err_t h_time_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 256, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (!net_time_valid()) net_set_time(d["epoch"] | 0UL);
  return send_ok(req);
}

// Im Panel-WLAN ohne Internet: alle unbekannten Adressen auf den Editor umleiten (Anmeldeseite am Handy)
// Unbekannte Adresse im Panel-WLAN: auf die Panel-Seite umleiten. Das faengt auch die Pruefadressen der Handys ab
// (Android /generate_204, Apple /hotspot-detect.html, Windows /connecttest.txt …) – das Handy zeigt dann die
// Anmeldeseite des WLANs, also den Editor (Captive Portal wie bei WLED).
static esp_err_t h_not_found(httpd_req_t *req, httpd_err_code_t) {
  if (net_ap_active()) {
    static char loc[40];
    snprintf(loc, sizeof(loc), "http://%s/", net_ap_ip().c_str());
    httpd_resp_set_status(req, "302 Found");
    httpd_resp_set_hdr(req, "Location", loc);
    return httpd_resp_send(req, nullptr, 0);
  }
  httpd_resp_send_err(req, HTTPD_404_NOT_FOUND, "Nicht gefunden");
  return ESP_FAIL;
}

static esp_err_t h_wifi_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 1024, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (!e && (d["scan"] | false)) {   // {"scan":true}: WLAN-Suche anstossen, Ergebnis per GET /api/wifi
    net_web_scan_request();
    return send_ok(req);
  }
  if (e || !d["ssid"].is<const char *>()) return send_err(req, "400 Bad Request", "SSID fehlt");
  Settings *st = new Settings(settings_copy());
  st->wifi_ssid = (const char *)d["ssid"];
  st->wifi_pass = d["pass"] | "";
  if (!app_post(EV_WIFI_CHANGED, st)) {
    delete st;
    return send_err(req, "503 Service Unavailable", "Panel ist beschäftigt");
  }
  return send_ok(req);
}

// Ergebnis der WLAN-Suche: {"running":true} oder {"running":false,"failed":false,"nets":[{"ssid","rssi","secure"}]}
static esp_err_t h_wifi_get(httpd_req_t *req) {
  JsonDocument d(&s_ps);
  std::vector<WifiNet> nets;
  bool failed = false;
  bool done = net_web_scan_result(nets, failed);
  d["running"] = !done;
  if (done) {
    d["failed"] = failed;
    JsonArray a = d["nets"].to<JsonArray>();
    for (auto &n : nets) {
      JsonObject o = a.add<JsonObject>();
      o["ssid"] = n.ssid.c_str();
      o["rssi"] = n.rssi;
      o["secure"] = n.secure;
    }
  }
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

// {"devices":true}: Geraeteliste neu holen, sonst Zustaende neu abfragen
static esp_err_t h_refresh(httpd_req_t *req) {
  size_t len = 0;
  char *body = read_body(req, 256, len);
  bool devices = false;
  if (body) {
    JsonDocument d(&s_ps);
    if (!deserializeJson(d, body, len)) devices = d["devices"] | false;
    heap_caps_free(body);
  }
  if (devices) z2m_reload_devices();
  else z2m_refresh_states();
  return send_ok(req);
}

static esp_err_t h_reboot(httpd_req_t *req) {
  send_ok(req);
  app_post(EV_REBOOT);
  return ESP_OK;
}

#if WITH_ZB_DIRECT
// Zigbee direkt (Funkmodul ESP32-H2): Stand, Geraete, letzte Werte, Meldungen des Moduls
static esp_err_t h_zbd_get(httpd_req_t *req) {
  JsonDocument d(&s_ps);
  zbd_status_json(d.to<JsonObject>());
  if (query(req, "cfg") == "1") {   // Geraete-Einstellungen (nach {"cfg_open":ieee}), wie die Einstellungsseite am Panel
    std::vector<ZbdCfgItem> it;
    JsonObject c = d["cfg"].to<JsonObject>();
    c["done"] = zbd_config_get(it);
    JsonArray a = c["items"].to<JsonArray>();
    for (auto &x : it) {
      JsonObject o = a.add<JsonObject>();
      o["name"] = x.name;
      o["unit"] = x.unit;
      if (!x.cur.empty()) o["cur"] = serialized(x.cur);
      o["type"] = x.type;
      o["min"] = x.min;
      o["max"] = x.max;
      o["step"] = x.step;
      JsonArray v = o["values"].to<JsonArray>();
      for (auto &s : x.values) v.add(s);
    }
  }
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

// {"on":bool} | {"permit":Sekunden} | {"send":{"c":…}} (beliebiger Befehl ans Modul, siehe zb_link.h)
static esp_err_t h_zbd_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 1024, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (d["on"].is<bool>()) zbd_set_enabled(d["on"].as<bool>());
  if (d["permit"].is<int>()) zbd_permit(d["permit"].as<int>());
  // Geraete pflegen ohne Panel-Menue (rundes Panel): umbenennen, entfernen, Einstellungen lesen/schreiben
  if (d["rename"].is<JsonObject>()) zbd_rename(d["rename"]["ieee"] | "", d["rename"]["name"] | "");
  if (d["remove"].is<const char *>()) zbd_remove(d["remove"].as<const char *>());
  if (d["cfg_open"].is<const char *>()) zbd_config_open(d["cfg_open"].as<const char *>());
  if (d["cfg_close"] | false) zbd_config_close();
  if (d["set"].is<JsonObject>()) {
    std::string vals;
    serializeJson(d["set"]["p"], vals);
    if (!zbd_set(d["set"]["ieee"] | "", vals)) return send_err(req, "400 Bad Request", "Zigbee-Modul nicht verbunden oder zu viele Werte");
  }
  if (d["send"].is<JsonObject>() && !zbd_send_cmd(d["send"].as<JsonObjectConst>()))
    return send_err(req, "400 Bad Request", "Zigbee-Modul nicht verbunden oder Befehl ungültig");
  return send_ok(req);
}
#endif

#if WITH_RULES
// Regel-Engine: Regeln + Blockly-Arbeitsbereich, Zustand, Auswahl (Zigbee-Geraete, Kacheln)
static esp_err_t h_rules_get(httpd_req_t *req) {
  JsonDocument d(&s_ps);
  rules_json(d.to<JsonObject>());
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}
// {"rules":[…],"ws":{…}} speichern | {"enable":{"i":n,"on":bool}} | {"run":n} (sofort ausfuehren)
static esp_err_t h_rules_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 64 * 1024, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage oder zu gross");
  std::string err;
  {
    JsonDocument d(&s_ps);
    if (deserializeJson(d, body, len, DeserializationOption::NestingLimit(RULES_NESTING))) err = "Ungültiges JSON";
    else if (d["enable"].is<JsonObject>()) rules_set_enabled(d["enable"]["i"] | -1, d["enable"]["on"] | false);
    else if (d["run"].is<int>()) rules_run(d["run"].as<int>());
    else err = rules_save(body, len);
  }
  heap_caps_free(body);
  if (!err.empty()) return send_err(req, "400 Bad Request", err);
  return send_ok(req);
}
// Blockly (Apache-2.0) aus dem Flash, gzip – der Browser haelt es im Zwischenspeicher
static esp_err_t send_gz_js(httpd_req_t *req, const uint8_t *p, size_t n) {
  httpd_resp_set_type(req, "application/javascript; charset=utf-8");
  httpd_resp_set_hdr(req, "Content-Encoding", "gzip");
  httpd_resp_set_hdr(req, "Cache-Control", "max-age=604800");
  return httpd_resp_send(req, (const char *)p, n);
}
static esp_err_t h_blockly(httpd_req_t *req) { return send_gz_js(req, BLOCKLY_JS_GZ, BLOCKLY_JS_GZ_LEN); }
static esp_err_t h_blockly_msg(httpd_req_t *req) {
  if (query(req, "l") == "en") return send_gz_js(req, BLOCKLY_EN_GZ, BLOCKLY_EN_GZ_LEN);
  return send_gz_js(req, BLOCKLY_DE_GZ, BLOCKLY_DE_GZ_LEN);
}
#endif

// Debug-Log: GET = Stand + Dateien | ?ring=1 = Arbeitsspeicher als Text | ?file=log-NNNNN.txt = Datei herunterladen.
// POST {"on":bool} | {"delete":"log-NNNNN.txt"|"*"}
static esp_err_t h_dbglog_get(httpd_req_t *req) {
  if (query(req, "ring") == "1") {
    std::string r = dbglog_ring();
    httpd_resp_set_type(req, "text/plain; charset=utf-8");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    return httpd_resp_send(req, r.data(), r.size());
  }
  std::string f = query(req, "file");
  if (!f.empty()) {
    std::string dir = dbglog_dir();
    if (!dbglog_valid_name(f) || dir.empty()) return send_err(req, "404 Not Found", "Datei unbekannt");
    FILE *fp = fopen((dir + "/" + f).c_str(), "r");
    if (!fp) return send_err(req, "404 Not Found", "Datei nicht gefunden");
    char *buf = (char *)heap_caps_malloc(4096, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!buf) buf = (char *)heap_caps_malloc(4096, MALLOC_CAP_8BIT);
    if (!buf) {
      fclose(fp);
      return send_err(req, "500 Internal Server Error", "Kein Speicher");
    }
    httpd_resp_set_type(req, "text/plain; charset=utf-8");
    std::string cd = "attachment; filename=\"" + f + "\"";
    httpd_resp_set_hdr(req, "Content-Disposition", cd.c_str());
    size_t n;
    esp_err_t e = ESP_OK;
    while (e == ESP_OK && (n = fread(buf, 1, 4096, fp)) > 0) e = httpd_resp_send_chunk(req, buf, n);
    fclose(fp);
    heap_caps_free(buf);
    return e == ESP_OK ? httpd_resp_send_chunk(req, nullptr, 0) : e;
  }
  JsonDocument d(&s_ps);
  d["on"] = dbglog_on();
  d["avail"] = (bool)WITH_DBGLOG;
  std::string dir = dbglog_dir();
  d["files_ok"] = !dir.empty();
  d["sd"] = sd_ok();
  d["current"] = dbglog_current();
  d["lost"] = dbglog_lost();
  d["ring_kb"] = (int)(dbglog_ring_size() / 1024);
  JsonArray a = d["files"].to<JsonArray>();
  for (auto &x : dbglog_files()) {
    JsonObject o = a.add<JsonObject>();
    o["name"] = x.name;
    o["size"] = x.size;
  }
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

#if WITH_TAILSCALE
// Tailscale: GET Stand | POST {"on":bool,"name":"…","key":"tskey-…"|""} bzw. {"logout":true}
static esp_err_t h_ts_get(httpd_req_t *req) {
  TsStatus t = ts_status();
  JsonDocument d(&s_ps);
  d["avail"] = t.avail;
  d["on"] = t.on;
  d["running"] = t.running;
  d["code"] = t.code;
  d["state"] = t.state;
  d["ip"] = t.ip;
  d["url"] = t.url;
  d["name"] = t.name;
  d["has_key"] = t.has_key;
  d["peers"] = t.peers;
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

static esp_err_t h_ts_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 1024, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  memset(body, 0, len);   // enthaelt ggf. den Auth-Key
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (d["logout"] | false) {
    ts_logout();
    return send_ok(req);
  }
  bool on = d["on"] | false;
  std::string name = d["name"] | "", key = d["key"] | "";
  if (key.size() && key.rfind("tskey-", 0) != 0) return send_err(req, "400 Bad Request", "Der Auth-Key beginnt mit „tskey-“.");
  ts_set(d["on"].is<bool>() ? &on : nullptr, d["name"].is<const char *>() ? &name : nullptr,
         d["key"].is<const char *>() ? &key : nullptr);
  return send_ok(req);
}
#endif

// Live-Ansicht: {"key":"…","a":"t"} umschalten bzw. {"key","a":"b|h|c|m|l","v":Zahl} – wird im UI-Task ausgefuehrt

// GET: alle Kacheln wie am Panel berechnet (ui_live_snapshot) – leer, solange der UI-Task noch keinen Stand hat
static esp_err_t h_live_get(httpd_req_t *req) {
  char q[160], key[128] = "";
  if (httpd_req_get_url_query_str(req, q, sizeof(q)) == ESP_OK) httpd_query_key_value(q, "key", key, sizeof(key));
  std::string k = key;
  // %-Kodierung aufloesen (Schluessel wie "bms:aa:bb…" oder "zb:0x…#l2")
  std::string dk;
  for (size_t i = 0; i < k.size(); i++) {
    if (k[i] == '%' && i + 2 < k.size()) {
      dk += (char)strtol(k.substr(i + 1, 2).c_str(), nullptr, 16);
      i += 2;
    } else dk += k[i] == '+' ? ' ' : k[i];
  }
  std::string s = ui_live_snapshot(dk);
  return send_json(req, s.empty() ? std::string("{\"v\":0,\"t\":{}}") : s);
}

static volatile uint32_t s_last_req = 0;   // letzte Anfrage (Webinterface "nur bei Bedarf")

// ---------------------------------------------------------------- Home Assistant (WebSocket-API mit Token)
// GET: Stand; POST {"on":bool,"url":"…","token":"…"} (Token leer/fehlend = unveraendert)
static esp_err_t h_hass_get(httpd_req_t *req) {
  HaCfg c = ha_cfg();
  HaInfo i = ha_info();
  JsonDocument d(&s_ps);
  d["on"] = c.on;
  d["url"] = c.url;
  d["has_token"] = !c.token.empty();
  d["connected"] = i.connected;
  d["status"] = i.status;
  d["version"] = i.version;
  d["entities"] = i.entities;
  d["id"] = ha_mqtt_id();
  d["mqtt"] = z2m_connected();
  d["mqtt_status"] = z2m_status_text();
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}
static esp_err_t h_hass_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 2048, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  HaCfg c = ha_cfg();
  if (d["on"].is<bool>()) c.on = d["on"].as<bool>();
  if (d["url"].is<const char *>()) {
    c.url = d["url"].as<const char *>();
    while (!c.url.empty() && (c.url.back() == ' ' || c.url.back() == '/')) c.url.pop_back();
    while (!c.url.empty() && c.url.front() == ' ') c.url.erase(0, 1);
    if (c.url.size() > 200) return send_err(req, "400 Bad Request", "Adresse zu lang");
  }
  if (d["token"].is<const char *>() && *d["token"].as<const char *>()) {
    c.token = d["token"].as<const char *>();
    while (!c.token.empty() && isspace((unsigned char)c.token.back())) c.token.pop_back();
    while (!c.token.empty() && isspace((unsigned char)c.token.front())) c.token.erase(0, 1);
    if (c.token.size() > 1200) return send_err(req, "400 Bad Request", "Token zu lang");
  }
  if (d["forget"] | false) c.token.clear();
  ha_set_cfg(c);
  return h_hass_get(req);
}
// Sprachassistent: GET Stand; POST {"on":bool,"wake":0|1,"gain":1..30,"speak":bool} | {"go":true} | {"cancel":true}
static esp_err_t h_voice_get(httpd_req_t *req) {
  VoiceCfg c = voice_cfg();
  VoiceInfo i = voice_info();
  JsonDocument d(&s_ps);
  d["avail"] = (bool)WITH_VOICE;
  d["on"] = c.on;
  d["wake"] = c.wake;
  d["gain"] = c.gain;
  d["speak"] = c.speak;
  d["via"] = c.via;
  d["strict"] = c.strict;
  d["word_i"] = c.word;
  JsonArray words = d["words"].to<JsonArray>();
  for (int k = 0; k < voice_word_count(); k++) words.add(voice_word_name(k));
  d["state"] = i.state;
  d["status"] = i.status;
  d["word"] = i.word;
  d["level"] = i.level;
  d["heard"] = i.heard;
  d["reply"] = i.reply;
  d["error"] = i.error;
#if WITH_AUDIO
  d["audio"] = audio_cfg().on;
#endif
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}
static esp_err_t h_voice_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 512, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (d["go"] | false) voice_trigger();
  if (d["cancel"] | false) voice_cancel();
  VoiceCfg c = voice_cfg();
  bool set = false;
  if (d["on"].is<bool>()) c.on = d["on"].as<bool>(), set = true;
  if (d["wake"].is<int>()) c.wake = d["wake"].as<int>() ? VOICE_WAKE_HA : VOICE_WAKE_DEVICE, set = true;
  if (d["gain"].is<int>()) c.gain = (uint8_t)constrain(d["gain"].as<int>(), 1, 30), set = true;
  if (d["speak"].is<bool>()) c.speak = d["speak"].as<bool>(), set = true;
  if (d["word_i"].is<int>()) c.word = (uint8_t)constrain(d["word_i"].as<int>(), 0, 255), set = true;
  if (d["strict"].is<int>()) c.strict = (uint8_t)constrain(d["strict"].as<int>(), 0, 5), set = true;
  if (d["via"].is<int>()) c.via = d["via"].as<int>() ? VOICE_VIA_ESPHOME : VOICE_VIA_TOKEN, set = true;
  if (set) voice_set_cfg(c);
  return h_voice_get(req);
}
// ESPHome-Schnittstelle: GET Stand; POST {"on":bool}
static esp_err_t h_esph_get(httpd_req_t *req) {
  EsphInfo i = esph_info();
  JsonDocument d(&s_ps);
  d["avail"] = (bool)WITH_ESPH;
  d["on"] = i.on;
  d["connected"] = i.connected;
  d["voice"] = i.voice;
  d["status"] = i.status;
  d["client"] = i.client;
  d["ip"] = net_ip();
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}
static esp_err_t h_esph_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 256, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (d["on"].is<bool>()) esph_set_enabled(d["on"].as<bool>());
  return h_esph_get(req);
}
// Alle Entitaeten aus Home Assistant fuer die Geraeteliste des Editors: /api/states wird stueckweise durchgereicht
// (nichts davon bleibt im Panel – bei grossen Installationen sind das mehrere MB).
static esp_err_t h_hass_states(httpd_req_t *req) {
  std::string base = ha_http_base(), tok = ha_token();
  if (base.empty() || tok.empty()) return send_err(req, "409 Conflict", "Home Assistant ist nicht eingerichtet");
  std::string url = base + "/api/states";
  esp_http_client_config_t cfg = {};
  cfg.url = url.c_str();
  cfg.timeout_ms = 10000;
  cfg.buffer_size = 4096;
  if (base.compare(0, 5, "https") == 0) cfg.crt_bundle_attach = esp_crt_bundle_attach;
  esp_http_client_handle_t c = esp_http_client_init(&cfg);
  if (!c) return send_err(req, "500 Internal Server Error", "Kein Speicher");
  std::string auth = "Bearer " + tok;
  esp_http_client_set_header(c, "Authorization", auth.c_str());
  esp_err_t res = ESP_OK;
  if (esp_http_client_open(c, 0) != ESP_OK) {
    res = send_err(req, "502 Bad Gateway", "Home Assistant ist nicht erreichbar");
  } else {
    esp_http_client_fetch_headers(c);
    int status = esp_http_client_get_status_code(c);
    if (status != 200) {
      res = send_err(req, "502 Bad Gateway", status == 401 ? std::string("Home Assistant lehnt das Token ab")
                                                              : "Home Assistant antwortet mit HTTP " + std::to_string(status));
    } else {
      httpd_resp_set_type(req, "application/json");
      httpd_resp_set_hdr(req, "Cache-Control", "no-store");
      char *buf = (char *)heap_caps_malloc(4096, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
      bool ok = buf != nullptr;
      while (ok) {
        int r = esp_http_client_read(c, buf, 4096);
        if (r <= 0) break;
        s_last_req = millis();
        if (httpd_resp_send_chunk(req, buf, r) != ESP_OK) ok = false;
      }
      heap_caps_free(buf);
      res = ok ? httpd_resp_send_chunk(req, nullptr, 0) : ESP_FAIL;
    }
  }
  esp_http_client_close(c);
  esp_http_client_cleanup(c);
  return res;
}

static esp_err_t h_live_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 512, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  std::string key = d["key"] | "", a = d["a"] | "t";
  if (key.empty() || a.size() != 1 || !ui_live_queue(key, a[0], d["v"] | 0))
    return send_err(req, "400 Bad Request", "Befehl nicht angenommen");
  return send_ok(req);
}

static esp_err_t h_dbglog_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 256, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (d["on"].is<bool>()) dbglog_set(d["on"].as<bool>());
  if (d["delete"].is<const char *>() && !dbglog_delete(d["delete"].as<const char *>()))
    return send_err(req, "400 Bad Request", "Datei lässt sich nicht löschen (die aktuelle Datei bleibt, solange der Debug-Log läuft)");
  return send_ok(req);
}



#if WITH_AUDIO
// Ton/Musik: Einstellungen, Zustand, Titel- und Ansagenliste
static esp_err_t h_audio_get(httpd_req_t *req) {
  JsonDocument d(&s_ps);
  AudioCfg c = audio_cfg();
  AudioState st = audio_state();
  d["on"] = c.on;
  d["vol"] = c.vol;
  d["alert_vol"] = c.alert_vol;
  d["sd"] = sd_ok();
  d["playing"] = st.playing;
  d["paused"] = st.paused;
  d["title"] = st.title;
  d["idx"] = st.idx;
  d["status"] = st.status;
  if (c.on && sd_ok()) {
    JsonArray fa = d["files"].to<JsonArray>();
    for (auto &f : audio_files()) fa.add(f);
    JsonArray sa = d["sounds"].to<JsonArray>();
    for (auto &f : audio_sounds()) sa.add(f);
  }
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}

// {"on","vol","alert_vol"} | {"cmd":"play|toggle|stop|next|prev","idx"} | {"tone":0..2} | {"sound":"datei.mp3"}
static esp_err_t h_audio_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 512, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (d["on"].is<bool>() || !d["vol"].isNull() || !d["alert_vol"].isNull()) {
    AudioCfg c = audio_cfg();
    if (d["on"].is<bool>()) c.on = d["on"];
    if (!d["vol"].isNull()) c.vol = d["vol"] | c.vol;
    if (!d["alert_vol"].isNull()) c.alert_vol = d["alert_vol"] | c.alert_vol;
    audio_set_cfg(c);
  }
  if (!audio_cfg().on && (d["cmd"].is<const char *>() || !d["tone"].isNull() || d["sound"].is<const char *>()))
    return send_err(req, "409 Conflict", "Ton ist ausgeschaltet.");
  std::string cmd = d["cmd"] | "";
  if (cmd == "play") audio_play(d["idx"] | -1);
  else if (cmd == "toggle") audio_toggle();
  else if (cmd == "stop") audio_stop();
  else if (cmd == "next") audio_next();
  else if (cmd == "prev") audio_prev();
  if (!d["tone"].isNull()) audio_tone((AudioTone)constrain((int)(d["tone"] | 0), 0, 2));
  if (d["sound"].is<const char *>()) {
    std::string f = d["sound"] | "";
    if (f.find('/') != std::string::npos || f.find("..") != std::string::npos) return send_err(req, "400 Bad Request", "Ungültiger Dateiname");
    audio_sound(f);
  }
  return send_ok(req);
}
#endif



// ---------------------------------------------------------------- Bildschirmschoner
static esp_err_t h_saver_preview(httpd_req_t *req) {
  app_post(EV_SAVER_PREVIEW);
  return send_ok(req);
}

static esp_err_t h_logo_get(httpd_req_t *req) {
  File f = LittleFS.open("/saver_logo.png", "r");
  if (!f) return send_err(req, "404 Not Found", "Kein eigenes Logo");
  httpd_resp_set_type(req, "image/png");
  httpd_resp_set_hdr(req, "Cache-Control", "no-cache");
  char *buf = (char *)malloc(4096);
  size_t n;
  while ((n = f.read((uint8_t *)buf, 4096)) > 0)
    if (httpd_resp_send_chunk(req, buf, n) != ESP_OK) break;
  free(buf);
  f.close();
  return httpd_resp_send_chunk(req, nullptr, 0);
}

// Logo: fmt=bin (uint16 Breite, uint16 Hoehe, dann RGB565+Alpha) oder fmt=png (Vorschau fuer den Editor)
static esp_err_t h_logo_post(httpd_req_t *req) {
  if (query(req, "delete") == "1") {
    LittleFS.remove("/saver_logo.bin");
    LittleFS.remove("/saver_logo.png");
    app_post(EV_SAVER_LOGO);
    return send_ok(req);
  }
  std::string fmt = query(req, "fmt");
  bool bin = fmt == "bin";
  if (!bin && fmt != "png") return send_err(req, "400 Bad Request", "fmt muss bin oder png sein");
  size_t len = req->content_len;
  if (len < 8 || len > 400 * 300 * 3 + 4) return send_err(req, "400 Bad Request", "Logo zu groß (höchstens 400 × 300)");
  const char *tmp = bin ? "/saver_logo.bin.tmp" : "/saver_logo.png.tmp";
  File f = LittleFS.open(tmp, "w");
  if (!f) return send_err(req, "500 Internal Server Error", "Datei konnte nicht angelegt werden");
  char *buf = (char *)malloc(8192);
  size_t got = 0;
  bool ok = true;
  uint8_t hdr[4];
  while (got < len) {
    int r = httpd_req_recv(req, buf, std::min((size_t)8192, len - got));
    if (r == HTTPD_SOCK_ERR_TIMEOUT) continue;
    if (r <= 0) {
      ok = false;
      break;
    }
    if (got < 4)
      for (int i = 0; i < r && got + i < 4; i++) hdr[got + i] = buf[i];
    f.write((const uint8_t *)buf, r);
    got += r;
  }
  free(buf);
  f.close();
  if (ok && bin) {
    uint16_t w = hdr[0] | (hdr[1] << 8), h = hdr[2] | (hdr[3] << 8);
    ok = w && h && w <= 400 && h <= 300 && len == (size_t)w * h * 3 + 4;
  }
  if (!ok) {
    LittleFS.remove(tmp);
    return send_err(req, "400 Bad Request", "Logo-Datei ist ungültig");
  }
  const char *dst = bin ? "/saver_logo.bin" : "/saver_logo.png";
  LittleFS.remove(dst);
  LittleFS.rename(tmp, dst);
  if (bin) app_post(EV_SAVER_LOGO);
  return send_ok(req);
}

// ---------------------------------------------------------------- Funkchip ESP32-C6 (P4)
#if WITH_C6_UPDATE
// POST /api/c6 {"file":false} = Update aus dem Internet, {"file":true} = aus /sd/c6.bin; Stand in /api/info "c6"
static esp_err_t h_c6_post(httpd_req_t *req) {
  size_t len;
  char *body = read_body(req, 512, len);
  bool file = false;
  if (body) {
    JsonDocument d(&s_ps);
    if (!deserializeJson(d, body, len)) file = d["file"] | false;
    heap_caps_free(body);
  }
  std::string err;
  if (!c6_update_start(file, err)) return send_err(req, "409 Conflict", err);
  return send_ok(req);
}
#endif

// ---------------------------------------------------------------- OTA
static esp_err_t h_ota(httpd_req_t *req) {
  const esp_partition_t *part = esp_ota_get_next_update_partition(nullptr);
  if (!part) return send_err(req, "500 Internal Server Error", "Keine OTA-Partition");
  if (req->content_len == 0 || req->content_len > part->size) return send_err(req, "400 Bad Request", "Datei zu groß");
  esp_ota_handle_t h;
  // Stueckweise loeschen (beim Schreiben): OTA_SIZE_UNKNOWN loescht vorab die ganze Partition (> 3 MB, mehrere Sekunden)
  // – waehrenddessen liest niemand vom Netz, und die Verbindung riss beim P4 nach ~130 KB ab
  if (esp_ota_begin(part, OTA_WITH_SEQUENTIAL_WRITES, &h) != ESP_OK) return send_err(req, "500 Internal Server Error", "OTA-Start fehlgeschlagen");
  char *buf = (char *)malloc(8192);
  size_t got = 0;
  bool ok = true;
  while (got < req->content_len) {
    int r = httpd_req_recv(req, buf, std::min((size_t)8192, req->content_len - got));
    if (r == HTTPD_SOCK_ERR_TIMEOUT) continue;
    if (r <= 0 || esp_ota_write(h, buf, r) != ESP_OK) {
      ok = false;
      break;
    }
    got += r;
  }
  free(buf);
  if (!ok) {
    esp_ota_abort(h);
    return send_err(req, "500 Internal Server Error", "Übertragung abgebrochen");
  }
  if (esp_ota_end(h) != ESP_OK) return send_err(req, "400 Bad Request", "Ungültige Firmware-Datei");
  if (esp_ota_set_boot_partition(part) != ESP_OK) return send_err(req, "500 Internal Server Error", "Boot-Partition nicht gesetzt");
  send_ok(req);
  app_post(EV_REBOOT);
  return ESP_OK;
}

// ---------------------------------------------------------------- Start
static const uint32_t WEB_IDLE_MS = 15UL * 60 * 1000;   // "bei Bedarf": so lange ohne Zugriff, dann aus
typedef esp_err_t (*WebHandler)(httpd_req_t *);

// ---------------------------------------------------------------- Zugangspasswort
// Wie bei Satelliten und Victron-Display (devsetup.h): ab Werk "panelsat", beim ersten Oeffnen muss ein eigenes
// vergeben werden; Anmeldung per Cookie "socauth" (4 Sitzungen, nur im RAM), 5 Fehlversuche -> 30 s Pause.
// Alles im httpd-Task; das Zuruecksetzen aus dem Panel-Menue schreibt NVS und setzt nur ein Kennzeichen.
static const char *WEB_DEFAULT_PW = "panelsat";
static std::string s_pw;
static bool s_pw_set = false, s_pw_loaded = false;
static std::string s_tok[4];
static uint8_t s_tok_next = 0, s_fails = 0;
static uint32_t s_lock_until = 0;
static std::atomic<bool> s_pw_reload{false};

static void pw_load() {
  if (s_pw_reload.exchange(false)) {
    s_pw_loaded = false;
    for (auto &t : s_tok) t.clear();   // alle abmelden
  }
  if (s_pw_loaded) return;
  Preferences p;
  bool ok = p.begin("devsetup", true);
  s_pw = ok ? p.getString("apw", WEB_DEFAULT_PW).c_str() : WEB_DEFAULT_PW;
  s_pw_set = ok && p.getBool("pwset", false);
  if (ok) p.end();
  s_pw_loaded = true;
}
static void pw_save() {
  Preferences p;
  if (!p.begin("devsetup", false)) return;
  p.putString("apw", s_pw.c_str());
  p.putBool("pwset", s_pw_set);
  p.end();
}
bool web_password_set() {
  Preferences p;
  bool ok = p.begin("devsetup", true), set = ok && p.getBool("pwset", false);
  if (ok) p.end();
  return set;
}
void web_password_reset() {
  Preferences p;
  if (p.begin("devsetup", false)) {
    p.putString("apw", WEB_DEFAULT_PW);
    p.putBool("pwset", false);
    p.end();
  }
  s_pw_reload = true;
  log_w("Zugangspasswort der Weboberflaeche zurueckgesetzt");
}

static bool web_authed(httpd_req_t *req) {
  pw_load();
  if (!s_pw_set) return false;
  char c[384];
  size_t n = httpd_req_get_hdr_value_len(req, "Cookie");
  if (!n || n >= sizeof(c) || httpd_req_get_hdr_value_str(req, "Cookie", c, sizeof(c)) != ESP_OK) return false;
  const char *p = strstr(c, "socauth=");
  if (!p || strlen(p + 8) < 32) return false;
  std::string t(p + 8, 32);
  for (auto &k : s_tok)
    if (!k.empty() && k == t) return true;
  return false;
}
static esp_err_t web_deny(httpd_req_t *req) {
  httpd_resp_set_status(req, "401 Unauthorized");
  httpd_resp_set_type(req, "application/json");
  return httpd_resp_sendstr(req, s_pw_set ? "{\"auth\":\"login\",\"error\":\"Bitte anmelden.\"}"
                                          : "{\"auth\":\"setup\",\"error\":\"Bitte zuerst ein Zugangspasswort festlegen.\"}");
}
static void new_session(httpd_req_t *req) {
  static char cookie[80];   // httpd merkt sich nur den Zeiger bis zum Senden
  char t[33];
  for (int i = 0; i < 4; i++) snprintf(t + i * 8, 9, "%08lx", (unsigned long)esp_random());
  s_tok[s_tok_next] = t;
  s_tok_next = (s_tok_next + 1) % 4;
  snprintf(cookie, sizeof(cookie), "socauth=%s; Path=/; HttpOnly; SameSite=Strict", t);
  httpd_resp_set_hdr(req, "Set-Cookie", cookie);
}
static bool pw_locked(httpd_req_t *req) {
  if (s_lock_until && (int32_t)(millis() - s_lock_until) < 0) {
    send_err(req, "429 Too Many Requests", "Zu viele Versuche – bitte 30 Sekunden warten.");
    return true;
  }
  s_lock_until = 0;
  return false;
}
static esp_err_t pw_wrong(httpd_req_t *req) {
  if (++s_fails >= 5) {
    s_fails = 0;
    s_lock_until = (millis() + 30000) | 1;
  }
  return send_err(req, "403 Forbidden", "Passwort falsch.");
}

// GET: {"setup":bool,"authed":bool}
static esp_err_t h_auth_get(httpd_req_t *req) {
  pw_load();
  JsonDocument d(&s_ps);
  d["setup"] = !s_pw_set;
  d["authed"] = web_authed(req);
  std::string s;
  serializeJson(d, s);
  return send_json(req, s);
}
// POST {"pw":"…"} = anmelden | {"old":"…","new":"…"} = Passwort festlegen/aendern (erstes Mal mit "panelsat")
static esp_err_t h_auth_post(httpd_req_t *req) {
  pw_load();
  size_t len;
  char *body = read_body(req, 512, len);
  if (!body) return send_err(req, "400 Bad Request", "Leere Anfrage");
  JsonDocument d(&s_ps);
  DeserializationError e = deserializeJson(d, body, len);
  heap_caps_free(body);
  if (e) return send_err(req, "400 Bad Request", "Ungültiges JSON");
  if (pw_locked(req)) return ESP_OK;
  if (d["new"].is<const char *>()) {
    std::string oldp = d["old"] | "", newp = d["new"] | "";
    if (oldp != s_pw) return pw_wrong(req);
    if (newp.size() < 8 || newp.size() > 63) return send_err(req, "400 Bad Request", "Das neue Passwort braucht 8 bis 63 Zeichen.");
    if (newp == WEB_DEFAULT_PW) return send_err(req, "400 Bad Request", "Bitte ein anderes als das Standardpasswort nehmen.");
    s_fails = 0;
    s_pw = newp;
    s_pw_set = true;
    pw_save();
    for (auto &t : s_tok) t.clear();   // alle anderen abmelden
    new_session(req);
    return send_ok(req);
  }
  if (!s_pw_set) return web_deny(req);
  if (s_pw != (const char *)(d["pw"] | "")) return pw_wrong(req);
  s_fails = 0;
  new_session(req);
  return send_ok(req);
}

// Ohne Anmeldung: die Seite selbst (Editor, Captive Portal) und die Anmeldung. /api/rdisp prueft selbst (Zusatzdisplays).
static bool web_open(const char *uri) {
  if (strncmp(uri, "/api/", 5) != 0) return true;
  return !strncmp(uri, "/api/auth", 9);
}

// Jede Anfrage merkt sich die Zeit (fuer das Abschalten bei Bedarf), dann der eigentliche Handler
static esp_err_t tramp(httpd_req_t *req) {
  s_last_req = millis();
  if (!web_open(req->uri) && !web_authed(req)) return web_deny(req);
  // Waehrend der Anfrage auch kleine Speicherstuecke (Texte, Kopien der Geraeteliste) ins PSRAM legen
  heap_caps_malloc_extmem_enable(16);
  esp_err_t r = ((WebHandler)req->user_ctx)(req);
  heap_caps_malloc_extmem_enable(APP_EXTMEM_MIN);
  return r;
}

static void reg(const char *uri, httpd_method_t m, WebHandler fn) {
  httpd_uri_t u;
  memset(&u, 0, sizeof(u));
  u.uri = uri;
  u.method = m;
  u.handler = tramp;
  u.user_ctx = (void *)fn;
  httpd_register_uri_handler(s_srv, &u);
}

void web_begin() {
  if (net_mode() == NET_OFF) return;   // ohne WLAN erreicht ihn niemand
  if (g_settings.web_mode == 0) web_start();
  else log_i("Webinterface: nur bei Bedarf (Einstellungen > Netzwerk)");
}

bool web_running() { return s_srv != nullptr; }
bool web_busy() { return s_srv && millis() - s_last_req < 10000; }

void web_stop() {
  if (!s_srv) return;
  httpd_stop(s_srv);
  s_srv = nullptr;
  log_i("Webinterface beendet");
}

void web_loop() {
  if (!s_srv || g_settings.web_mode == 0) return;
  if (millis() - s_last_req > WEB_IDLE_MS) web_stop();
}

uint32_t web_idle_left_s() {
  if (!s_srv || g_settings.web_mode == 0) return 0;
  uint32_t idle = millis() - s_last_req;
  return idle >= WEB_IDLE_MS ? 0 : (WEB_IDLE_MS - idle) / 1000;
}

void web_start() {
  s_last_req = millis();
  if (s_srv) return;
  httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
  cfg.stack_size = 10240;
  cfg.max_uri_handlers = 86;
  // Hoechstens 3 Besucher gleichzeitig (Editor/Live-Ansicht, HA-Integration, App); eine vierte Verbindung schliesst die
  // aelteste. So kann der Webserver den kleinen Socket-Vorrat (P4: 16 fuer alles) nicht mehr leeren.
  cfg.max_open_sockets = 3;
  cfg.lru_purge_enable = true;
  cfg.recv_wait_timeout = 20;
  cfg.send_wait_timeout = 20;
  // Verschwundene Gegenstellen (Handy ueber Tailscale weg, WLAN-Abbruch) belegen sonst ihre Verbindung, bis der
  // ganze Socket-Vorrat (lwIP, 16 fuer alles) leer ist – dann wird jede neue Verbindung abgewiesen. TCP-Keepalive
  // gibt sie nach ~45 s frei.
  cfg.keep_alive_enable = true;
  cfg.keep_alive_idle = 30;
  cfg.keep_alive_interval = 5;
  cfg.keep_alive_count = 3;
  cfg.core_id = 0;
  if (httpd_start(&s_srv, &cfg) != ESP_OK) {
    log_e("HTTP-Server konnte nicht starten");
    s_srv = nullptr;
    return;
  }
  log_i("Webinterface gestartet");
  reg("/", HTTP_GET, h_index);
  reg("/index.html", HTTP_GET, h_index);
  reg("/live", HTTP_GET, h_index);   // Live-Ansicht: derselbe Editor im Bedien-Modus
  reg("/api/info", HTTP_GET, h_info);
  reg("/api/hass", HTTP_GET, h_hass_get);
  reg("/api/hass", HTTP_POST, h_hass_post);
  reg("/api/hass/states", HTTP_GET, h_hass_states);
  reg("/api/voice", HTTP_GET, h_voice_get);
  reg("/api/voice", HTTP_POST, h_voice_post);
  reg("/api/esph", HTTP_GET, h_esph_get);
  reg("/api/esph", HTTP_POST, h_esph_post);
  reg("/api/auth", HTTP_GET, h_auth_get);
  reg("/api/auth", HTTP_POST, h_auth_post);
  reg("/api/devices", HTTP_GET, h_devices);
  reg("/api/layout", HTTP_GET, h_layout_get);
  reg("/api/layout", HTTP_POST, h_layout_post);
  reg("/api/bg", HTTP_GET, h_bg_get);
  reg("/api/bg", HTTP_POST, h_bg_post);
#if WITH_USER_ICONS
  reg("/api/icons", HTTP_GET, h_icons_get);
  reg("/api/icons", HTTP_POST, h_icons_post);
  reg("/api/icon", HTTP_GET, h_icon_file);
#endif
  reg("/api/settings", HTTP_GET, h_settings_get);
  reg("/api/settings", HTTP_POST, h_settings_post);
  reg("/api/wifi", HTTP_POST, h_wifi_post);
  reg("/api/wifi", HTTP_GET, h_wifi_get);
  reg("/api/refresh", HTTP_POST, h_refresh);
  reg("/api/reboot", HTTP_POST, h_reboot);
  reg("/api/ota", HTTP_POST, h_ota);
  reg("/api/time", HTTP_POST, h_time_post);
  reg("/api/saver", HTTP_POST, h_saver_preview);
  reg("/api/live", HTTP_POST, h_live_post);
  reg("/api/live", HTTP_GET, h_live_get);
  reg("/api/dbglog", HTTP_GET, h_dbglog_get);
  reg("/api/dbglog", HTTP_POST, h_dbglog_post);
#if WITH_TAILSCALE
  reg("/api/ts", HTTP_GET, h_ts_get);
  reg("/api/ts", HTTP_POST, h_ts_post);
#endif
#if WITH_AUDIO
  reg("/api/audio", HTTP_GET, h_audio_get);
  reg("/api/audio", HTTP_POST, h_audio_post);
#endif
#if WITH_ZB_DIRECT
  reg("/api/zbd", HTTP_GET, h_zbd_get);
  reg("/api/zbd", HTTP_POST, h_zbd_post);
#endif
  reg("/api/saver_logo", HTTP_GET, h_logo_get);
  reg("/api/saver_logo", HTTP_POST, h_logo_post);
#if WITH_C6_UPDATE
  reg("/api/c6", HTTP_POST, h_c6_post);
#endif
#if WITH_RULES
  reg("/api/rules", HTTP_GET, h_rules_get);
  reg("/api/rules", HTTP_POST, h_rules_post);
  reg("/blockly.js", HTTP_GET, h_blockly);
  reg("/blockly_msg.js", HTTP_GET, h_blockly_msg);
#endif
  reg("/api/backup", HTTP_GET, h_backup_get);
  reg("/api/backup", HTTP_POST, h_backup_post);
  httpd_register_err_handler(s_srv, HTTPD_404_NOT_FOUND, h_not_found);
}
