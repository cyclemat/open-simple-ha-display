// Einstellungen am Panel: WLAN, MQTT, Anzeige, Geraete (Umbenennen), Info
#include "ui_internal.h"
#include "../c6_update.h"
#include "../i18n/i18n.h"
#include "theme.h"
#include "../app_config.h"
#include "../board.h"
#include "../layout.h"
#include "../net.h"
#include "../settings.h"
#include "../z2m.h"

#include "../web_server.h"
#include "../power.h"
#include "../backup.h"
#include "../sdcard.h"
#include "../zb_direct.h"
#include "../app.h"
#include <Arduino.h>
#include <functional>
#include <vector>
#include "esp_heap_caps.h"
#include "../dbglog.h"
#include "../tailscale.h"
#include "../ha.h"
#include "../voice.h"
#include "../rules.h"
#include "../esph.h"
#include "../audio.h"
#include "ui.h"
#include "../sdcard.h"

static lv_obj_t *s_scr = nullptr, *s_content = nullptr;
static lv_obj_t *s_nav_items[SEC_COUNT];
static int s_sec = SEC_WIFI;
static Settings s_draft;

// dynamische Elemente der aktuellen Seite
static lv_obj_t *s_wifi_status = nullptr, *s_wifi_ip = nullptr, *s_scan_box = nullptr;
static std::vector<WifiNet> s_scan;
static lv_obj_t *s_mqtt_vals[5];
static lv_obj_t *s_mqtt_status = nullptr;
static lv_obj_t *s_bl_val = nullptr, *s_dim_val = nullptr;
static lv_obj_t *s_info[10];
#if WITH_C6_UPDATE
static lv_obj_t *s_c6_val = nullptr;   // Info: Zeile "Firmware im Funkchip" (ESP32-C6)
#endif
static lv_obj_t *s_info_url = nullptr, *s_info_url2 = nullptr;
static lv_obj_t *s_dbg_state = nullptr;   // Info: Stand des Debug-Logs
static lv_obj_t *s_ts_val = nullptr;      // Info: Tailscale
static lv_obj_t *s_clock_val = nullptr;
static lv_obj_t *s_web_val = nullptr;   // Netzwerk-Seite: Zustand des Webinterface
// Seiten Home Assistant und Ton
static lv_obj_t *s_ha_status = nullptr, *s_vc_status = nullptr, *s_es_status = nullptr;
static lv_obj_t *s_vc_gain_val = nullptr, *s_vc_strict_val = nullptr, *s_aud_vol_val = nullptr, *s_aud_alert_val = nullptr;

bool ui_settings_is_open() { return s_scr != nullptr; }
static void show_section(int sec);
static void info_fill();

static void reset_dynamic() {
  s_wifi_status = s_wifi_ip = s_scan_box = nullptr;
  s_mqtt_status = nullptr;
  s_bl_val = s_dim_val = nullptr;
  s_clock_val = nullptr;
  s_web_val = nullptr;
  s_ha_status = s_vc_status = s_es_status = nullptr;
  s_vc_gain_val = s_vc_strict_val = s_aud_vol_val = s_aud_alert_val = nullptr;
  s_info_url = s_info_url2 = nullptr;
  s_dbg_state = nullptr;
  s_ts_val = nullptr;
  for (auto &p : s_mqtt_vals) p = nullptr;
  for (auto &p : s_info) p = nullptr;
}

static lv_obj_t *heading(const char *title, const char *hint) {
  lv_obj_t *t = ui_label(s_content, title, F_TITLE, C_TEXT);
  (void)t;
  if (hint) {
    lv_obj_t *h = ui_label(s_content, hint, F_SMALL, C_TEXT2);
    lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(h, lv_pct(100));
  }
  return t;
}

static lv_obj_t *button_row() {
  lv_obj_t *row = lv_obj_create(s_content);
  ui_plain(row);
  lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_style_pad_ver(row, 6, 0);
  lv_obj_set_style_pad_column(row, 12, 0);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW_WRAP);
  return row;
}

static lv_obj_t *group() {
  lv_obj_t *g = lv_obj_create(s_content);
  ui_plain(g);
  lv_obj_set_size(g, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(g, LV_FLEX_FLOW_COLUMN);
  return g;
}

// ---------------------------------------------------------------- WLAN
static void wifi_connect(const std::string &ssid, const std::string &pass) {
  Settings st = settings_copy();
  st.wifi_ssid = ssid.c_str();
  st.wifi_pass = pass.c_str();
  settings_apply(st);
  net_reconnect();
  ui_toast((tr("Verbinde mit ") + ssid + " …").c_str());
}

static void ask_password(const std::string &ssid) {
  InputOptions o;
  o.title = tr("Passwort für ") + ssid;
  o.hint = "WLAN-Passwort eingeben. Mit dem Auge-Symbol wird es sichtbar.";
  o.password = true;
  o.max_len = 64;
  o.on_ok = [ssid](const std::string &pw, bool) { wifi_connect(ssid, pw); };
  ui_input_open(o);
}

static void scan_row_cb(lv_event_t *e) {
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_scan.size()) return;
  WifiNet n = s_scan[i];
  if (n.secure) ask_password(n.ssid.c_str());
  else wifi_connect(n.ssid.c_str(), "");
}

static void fill_scan() {
  if (!s_scan_box) return;
  lv_obj_clean(s_scan_box);
  if (s_scan.empty()) {
    lv_obj_t *l = ui_label(s_scan_box,
                           net_scan_failed() ? "Die Suche hat nicht geklappt. Bitte noch einmal auf „Netzwerke suchen“ tippen."
                                             : "Keine Netze gefunden. Das Panel unterstützt nur 2,4 GHz.",
                           F_BODY, C_TEXT2);
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(l, lv_pct(100));
    return;
  }
  for (size_t i = 0; i < s_scan.size() && i < 20; i++) {
    const WifiNet &n = s_scan[i];
    const char *q = n.rssi > -60 ? "stark" : n.rssi > -72 ? "mittel" : "schwach";
    char v[48];
    snprintf(v, sizeof(v), "%s, %s", q, n.secure ? "gesichert" : "offen");
    ui_row(s_scan_box, n.ssid.c_str(), v, scan_row_cb, (void *)(intptr_t)i);
  }
}

static void scan_cb(lv_event_t *) {
  net_scan_start();
  if (!s_scan_box) return;
  lv_obj_clean(s_scan_box);
  lv_obj_t *row = lv_obj_create(s_scan_box);
  ui_plain(row);
  lv_obj_set_size(row, lv_pct(100), 64);
  lv_obj_t *sp = lv_spinner_create(row, 1000, 60);
  lv_obj_set_size(sp, 36, 36);
  lv_obj_set_style_arc_width(sp, 4, 0);
  lv_obj_set_style_arc_width(sp, 4, LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(sp, C_AMBER, LV_PART_INDICATOR);
  lv_obj_align(sp, LV_ALIGN_LEFT_MID, 4, 0);
  lv_obj_t *l = ui_label(row, "Suche nach Netzen …", F_BODY, C_TEXT2);
  lv_obj_align(l, LV_ALIGN_LEFT_MID, 56, 0);
}

static void hidden_cb(lv_event_t *) {
  InputOptions o;
  o.title = "Netzname (SSID)";
  o.hint = "Name des verborgenen Netzes, genau wie im Router eingetragen.";
  o.max_len = 32;
  o.on_ok = [](const std::string &ssid, bool) {
    if (!ssid.empty()) ask_password(ssid);
  };
  ui_input_open(o);
}

static lv_obj_t *subheading(const char *t) {
  lv_obj_t *l = ui_label(s_content, t, F_BODY, C_TEXT2);
  lv_obj_set_style_pad_top(l, 18, 0);
  return l;
}

static void restart_soon() {
  ui_toast("Panel startet neu …");
  lv_timer_create([](lv_timer_t *) { ESP.restart(); }, 1200, nullptr);
}

static const char *MODE_TITLES[4] = {"Netzwerk", "Router", "Kombi", "WLAN aus"};
static const char *MODE_TEXT[4] = {"Panel und Hub hängen beide im Heimnetz.",
                                   "Panel öffnet ein eigenes WLAN für den Hub. Kein Heimnetz nötig.",
                                   "Eigenes WLAN für den Hub plus Heimnetz mit Internet-Weiterleitung.",
                                   "Kein WLAN: mehr Speicher, Bluetooth läuft ungestört. Kein MQTT, kein Editor."};

static void mode_cb(lv_event_t *e) {
  int m = (int)(intptr_t)lv_event_get_user_data(e);
  if (m == g_settings.net_mode) return;
  static int pending;
  pending = m;
  char t[160];
  snprintf(t, sizeof(t), tr("Das Panel wechselt in den %s-Modus und startet dafür neu."), tr(MODE_TITLES[m]));
  ui_confirm("Betriebsart wechseln?", t, "Wechseln und neu starten", false, [] {
    Settings st = settings_copy();
    st.net_mode = pending;
    settings_apply(st);
    restart_soon();
  });
}

static void ap_edit_cb(lv_event_t *e) {
  int f = (int)(intptr_t)lv_event_get_user_data(e);
  InputOptions o;
  if (f == 0) {
    o.title = "Name des Panel-WLANs";
    o.hint = "Unter diesem Namen findet der Hub das Panel. Änderung gilt nach einem Neustart.";
    o.initial = g_settings.ap_ssid.c_str();
    o.max_len = 32;
  } else if (f == 1) {
    o.title = "Passwort des Panel-WLANs";
    o.hint = "8 bis 63 Zeichen. Änderung gilt nach einem Neustart – der Hub muss dann neu verbunden werden.";
    o.initial = g_settings.ap_pass.c_str();
    o.max_len = 63;
  } else {
    o.title = "Funkkanal (1–13)";
    o.hint = "Möglichst weit weg vom Zigbee-Kanal: bei Zigbee 11 eignet sich WLAN 13, bei Zigbee 25 WLAN 1.";
    o.initial = std::to_string(g_settings.ap_channel);
    o.numeric = true;
    o.max_len = 2;
  }
  o.on_ok = [f](const std::string &t, bool) {
    Settings st = settings_copy();
    String v = t.c_str();
    v.trim();
    if (f == 0) {
      if (v.isEmpty()) return;
      st.ap_ssid = v;
    } else if (f == 1) {
      if (v.length() < 8) {
        ui_toast("Das Passwort braucht mindestens 8 Zeichen.");
        return;
      }
      st.ap_pass = v;
    } else {
      int c = v.toInt();
      if (c < 1 || c > 13) {
        ui_toast("Bitte einen Kanal zwischen 1 und 13 wählen.");
        return;
      }
      st.ap_channel = c;
    }
    settings_apply(st);
    restart_soon();
  };
  ui_input_open(o);
}

// Webinterface: immer an / bei Bedarf
static lv_obj_t *dropdown_row(const char *title, const char *opts, int sel, lv_event_cb_t cb);
static void web_mode_cb(lv_event_t *e) {
  Settings st = settings_copy();
  st.web_mode = lv_dropdown_get_selected(lv_event_get_target(e)) ? 1 : 0;
  settings_apply(st);
  if (st.web_mode == 0) web_start();
  ui_settings_refresh();
}
static void web_pw_reset_cb(lv_event_t *) {
  ui_confirm("Zugangspasswort zurücksetzen?",
             "Das Passwort für Editor und Weboberfläche ist danach wieder „panelsat“. Beim nächsten Öffnen im Browser "
             "muss ein neues festgelegt werden. Angemeldete Browser werden abgemeldet.",
             "Zurücksetzen", true, [] {
               web_password_reset();
               ui_toast("Zurückgesetzt – im Browser ein neues Passwort festlegen.");
               ui_settings_refresh();
             });
}
static void web_now_cb(lv_event_t *) {
  if (web_running()) web_stop();
  else web_start();
  ui_settings_refresh();
}
static std::string web_text() {
  if (net_mode() == NET_OFF) return tr("Aus (WLAN ausgeschaltet)");
  if (!web_running()) return tr("Aus – zum Bearbeiten freigeben");
  uint32_t s = web_idle_left_s();
  if (!s) return tr("Läuft");
  char b[64];
  snprintf(b, sizeof(b), tr("Läuft, aus in %lu min ohne Zugriff"), (unsigned long)((s + 59) / 60));
  return b;
}

static void build_web() {
  s_web_val = nullptr;
  if (net_mode() == NET_OFF) return;
  subheading("Webinterface (Editor)");
  dropdown_row("Webinterface", "Immer an\nNur bei Bedarf", g_settings.web_mode, web_mode_cb);
  lv_obj_t *g = group();
  s_web_val = ui_row(g, "Zustand", web_text().c_str(), nullptr, nullptr);
  bool pw = web_password_set();
  ui_row(g, "Zugangspasswort", pw ? "festgelegt – antippen zum Zurücksetzen" : "noch nicht festgelegt (beim ersten Öffnen im Browser)",
         pw ? web_pw_reset_cb : nullptr, nullptr);
  if (g_settings.web_mode) {
    lv_obj_t *row = button_row();
    ui_button(row, ICON_EYE, web_running() ? "Webinterface beenden" : "Webinterface freigeben", !web_running(), web_now_cb,
              nullptr);
  }
  lv_obj_t *h = ui_label(s_content,
                         "„Nur bei Bedarf“ spart internen Speicher: Der Editor ist erst nach „freigeben“ erreichbar und "
                         "schaltet sich nach 15 Minuten ohne Zugriff wieder ab.",
                         F_SMALL, C_TEXT2);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(h, lv_pct(100));
#if WITH_TAILSCALE
  // Fernzugriff: Adresse im Tailnet (einschalten/anmelden im Browser-Editor unter Netzwerk)
  subheading("Tailscale (Beta)");
  lv_obj_t *tg = group();
  s_ts_val = ui_row(tg, "Adresse im Tailnet", "", nullptr, nullptr, false);
  info_fill();
#endif
}

static void build_wifi() {
  heading("Netzwerk", nullptr);
  // Betriebsart
  lv_obj_t *modes = lv_obj_create(s_content);
  ui_plain(modes);
  lv_obj_set_size(modes, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(modes, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_column(modes, 12, 0);
  for (int m = 0; m < 4; m++) {
    bool act = m == g_settings.net_mode;
    lv_obj_t *c = lv_obj_create(modes);
    ui_plain(c);
    lv_obj_add_flag(c, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_height(c, LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(c, 1);
    lv_obj_set_style_radius(c, 16, 0);
    lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(c, act ? C_FIELD : C_CARD, 0);
    lv_obj_set_style_bg_color(c, C_LINE, LV_STATE_PRESSED);
    lv_obj_set_style_border_width(c, 2, 0);
    lv_obj_set_style_border_color(c, act ? C_AMBER : C_LINE, 0);
    lv_obj_set_style_pad_all(c, 16, 0);
    lv_obj_set_style_pad_row(c, 6, 0);
    lv_obj_set_flex_flow(c, LV_FLEX_FLOW_COLUMN);
    ui_label(c, MODE_TITLES[m], F_BODY, act ? C_AMBER : C_TEXT);
    lv_obj_t *d = ui_label(c, MODE_TEXT[m], F_SMALL, C_TEXT2);
    lv_label_set_long_mode(d, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(d, lv_pct(100));
    lv_obj_add_event_cb(c, mode_cb, LV_EVENT_CLICKED, (void *)(intptr_t)m);
  }
  lv_obj_add_flag(modes, LV_OBJ_FLAG_HIDDEN);   // nur Haus-WLAN; das eigene WLAN gibt es allein zum Einrichten
  if (net_mode() != g_settings.net_mode) {
    ui_label(s_content, "Neue Betriebsart ist gespeichert und gilt nach dem Neustart.", F_SMALL, C_AMBER);
  }

  if (g_settings.net_mode == NET_AP || g_settings.net_mode == NET_APSTA) {
    subheading("Panel-WLAN");
    lv_obj_t *g = group();
    char ch[40];
    snprintf(ch, sizeof(ch), "%u%s", g_settings.ap_channel,
             g_settings.net_mode == NET_APSTA ? tr(" (folgt dem Heimnetz)") : "");
    ui_row(g, "Name", g_settings.ap_ssid.c_str(), ap_edit_cb, (void *)(intptr_t)0);
    ui_row(g, "Passwort", g_settings.ap_pass.c_str(), ap_edit_cb, (void *)(intptr_t)1);
    ui_row(g, "Kanal", ch, ap_edit_cb, (void *)(intptr_t)2);
    lv_obj_t *h = ui_label(s_content,
                           "Am SMHUB Nano unter Einstellungen > WLAN dieses Netz wählen (2,4 GHz). Der Editor ist dann "
                           "unter http://192.168.4.1/ erreichbar, wenn dein Handy ebenfalls verbunden ist.",
                           F_SMALL, C_TEXT2);
    lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(h, lv_pct(100));
  }
  if (g_settings.net_mode == NET_STA || g_settings.net_mode == NET_APSTA) {
    subheading("Heimnetz");
    lv_obj_t *card = group();
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(card, C_CARD, 0);
    lv_obj_set_style_radius(card, 16, 0);
    lv_obj_set_style_pad_all(card, 20, 0);
    lv_obj_set_style_pad_row(card, 6, 0);
    s_wifi_status = ui_label(card, net_status_text(), F_BODY, C_TEXT);
    s_wifi_ip = ui_label(card, "", F_SMALL, C_TEXT2);
    lv_obj_t *row = button_row();
    ui_button(row, ICON_REFRESH, "Netzwerke suchen", true, scan_cb, nullptr);
    ui_button(row, ICON_PLUS, "Verborgenes Netz", false, hidden_cb, nullptr);
    s_scan_box = group();
    if (!s_scan.empty()) fill_scan();
  } else {
    s_wifi_status = ui_label(s_content, net_status_text(), F_BODY, C_TEXT2);
    s_wifi_ip = ui_label(s_content, "", F_SMALL, C_TEXT2);
  }
  build_web();
}

// ---------------------------------------------------------------- MQTT
static const char *MQTT_TITLES[5] = {"Server", "Port", "Benutzer", "Passwort", "Basis-Topic"};

static std::string mqtt_value(int i) {
  switch (i) {
    case 0: return s_draft.mqtt_host.isEmpty() ? "nicht gesetzt" : s_draft.mqtt_host.c_str();
    case 1: return std::to_string(s_draft.mqtt_port);
    case 2: return s_draft.mqtt_user.isEmpty() ? "ohne" : s_draft.mqtt_user.c_str();
    case 3: return s_draft.mqtt_pass.isEmpty() ? "ohne" : "••••••••";
    default: return s_draft.mqtt_base.c_str();
  }
}

static void mqtt_row_cb(lv_event_t *e) {
  int i = (int)(intptr_t)lv_event_get_user_data(e);
  InputOptions o;
  o.title = MQTT_TITLES[i];
  switch (i) {
    case 0:
      o.hint = "IP-Adresse oder Hostname des Brokers, z. B. 192.168.1.10 oder homeassistant.local";
      o.initial = s_draft.mqtt_host.c_str();
      break;
    case 1:
      o.hint = "Standard ist 1883.";
      o.initial = std::to_string(s_draft.mqtt_port);
      o.numeric = true;
      o.max_len = 5;
      break;
    case 2:
      o.hint = "Leer lassen, wenn der Broker ohne Anmeldung arbeitet.";
      o.initial = s_draft.mqtt_user.c_str();
      break;
    case 3:
      o.hint = "Leer lassen, wenn der Broker ohne Anmeldung arbeitet.";
      o.initial = s_draft.mqtt_pass.c_str();
      o.password = true;
      break;
    default:
      o.hint = "Unter diesem Topic meldet das Display seine Geräte an Home Assistant. Vorgabe: open-simple-ha.";
      o.initial = s_draft.mqtt_base.c_str();
      break;
  }
  o.on_ok = [i](const std::string &t, bool) {
    String v = t.c_str();
    v.trim();
    switch (i) {
      case 0: s_draft.mqtt_host = v; break;
      case 1: s_draft.mqtt_port = constrain(v.toInt(), 1, 65535); break;
      case 2: s_draft.mqtt_user = v; break;
      case 3: s_draft.mqtt_pass = t.c_str(); break;
      default: s_draft.mqtt_base = v.isEmpty() ? String(DEFAULT_MQTT_BASE) : v; break;
    }
    if (s_mqtt_vals[i]) lv_label_set_text(s_mqtt_vals[i], mqtt_value(i).c_str());
  };
  ui_input_open(o);
}

static void mqtt_save_cb(lv_event_t *) {
  Settings st = settings_copy();
  st.mqtt_host = s_draft.mqtt_host;
  st.mqtt_port = s_draft.mqtt_port;
  st.mqtt_user = s_draft.mqtt_user;
  st.mqtt_pass = s_draft.mqtt_pass;
  st.mqtt_base = s_draft.mqtt_base;
  st.mqtt_auto = s_draft.mqtt_auto;
  settings_apply(st);
  z2m_restart();
  ui_toast("Gespeichert – verbinde mit dem Broker …");
}

static void mqtt_rebuild(void *) { show_section(s_sec); }
static void mqtt_on_cb(lv_event_t *e) {
  Settings st = settings_copy();
  st.mqtt_on = lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED);
  settings_apply(st);   // startet bzw. beendet den MQTT-Client
  // Seite gleich neu aufbauen (Eingabefelder ein-/ausblenden); asynchron, weil der Schalter selbst auf der Seite liegt
  lv_async_call(mqtt_rebuild, nullptr);
}

static void auto_cb(lv_event_t *e) {
  lv_obj_t *sw = lv_event_get_target(e);
  s_draft.mqtt_auto = lv_obj_has_state(sw, LV_STATE_CHECKED);
  if (s_mqtt_vals[0]) lv_label_set_text(s_mqtt_vals[0], s_draft.mqtt_auto ? "automatisch" : mqtt_value(0).c_str());
}

static void mqd_section() {}

static void build_mqtt() {
  heading("MQTT-Broker", "Der Broker von Home Assistant (Add-on „Mosquitto broker“). Darüber meldet das Display seine "
                         "Zigbee-Geräte, die Display-Helligkeit und den Ton an Home Assistant. Kacheln aus Home Assistant "
                         "brauchen kein MQTT.");
  s_draft = settings_copy();
  {
    lv_obj_t *r = lv_obj_create(s_content);
    ui_plain(r);
    lv_obj_set_size(r, lv_pct(100), 64);
    lv_obj_t *t = ui_label(r, "MQTT verwenden", F_BODY, C_TEXT);
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
    lv_obj_t *sw = lv_switch_create(r);
    lv_obj_set_size(sw, 64, 34);
    lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (s_draft.mqtt_on) lv_obj_add_state(sw, LV_STATE_CHECKED);
    lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
    lv_obj_add_event_cb(sw, mqtt_on_cb, LV_EVENT_VALUE_CHANGED, nullptr);
  }
  if (!s_draft.mqtt_on) {
    lv_obj_t *h = ui_label(s_content,
                           "MQTT ist aus: Home Assistant sieht die Zigbee-Geräte des Displays nicht. Kacheln aus Home "
                           "Assistant laufen weiter.",
                           F_SMALL, C_TEXT2);
    lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(h, lv_pct(100));
    return;
  }
  if (!SOC_VICTRON_EDITION && (s_draft.net_mode == NET_AP || s_draft.net_mode == NET_APSTA)) {
    lv_obj_t *r = lv_obj_create(s_content);
    ui_plain(r);
    lv_obj_set_size(r, lv_pct(100), 64);
    lv_obj_t *t = ui_label(r, "Broker im Panel-WLAN automatisch finden", F_BODY, C_TEXT);
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
    lv_obj_t *sw = lv_switch_create(r);
    lv_obj_set_size(sw, 64, 34);
    lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (s_draft.mqtt_auto) lv_obj_add_state(sw, LV_STATE_CHECKED);
    lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
    lv_obj_add_event_cb(sw, auto_cb, LV_EVENT_VALUE_CHANGED, nullptr);
  }
  lv_obj_t *g = group();
  for (int i = 0; i < (SOC_VICTRON_EDITION ? 4 : 5); i++)   // Edition: kein Basis-Topic (gehoert zu Zigbee2MQTT)
    s_mqtt_vals[i] = ui_row(g, MQTT_TITLES[i], mqtt_value(i).c_str(), mqtt_row_cb, (void *)(intptr_t)i);
  if (!SOC_VICTRON_EDITION && (s_draft.net_mode == NET_AP || s_draft.net_mode == NET_APSTA) && s_draft.mqtt_auto)
    lv_label_set_text(s_mqtt_vals[0], "automatisch");
  s_mqtt_status = ui_label(s_content, z2m_status_text(), F_BODY, C_TEXT2);
  lv_obj_t *row = button_row();
  ui_button(row, ICON_CHECK, "Speichern und verbinden", true, mqtt_save_cb, nullptr);
  mqd_section();
}

// ---------------------------------------------------------------- Anzeige
static const uint16_t DIM_VALUES[] = {0, 30, 60, 120, 300, 600, 1800};

static void bl_cb(lv_event_t *e) {
  lv_obj_t *s = lv_event_get_target(e);
  int v = lv_slider_get_value(s);
  board_set_backlight(v);
  if (s_bl_val) {
    char b[16];
    snprintf(b, sizeof(b), "%d\xE2\x80\xAF%%", v);
    lv_label_set_text(s_bl_val, b);
  }
  if (lv_event_get_code(e) == LV_EVENT_RELEASED) {
    Settings st = settings_copy();
    st.brightness = v;
    settings_apply(st);
  }
}

static void dim_lvl_text(int v) {
  if (!s_dim_val) return;
  char b[16];
  if (v == 0) snprintf(b, sizeof(b), "Display aus");
  else snprintf(b, sizeof(b), "%d\xE2\x80\xAF%%", v);
  lv_label_set_text(s_dim_val, b);
}

static void dim_lvl_cb(lv_event_t *e) {
  int v = lv_slider_get_value(lv_event_get_target(e));
  dim_lvl_text(v);
  if (lv_event_get_code(e) == LV_EVENT_RELEASED) {
    Settings st = settings_copy();
    st.dim_level = v;
    settings_apply(st);
    board_dim(v);  // kurze Vorschau
    lv_timer_t *t = lv_timer_create([](lv_timer_t *tm) { board_wake(); lv_timer_del(tm); }, 1200, nullptr);
    (void)t;
  }
}

static void dim_after_cb(lv_event_t *e) {
  int i = lv_dropdown_get_selected(lv_event_get_target(e));
  Settings st = settings_copy();
  st.dim_after = DIM_VALUES[i];
  settings_apply(st);
}

static void hostname_cb(lv_event_t *) {
  InputOptions o;
  o.title = "Gerätename im Netzwerk";
  o.hint = "Erreichbar als <name>.local. Erlaubt sind a–z, 0–9 und Bindestrich. Gilt nach einem Neustart.";
  o.initial = g_settings.hostname.c_str();
  o.max_len = 32;
  o.on_ok = [](const std::string &t, bool) {
    String h;
    for (char c : t) {
      if (c >= 'A' && c <= 'Z') c += 32;
      if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-') h += c;
    }
    if (h.isEmpty()) return;
    Settings st = settings_copy();
    st.hostname = h;
    settings_apply(st);
    ui_settings_refresh();
    ui_toast("Wird nach dem nächsten Neustart übernommen.");
  };
  ui_input_open(o);
}

static lv_obj_t *slider_block(const char *title, lv_obj_t **val, int min, int max, int cur, lv_event_cb_t cb) {
  lv_obj_t *box = group();
  lv_obj_set_style_pad_ver(box, 12, 0);
  lv_obj_set_style_pad_hor(box, 14, 0);
  lv_obj_set_style_pad_row(box, 16, 0);
  lv_obj_t *row = lv_obj_create(box);
  ui_plain(row);
  lv_obj_set_size(row, lv_pct(100), 30);
  lv_obj_t *t = ui_label(row, title, F_BODY, C_TEXT);
  lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
  *val = ui_label(row, "", F_BODY, C_TEXT2);
  lv_obj_align(*val, LV_ALIGN_RIGHT_MID, -4, 0);
  lv_obj_t *s = lv_slider_create(box);
  lv_obj_set_width(s, lv_pct(100));
  ui_style_slider(s, C_AMBER);
  lv_slider_set_range(s, min, max);
  lv_slider_set_value(s, cur, LV_ANIM_OFF);
  lv_obj_add_event_cb(s, cb, LV_EVENT_VALUE_CHANGED, nullptr);
  lv_obj_add_event_cb(s, cb, LV_EVENT_RELEASED, nullptr);
  return s;
}

// Ein Text je Bildschirmschoner (Reihenfolge wie SAVER_* in settings.h)
static const char *SAVER_HINT[SAVER_DUEL + 1] = {
    "Das Dashboard bleibt gedimmt sichtbar. Ein LCD kann bei dauerhaft gleichem Bild einen Abdruck behalten.",
    "Bild schwarz, Beleuchtung aus. Schont das Display am meisten.",
    "Uhrzeit und Datum, gedimmt. Die Uhr springt jede Minute an eine neue Stelle.",
    "Ein Abzeichen mit Uhrzeit hüpft über den Bildschirm und wechselt an jedem Rand die Farbe. "
    "Ein eigenes Logo lädst du im Browser-Editor hoch.",
    "Zwei Schläger spielen von selbst Ball gegeneinander, oben steht der Punktestand."};

static void saver_mode_cb(lv_event_t *e) {
  Settings st = settings_copy();
  st.saver = lv_dropdown_get_selected(lv_event_get_target(e));
  settings_apply(st);
  ui_settings_refresh();
}

static void saver_rc_cb(lv_event_t *e) {
  Settings st = settings_copy();
  st.saver_recolor = lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED);
  settings_apply(st);
}

static void saver_preview_cb(lv_event_t *) { ui_saver_start(); }

static lv_obj_t *dropdown_row(const char *title, const char *opts, int sel, lv_event_cb_t cb) {
  lv_obj_t *row = lv_obj_create(s_content);
  ui_plain(row);
  lv_obj_set_size(row, lv_pct(100), 72);
  lv_obj_t *t = ui_label(row, title, F_BODY, C_TEXT);
  lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
  lv_obj_t *dd = lv_dropdown_create(row);
  lv_dropdown_set_options(dd, tr_lines(opts).c_str());
  lv_dropdown_set_selected(dd, sel);
  lv_obj_set_width(dd, 280);
  lv_obj_set_style_text_font(dd, F_BODY, 0);
  lv_obj_set_style_bg_color(dd, C_FIELD, 0);
  lv_obj_set_style_border_width(dd, 0, 0);
  lv_obj_set_style_radius(dd, 12, 0);
  lv_obj_set_style_pad_ver(dd, 14, 0);
  lv_obj_set_style_text_font(lv_dropdown_get_list(dd), F_BODY, 0);
  lv_obj_set_style_bg_color(lv_dropdown_get_list(dd), C_CARD, 0);
  lv_obj_align(dd, LV_ALIGN_RIGHT_MID, -4, 0);
  lv_obj_add_event_cb(dd, cb, LV_EVENT_VALUE_CHANGED, nullptr);
  return dd;
}

// ---- Uhrzeit von Hand (ohne Internet)
static std::string clock_text() {
  if (!net_time_valid()) return "nicht gestellt";
  time_t now = time(nullptr);
  struct tm tm;
  localtime_r(&now, &tm);
  char b[48];
  strftime(b, sizeof(b), "%d.%m.%Y, %H:%M", &tm);
  std::string s = b;
  const char *src = net_time_source();
  if (*src) s += std::string(" (") + src + ")";
  return s;
}

static lv_obj_t *s_cd_ov = nullptr;
static lv_obj_t *s_cd_r[5];
static const int CLOCK_YEAR0 = 2024;

static lv_obj_t *clock_roller(lv_obj_t *parent, const std::string &opts, int sel, int w) {
  lv_obj_t *r = lv_roller_create(parent);
  lv_roller_set_options(r, tr_lines(opts.c_str()).c_str(), LV_ROLLER_MODE_NORMAL);
  lv_roller_set_visible_row_count(r, 3);
  lv_roller_set_selected(r, sel, LV_ANIM_OFF);
  lv_obj_set_width(r, w);
  lv_obj_set_style_text_font(r, F_TITLE, 0);
  lv_obj_set_style_bg_color(r, C_FIELD, 0);
  lv_obj_set_style_text_color(r, C_TEXT2, 0);
  lv_obj_set_style_border_width(r, 0, 0);
  lv_obj_set_style_bg_color(r, C_AMBER, LV_PART_SELECTED);
  lv_obj_set_style_text_color(r, C_INK, LV_PART_SELECTED);
  return r;
}

static void clock_close() {
  if (s_cd_ov) lv_obj_del_async(s_cd_ov);   // wird aus einem Knopf darin aufgerufen
  s_cd_ov = nullptr;
}
static void clock_cancel_cb(lv_event_t *) { clock_close(); }
static void clock_ok_cb(lv_event_t *) {
  struct tm tm = {};
  tm.tm_mday = lv_roller_get_selected(s_cd_r[0]) + 1;
  tm.tm_mon = lv_roller_get_selected(s_cd_r[1]);
  tm.tm_year = CLOCK_YEAR0 + lv_roller_get_selected(s_cd_r[2]) - 1900;
  tm.tm_hour = lv_roller_get_selected(s_cd_r[3]);
  tm.tm_min = lv_roller_get_selected(s_cd_r[4]);
  tm.tm_isdst = -1;   // Sommerzeit ergibt sich aus der Zeitzone
  int day = tm.tm_mday;
  time_t t = mktime(&tm);   // Ortszeit -> UTC
  if (tm.tm_mday != day) {
    ui_toast("Diesen Tag gibt es in dem Monat nicht.");
    return;
  }
  net_set_time_manual(t);
  clock_close();
  ui_toast("Uhrzeit gestellt.");
  if (s_clock_val) lv_label_set_text(s_clock_val, clock_text().c_str());
}

static void clock_open_cb(lv_event_t *) {
  clock_close();
  time_t now = net_time_valid() ? time(nullptr) : 0;
  struct tm tm;
  localtime_r(&now, &tm);
  if (!now) { tm.tm_mday = 1; tm.tm_mon = 0; tm.tm_year = 126; tm.tm_hour = 12; tm.tm_min = 0; }
  s_cd_ov = lv_obj_create(lv_layer_top());
  ui_plain(s_cd_ov);
  lv_obj_set_size(s_cd_ov, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(s_cd_ov, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(s_cd_ov, LV_OPA_60, 0);
  lv_obj_add_flag(s_cd_ov, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t *card = lv_obj_create(s_cd_ov);
  ui_plain(card);
  lv_obj_set_size(card, 820, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(card, C_CARD, 0);
  lv_obj_set_style_radius(card, 26, 0);
  lv_obj_set_style_border_width(card, 1, 0);
  lv_obj_set_style_border_color(card, C_LINE, 0);
  lv_obj_set_style_pad_all(card, 28, 0);
  lv_obj_set_style_pad_row(card, 18, 0);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_center(card);
  ui_label(card, "Datum und Uhrzeit", F_TITLE, C_TEXT);
  lv_obj_t *row = lv_obj_create(card);
  ui_plain(row);
  lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(row, 12, 0);
  auto range = [](int from, int to) {
    std::string s;
    char b[8];
    for (int i = from; i <= to; i++) {
      snprintf(b, sizeof(b), "%02d", i);
      s += b;
      if (i < to) s += "\n";
    }
    return s;
  };
  s_cd_r[0] = clock_roller(row, range(1, 31), tm.tm_mday - 1, 90);
  s_cd_r[1] = clock_roller(row, "Jan.\nFeb.\nMärz\nApril\nMai\nJuni\nJuli\nAug.\nSep.\nOkt.\nNov.\nDez.", tm.tm_mon, 130);
  int ysel = tm.tm_year + 1900 - CLOCK_YEAR0;
  s_cd_r[2] = clock_roller(row, range(CLOCK_YEAR0, CLOCK_YEAR0 + 25), ysel < 0 ? 0 : ysel > 25 ? 25 : ysel, 120);
  lv_obj_t *gap = ui_label(row, "", F_TITLE, C_TEXT);
  lv_obj_set_width(gap, 30);
  s_cd_r[3] = clock_roller(row, range(0, 23), tm.tm_hour, 90);
  ui_label(row, ":", F_TITLE, C_TEXT);
  s_cd_r[4] = clock_roller(row, range(0, 59), tm.tm_min, 90);
  lv_obj_t *br = lv_obj_create(card);
  ui_plain(br);
  lv_obj_set_size(br, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(br, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(br, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(br, 12, 0);
  ui_button(br, nullptr, "Abbrechen", false, clock_cancel_cb, nullptr);
  ui_button(br, ICON_CHECK, "Übernehmen", true, clock_ok_cb, nullptr);
}

static lv_obj_t *switch_row(const char *title, bool on, lv_event_cb_t cb);
static lv_obj_t *hint_text(const char *text);
static void bar_min_cb(lv_event_t *e) {
  Settings st = settings_copy();
  st.bar_min = lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED);
  settings_apply(st);
  ui_settings_changed();   // Kopfleiste und Kachelbereich neu aufbauen
}

static void build_display() {
  heading("Anzeige", nullptr);
  slider_block("Helligkeit", &s_bl_val, 5, 100, g_settings.brightness, bl_cb);
  char b[16];
  snprintf(b, sizeof(b), "%d\xE2\x80\xAF%%", g_settings.brightness);
  lv_label_set_text(s_bl_val, b);

  subheading("Ruhezustand");
  int sel = 0;
  for (int i = 0; i < 7; i++)
    if (DIM_VALUES[i] == g_settings.dim_after) sel = i;
  dropdown_row("Starten nach", "Nie\n30 Sekunden\n1 Minute\n2 Minuten\n5 Minuten\n10 Minuten\n30 Minuten", sel,
               dim_after_cb);
  int mode = g_settings.saver;
  if (mode < 0 || mode > SAVER_DUEL) mode = SAVER_DIM;
  dropdown_row("Anzeige", "Abdunkeln\nSchwarz\nDunkle Uhr\nHüpfendes Logo\nBall-Duell", mode, saver_mode_cb);
  lv_obj_t *h = ui_label(s_content, SAVER_HINT[mode], F_SMALL, C_TEXT2);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(h, lv_pct(100));

  if (mode != SAVER_BLACK) {
    slider_block(mode == SAVER_DIM ? "Helligkeit im Ruhezustand" : "Helligkeit von Uhr und Logo", &s_dim_val,
                 mode == SAVER_DIM ? 0 : 6, 50, LV_MAX(g_settings.dim_level, mode == SAVER_DIM ? 0 : 6), dim_lvl_cb);
    dim_lvl_text(LV_MAX(g_settings.dim_level, mode == SAVER_DIM ? 0 : 6));
  }
  if (mode == SAVER_BOUNCE) {
    lv_obj_t *r = lv_obj_create(s_content);
    ui_plain(r);
    lv_obj_set_size(r, lv_pct(100), 64);
    lv_obj_t *t = ui_label(r, "Eigenes Logo beim Abprallen umfärben", F_BODY, C_TEXT);
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
    lv_obj_t *sw = lv_switch_create(r);
    lv_obj_set_size(sw, 64, 34);
    lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (g_settings.saver_recolor) lv_obj_add_state(sw, LV_STATE_CHECKED);
    lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
    lv_obj_add_event_cb(sw, saver_rc_cb, LV_EVENT_VALUE_CHANGED, nullptr);
  }
  lv_obj_t *row = button_row();
  ui_button(row, ICON_EYE, "Vorschau", false, saver_preview_cb, nullptr);

  subheading("Uhrzeit");
  lv_obj_t *cg = group();
  s_clock_val = ui_row(cg, "Datum und Uhrzeit", clock_text().c_str(), clock_open_cb, nullptr);
  lv_obj_t *ch = ui_label(s_content,
                          board_rtc_present()
                              ? "Mit Internet stellt sich die Uhr selbst. Ohne Internet hier von Hand stellen – der Uhrenchip "
                                "der Platine behält die Zeit auch ohne Strom."
                              : "Mit Internet stellt sich die Uhr selbst, ebenso beim Öffnen des Editors im Browser. Ohne beides "
                                "hier von Hand stellen. Ohne Uhrenchip geht die Zeit nach einem Stromausfall verloren.",
                          F_SMALL, C_TEXT2);
  lv_label_set_long_mode(ch, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(ch, lv_pct(100));

  subheading("Kopfleiste");
  switch_row("Nur das Einstellungs-Symbol zeigen", g_settings.bar_min, bar_min_cb);
  hint_text("Ohne Seitenreiter, Uhr und Statussymbole – Kacheln und Hintergrundbild reichen dann bis ganz nach oben. "
            "Zwischen den Seiten wechselst du durch Wischen; unten zeigen Punkte, auf welcher Seite du bist.");

  subheading("Netzwerkname");
  lv_obj_t *g = group();
  ui_row(g, "Gerätename im Netzwerk", g_settings.hostname.c_str(), hostname_cb, nullptr);
}

// ---------------------------------------------------------------- Geraete
void ui_rename_device(const std::string &key) {
  ControlView v;
  if (!z2m_get(key, v)) return;
  Layout lay = layout_get();
  InputOptions o;
  o.title = "Gerät umbenennen";
  o.hint = tr("Name in Home Assistant: ") + v.name + tr(". Der Name gilt nur für dieses Panel.");
  o.initial = layout_label(lay, v);
  o.max_len = 48;
#if WITH_ZB_DIRECT
  if (zbd_is_key(key)) {   // Zigbee direkt (H2-Modul): Name nur auf dem Panel
    o.hint = tr("Zigbee-Gerät ") + v.vendor + " " + v.model + tr(". Der Name gilt nur für dieses Panel.");
    o.check_label.clear();
  }
#endif
  // Umbenennen gilt immer nur fuer dieses Panel – Zigbee2MQTT/Home Assistant bleiben unberuehrt (Wunsch 2026-11-24)
  std::string ep = v.ep, z2m_name = v.name;
  o.on_ok = [key, ep, z2m_name](const std::string &txt, bool) {
    std::string t = txt;
    while (!t.empty() && t.back() == ' ') t.pop_back();
    while (!t.empty() && t.front() == ' ') t.erase(0, 1);
    std::string def = z2m_name + (ep.empty() ? "" : " " + ep);
    layout_set_name(key, (t.empty() || t == def) ? "" : t);
    ui_toast("Name gespeichert.");
    ui_settings_refresh();
  };
  ui_input_open(o);
}

// ---------------------------------------------------------------- Zigbee-Modul (ESP32-H2 im Steckplatz)
#if WITH_ZB_DIRECT
static uint32_t s_zb_sig = 0;
static lv_obj_t *s_zb_status = nullptr, *s_zb_net = nullptr, *s_zb_open = nullptr, *s_zb_log = nullptr;
static std::vector<std::pair<std::string, lv_obj_t *>> s_zb_rows;   // IEEE-Adresse -> Wert-Label
static std::vector<std::string> s_zb_ieee;                          // Index = user_data der Zeile

static std::string zb_status_text(const ZbdInfo &i) {
  if (!i.started) return tr("nicht gestartet");
  if (!i.present) return tr("nicht gefunden – Modul gesteckt und aufgespielt?");
  return std::string(tr("verbunden")) + (i.fw.empty() ? "" : " · Firmware " + i.fw);
}
static std::string zb_net_text(const ZbdInfo &i) {
  if (!i.present) return "–";
  if (!i.ready) return tr("wird gebildet …");
  char b[48];
  snprintf(b, sizeof(b), "PAN 0x%04X · %s %d", i.pan, tr("Kanal"), i.ch);
  return b;
}
static std::string zb_open_text(const ZbdInfo &i) {
  if (!i.open) return tr("geschlossen");
  char b[48];
  snprintf(b, sizeof(b), tr("offen, noch %d s"), i.open);
  return b;
}
static std::string zb_log_text() {
  auto l = zbd_log();
  std::string s;
  size_t from = l.size() > 6 ? l.size() - 6 : 0;
  for (size_t i = from; i < l.size(); i++) s += (s.empty() ? "" : "\n") + l[i];
  return s.empty() ? std::string(tr("Noch keine Meldungen.")) : s;
}
static std::string zb_dev_value(const ZbdDevice &d) {
  if (!d.done) return tr("wird abgefragt …");
  return d.summary.empty() ? std::string(tr("noch keine Werte")) : d.summary;
}

static void zb_rebuild(void *) {
  if (s_scr && s_sec == SEC_ZIGBEE) show_section(SEC_ZIGBEE);
}
static void zb_switch_cb(lv_event_t *e) {
  bool on = lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED);
  zbd_set_enabled(on);
  if (!on) ui_toast("Ausgeschaltet – wirkt nach dem nächsten Neustart des Panels.");
  lv_async_call(zb_rebuild, nullptr);
}
static void zb_permit_cb(lv_event_t *) {
  if (zbd_info().open) {
    zbd_permit(0);
    ui_toast("Anlernen beendet.");
  } else {
    zbd_permit(180);
    ui_toast("Anlernen 3 Minuten offen – jetzt das Gerät in den Kopplungsmodus bringen.");
  }
}
// ---- Geraeteseite: Werte und Einstellungen eines Geraets. Die Einstellungen holt das Panel erst beim Oeffnen vom
// Funkmodul und haelt sie nur, solange die Seite offen ist (spart RAM). Speichern schickt nur Geaendertes.
static std::string s_zb_dev;                                        // offene Geraeteseite ("" = Liste)
static std::vector<ZbdCfgItem> s_zb_cfg;                            // Einstellungen (nur solange offen)
static bool s_zb_cfg_done = false;
static std::vector<std::pair<std::string, std::string>> s_zb_pending;   // geaenderte Werte (Name -> JSON)
static std::vector<std::pair<std::string, lv_obj_t *>> s_zb_valrows;    // aktuelle Werte (Name -> Label)

static void zb_leave_device() {
  if (s_zb_dev.empty()) return;
  zbd_config_close();
  s_zb_dev.clear();
  s_zb_cfg.clear();
  s_zb_cfg.shrink_to_fit();
  s_zb_pending.clear();
  s_zb_valrows.clear();
  s_zb_cfg_done = false;
}
static std::string zb_plain(const std::string &json) {   // "\"ON\"" -> ON
  if (json.size() >= 2 && json.front() == '"' && json.back() == '"') return json.substr(1, json.size() - 2);
  return json;
}
static std::string zb_json_str(const std::string &t) {
  std::string o = "\"";
  for (char c : t) {
    if (c == '"' || c == '\\') o += '\\';
    o += c;
  }
  return o + "\"";
}
static void zb_set_pending(const std::string &name, const std::string &json) {
  for (auto &x : s_zb_pending)
    if (x.first == name) {
      x.second = json;
      return;
    }
  s_zb_pending.push_back({name, json});
}
static void zb_dev_cb(lv_event_t *e) {
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_zb_ieee.size()) return;
  s_zb_dev = s_zb_ieee[i];
  s_zb_cfg.clear();
  s_zb_pending.clear();
  s_zb_cfg_done = false;
  zbd_config_open(s_zb_dev);
  lv_async_call(zb_rebuild, nullptr);
}
static void zb_back_cb(lv_event_t *) {
  if (!s_zb_pending.empty()) {
    ui_confirm("Änderungen verwerfen?", "Die geänderten Einstellungen wurden noch nicht gespeichert.", "Verwerfen", true,
               [] {
                 zb_leave_device();
                 lv_async_call(zb_rebuild, nullptr);
               });
    return;
  }
  zb_leave_device();
  lv_async_call(zb_rebuild, nullptr);
}
static void zb_save_cb(lv_event_t *) {
  if (s_zb_pending.empty()) return;
  std::string j = "{";
  for (auto &x : s_zb_pending) j += (j.size() > 1 ? "," : "") + zb_json_str(x.first) + ":" + x.second;
  j += "}";
  if (!zbd_set(s_zb_dev, j)) {
    ui_toast("Zigbee-Modul nicht verbunden.");
    return;
  }
  s_zb_pending.clear();
  ui_toast("Gesendet – das Gerät übernimmt die Einstellungen.");
  s_zb_cfg_done = false;
  zbd_config_open(s_zb_dev);   // neuen Stand holen
  lv_async_call(zb_rebuild, nullptr);
}
static void zb_discard_cb(lv_event_t *) {
  s_zb_pending.clear();
  lv_async_call(zb_rebuild, nullptr);
}
static void zb_rename_cb(lv_event_t *) {
  std::string ieee = s_zb_dev, cur;
  for (auto &d : zbd_devices())
    if (d.ieee == ieee) cur = d.name;
  InputOptions o;
  o.title = tr("Name des Geräts");
  o.hint = tr("z. B. „Bewegung Flur“ oder „Taster Bett“. Leer lassen = Modellname.");
  o.initial = cur;
  o.max_len = 32;
  o.on_ok = [ieee](const std::string &t, bool) {
    zbd_rename(ieee, t);
    lv_async_call(zb_rebuild, nullptr);
  };
  ui_input_open(o);
}
static void zb_remove_cb(lv_event_t *) {
  std::string ieee = s_zb_dev;
  std::string txt = tr("Das Gerät ") + ieee + tr(" wird abgemeldet und vergessen. Zum erneuten Verwenden neu anlernen.");
  ui_confirm("Gerät entfernen?", txt.c_str(), "Entfernen", true, [ieee] {
    zbd_remove(ieee);
    zb_leave_device();
    ui_toast("Gerät entfernt.");
    lv_async_call(zb_rebuild, nullptr);
  });
}
// angezeigter Wert einer Einstellung: geaendert (noch nicht gespeichert) oder aktueller Stand
static std::string zb_cfg_value(const ZbdCfgItem &it) {
  for (auto &x : s_zb_pending)
    if (x.first == it.name) return zb_plain(x.second) + (it.unit.empty() ? "" : " " + it.unit) + " *";
  if (it.cur.empty()) return "–";
  return zb_plain(it.cur) + (it.unit.empty() ? "" : " " + it.unit);
}
static void zb_cfg_num_cb(lv_event_t *e) {
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_zb_cfg.size()) return;
  ZbdCfgItem it = s_zb_cfg[i];
  InputOptions o;
  o.title = it.name;
  char h[96];
  snprintf(h, sizeof(h), tr("Wert von %g bis %g%s%s"), it.min, it.max, it.unit.empty() ? "" : " ", it.unit.c_str());
  o.hint = h;
  o.numeric = it.type == 2;
  o.initial = zb_plain(it.cur);
  o.max_len = 32;
  o.on_ok = [it](const std::string &t, bool) {
    if (it.type != 2) {
      zb_set_pending(it.name, zb_json_str(t));
    } else {
      double v = atof(t.c_str());
      if (it.max > it.min && (v < it.min || v > it.max)) {
        ui_toast("Wert außerhalb des erlaubten Bereichs.");
        return;
      }
      char b[32];
      snprintf(b, sizeof(b), "%g", v);
      zb_set_pending(it.name, b);
    }
    lv_async_call(zb_rebuild, nullptr);
  };
  ui_input_open(o);
}
static void zb_cfg_bin_cb(lv_event_t *e) {
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_zb_cfg.size() || s_zb_cfg[i].values.size() < 2) return;
  const ZbdCfgItem &it = s_zb_cfg[i];
  std::string now = zb_plain(it.cur);
  for (auto &x : s_zb_pending)
    if (x.first == it.name) now = zb_plain(x.second);
  std::string next = now == it.values[0] ? it.values[1] : it.values[0];   // umschalten Ein <-> Aus
  zb_set_pending(it.name, (next == "true" || next == "false") ? next : zb_json_str(next));
  lv_async_call(zb_rebuild, nullptr);
}
static void zb_cfg_enum_cb(lv_event_t *e) {
  lv_obj_t *dd = lv_event_get_target(e);
  size_t i = (size_t)(intptr_t)lv_obj_get_user_data(dd);
  if (i >= s_zb_cfg.size()) return;
  uint16_t sel = lv_dropdown_get_selected(dd);
  if (sel >= s_zb_cfg[i].values.size()) return;
  zb_set_pending(s_zb_cfg[i].name, zb_json_str(s_zb_cfg[i].values[sel]));
  lv_async_call(zb_rebuild, nullptr);
}

static void build_zigbee_device() {
  s_zb_valrows.clear();
  ZbdDevice dev;
  for (auto &d : zbd_devices())
    if (d.ieee == s_zb_dev) dev = d;
  lv_obj_t *top = button_row();
  ui_button(top, ICON_LEFT, "Zurück zur Liste", false, zb_back_cb, nullptr);
  std::string model = dev.model.empty() ? s_zb_dev : (dev.mf.empty() ? dev.model : dev.mf + " " + dev.model);
  if (!dev.desc.empty()) model += " – " + dev.desc;
  heading(dev.name.empty() ? model.c_str() : dev.name.c_str(), dev.name.empty() ? (dev.desc.empty() ? nullptr : dev.desc.c_str()) : model.c_str());
  lv_obj_t *nr = button_row();
  ui_button(nr, ICON_PENCIL, "Umbenennen", false, zb_rename_cb, nullptr);

  subheading("Aktuelle Werte");
  auto vals = zbd_values(s_zb_dev);
  if (vals.empty()) {
    ui_label(s_content, "Noch keine Werte – das Gerät meldet sich bei der nächsten Änderung.", F_SMALL, C_TEXT2);
  } else {
    lv_obj_t *g = group();
    for (auto &v : vals) s_zb_valrows.push_back({v.first, ui_row(g, v.first.c_str(), zb_plain(v.second).c_str(), nullptr, nullptr, false)});
  }

  subheading("Einstellungen");
  s_zb_cfg_done = zbd_config_get(s_zb_cfg);
  if (!s_zb_cfg_done) {
    ui_label(s_content, "Werden vom Funkmodul geladen …", F_SMALL, C_TEXT2);
  } else if (s_zb_cfg.empty()) {
    ui_label(s_content, "Dieses Gerät hat keine Einstellungen.", F_SMALL, C_TEXT2);
  } else {
    lv_obj_t *g = group();
    for (size_t i = 0; i < s_zb_cfg.size(); i++) {
      const ZbdCfgItem &it = s_zb_cfg[i];
      if (it.type == 3 && !it.values.empty()) {   // Auswahl
        std::string opts, cur = zb_plain(it.cur);
        int sel = 0;
        for (auto &x : s_zb_pending)
          if (x.first == it.name) cur = zb_plain(x.second);
        for (size_t k = 0; k < it.values.size(); k++) {
          opts += (k ? "\n" : "") + it.values[k];
          if (it.values[k] == cur) sel = (int)k;
        }
        lv_obj_t *dd = dropdown_row(it.name.c_str(), opts.c_str(), sel, zb_cfg_enum_cb);
        lv_obj_set_user_data(dd, (void *)(intptr_t)i);
      } else if (it.type == 1) {   // Ein/Aus: antippen schaltet um
        ui_row(g, it.name.c_str(), zb_cfg_value(it).c_str(), zb_cfg_bin_cb, (void *)(intptr_t)i);
      } else {   // Zahl oder Text: antippen = eingeben
        ui_row(g, it.name.c_str(), zb_cfg_value(it).c_str(), zb_cfg_num_cb, (void *)(intptr_t)i);
      }
    }
    lv_obj_t *h = ui_label(s_content, "Mit * markiert: geändert, noch nicht gespeichert.", F_SMALL, C_TEXT2);
    lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(h, lv_pct(100));
  }
  lv_obj_t *row = button_row();
  ui_button(row, ICON_CHECK, "Speichern", !s_zb_pending.empty(), s_zb_pending.empty() ? nullptr : zb_save_cb, nullptr);
  if (!s_zb_pending.empty()) ui_button(row, ICON_CLOSE, "Verwerfen", false, zb_discard_cb, nullptr);
  ui_button(row, ICON_CLOSE, "Gerät entfernen", false, zb_remove_cb, nullptr);
}
static void zb_reset_cb(lv_event_t *) {
  ui_confirm("Zigbee-Netz neu bilden?",
             "Alle Geräte verlieren die Verbindung und müssen neu angelernt werden. Nur bei Störungen nötig.", "Neu bilden",
             true, [] {
               zbd_reset_network();
               ui_toast("Netz wird neu gebildet …");
             });
}

// ---- Funk: Kanal, Sendeleistung, Abfragen, Diagnose (Befehle ans Modul; der Stand kommt mit der naechsten Meldung)
static const int ZB_TXP[] = {20, 15, 10, 5, 0, -10, -24};
static const int ZB_POLL[] = {0, 30, 60, 120, 300, 600};
static lv_obj_t *s_zb_radio = nullptr;
static std::string zb_radio_text(const ZbdInfo &i) {
  if (!i.radio) return "–";
  char b[96];
  snprintf(b, sizeof(b), "%u / %u / %u", (unsigned)i.tx_fail, (unsigned)i.nwk_err, (unsigned)i.unav);
  return b;
}
static void zb_channel_cb(lv_event_t *e) {
  static int want;
  want = 11 + (int)lv_dropdown_get_selected(lv_event_get_target(e));
  if (want == zbd_info().ch) return;
  ui_confirm("Zigbee-Kanal wechseln?",
             "Das Modul fordert alle Geräte auf, mit umzuziehen. Geräte am Netz folgen meist sofort, Batteriegeräte erst "
             "beim nächsten Aufwachen – manche müssen neu angelernt werden.",
             "Wechseln", true, [] {
               zbd_radio_set("channel", want);
               ui_toast("Kanalwechsel angefordert – dauert etwa 15 Sekunden.");
             });
  lv_async_call(zb_rebuild, nullptr);   // Auswahl zeigt wieder den echten Kanal, bis das Modul den neuen meldet
}
static void zb_txp_cb(lv_event_t *e) {
  uint16_t s = lv_dropdown_get_selected(lv_event_get_target(e));
  if (s < sizeof(ZB_TXP) / sizeof(ZB_TXP[0])) zbd_radio_set("txpower", ZB_TXP[s]);
}
static void zb_poll_cb(lv_event_t *e) {
  uint16_t s = lv_dropdown_get_selected(lv_event_get_target(e));
  if (s < sizeof(ZB_POLL) / sizeof(ZB_POLL[0])) zbd_radio_set("poll", ZB_POLL[s]);
}
static void zb_scan_cb(lv_event_t *) {
  zbd_radio_do("scan");
  ui_toast("Kanalmessung läuft – Ergebnis gleich unter „Meldungen des Moduls“.");
}
static void zb_nb_cb(lv_event_t *) {
  zbd_radio_do("nb");
  ui_toast("Empfang wird abgefragt – Ergebnis unter „Meldungen des Moduls“.");
}
static void zb_setup_cb(lv_event_t *) {
  zbd_radio_do("setup");
  ui_toast("Geräte werden neu eingerichtet.");
}
static void zb_reboot_cb(lv_event_t *) {
  ui_confirm("Zigbee-Modul neu starten?", "Netz und Geräte bleiben erhalten. Das Modul ist nach etwa 10 Sekunden wieder da.",
             "Neu starten", false, [] {
               zbd_radio_do("reboot");
               ui_toast("Modul startet neu …");
             });
}
static void zb_radio_section(const ZbdInfo &in) {
  s_zb_radio = nullptr;
  if (!in.present || !in.ready) return;
  subheading("Funk");
  if (!in.radio) {
    hint_text("Die Firmware des Zigbee-Moduls ist zu alt für diese Einstellungen – bitte das Modul aktualisieren.");
    return;
  }
  int chs = in.ch >= 11 && in.ch <= 26 ? in.ch - 11 : 0;
  dropdown_row("Kanal", "11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26", chs, zb_channel_cb);
  hint_text("Zigbee und WLAN teilen sich das 2,4-GHz-Band. Neben WLAN-Kanal 1, 6 und 11 sind die Zigbee-Kanäle 15, 20 und "
            "25 am ruhigsten. „Kanäle messen“ zeigt, wo es still ist.");
  int ts = 0;
  for (size_t k = 0; k < sizeof(ZB_TXP) / sizeof(ZB_TXP[0]); k++)
    if (abs(ZB_TXP[k] - in.txp) < abs(ZB_TXP[ts] - in.txp)) ts = (int)k;
  dropdown_row("Sendeleistung", "20 dBm (voll)\n15 dBm\n10 dBm\n5 dBm\n0 dBm\n-10 dBm\n-24 dBm (kleinste)", ts, zb_txp_cb);
  int ps = 0;
  for (size_t k = 0; k < sizeof(ZB_POLL) / sizeof(ZB_POLL[0]); k++)
    if (abs(ZB_POLL[k] - in.poll) < abs(ZB_POLL[ps] - in.poll)) ps = (int)k;
  dropdown_row("Messwerte abfragen", "Aus\nalle 30 s\njede Minute\nalle 2 min\nalle 5 min\nalle 10 min", ps, zb_poll_cb);
  hint_text("Fragt Leistung, Spannung und Zähler ab, wenn ein Gerät sie nicht von selbst meldet. Bei schwachem Empfang "
            "seltener oder aus – jede Abfrage belegt den Funk.");
  lv_obj_t *g = group();
  s_zb_radio = ui_row(g, "Sendefehler / Netzfehler / nicht erreichbar", zb_radio_text(in).c_str(), nullptr, nullptr, false);
  lv_obj_t *row = button_row();
  ui_button(row, ICON_REFRESH, "Kanäle messen", false, zb_scan_cb, nullptr);
  ui_button(row, ICON_REFRESH, "Empfang prüfen", false, zb_nb_cb, nullptr);
  lv_obj_t *row2 = button_row();
  ui_button(row2, ICON_REFRESH, "Geräte neu einrichten", false, zb_setup_cb, nullptr);
  ui_button(row2, ICON_REFRESH, "Modul neu starten", false, zb_reboot_cb, nullptr);
}

static void build_zigbee() {
  s_zb_sig = zbd_structure_sig();
  if (!s_zb_dev.empty()) {
    s_zb_status = s_zb_net = s_zb_open = s_zb_log = s_zb_radio = nullptr;
    s_zb_rows.clear();
    build_zigbee_device();
    return;
  }
  s_zb_status = s_zb_net = s_zb_open = s_zb_log = nullptr;
  s_zb_rows.clear();
  s_zb_ieee.clear();
  heading("Zigbee", "Zigbee-Geräte (Lampen, Steckdosen, Sensoren) direkt am Display – über das Funkmodul ESP32-H2 im "
                    "Steckplatz auf der Rückseite. Home Assistant sieht sie über MQTT.");
  // Schalter wie bei den Bluetooth-Geraeten
  lv_obj_t *r = lv_obj_create(s_content);
  ui_plain(r);
  lv_obj_set_size(r, lv_pct(100), 64);
  lv_obj_set_style_border_side(r, LV_BORDER_SIDE_BOTTOM, 0);
  lv_obj_set_style_border_width(r, 1, 0);
  lv_obj_set_style_border_color(r, C_LINE, 0);
  lv_obj_align(ui_label(r, "Zigbee-Modul", F_BODY, C_TEXT), LV_ALIGN_TOP_LEFT, 8, 8);
  lv_obj_align(ui_label(r, "Funkmodul im Steckplatz verwenden", F_SMALL, C_TEXT2), LV_ALIGN_TOP_LEFT, 8, 36);
  lv_obj_t *sw = lv_switch_create(r);
  lv_obj_set_size(sw, 64, 34);
  lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
  if (zbd_enabled()) lv_obj_add_state(sw, LV_STATE_CHECKED);
  lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
  lv_obj_add_event_cb(sw, zb_switch_cb, LV_EVENT_VALUE_CHANGED, nullptr);
  if (!zbd_enabled()) return;

  ZbdInfo in = zbd_info();
  subheading("Funkmodul");
  lv_obj_t *g = group();
  s_zb_status = ui_row(g, "Modul", zb_status_text(in).c_str(), nullptr, nullptr, false);
  s_zb_net = ui_row(g, "Zigbee-Netz", zb_net_text(in).c_str(), nullptr, nullptr, false);
  s_zb_open = ui_row(g, "Anlernen", zb_open_text(in).c_str(), nullptr, nullptr, false);
  lv_obj_t *row = button_row();
  bool can = in.present && in.ready;
  ui_button(row, in.open ? ICON_CLOSE : ICON_PLUS, in.open ? "Anlernen beenden" : "Gerät anlernen", !in.open,
            can ? zb_permit_cb : nullptr, nullptr);
  lv_obj_t *h = ui_label(s_content,
                         "„Gerät anlernen“ öffnet das Netz für 3 Minuten. Dann das Gerät in den Kopplungsmodus bringen "
                         "(meist Taste lange drücken oder Lampe mehrmals aus- und einschalten). Das Modul fragt neue Geräte "
                         "selbst ab und richtet die Meldungen ein.",
                         F_SMALL, C_TEXT2);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(h, lv_pct(100));

  zb_radio_section(in);

  auto devs = zbd_devices();
  subheading((std::string(tr("Geräte")) + " (" + std::to_string(devs.size()) + ")").c_str());
  if (devs.empty()) {
    ui_label(s_content, in.present ? "Noch keine Geräte angelernt." : "Ohne Funkmodul keine Geräte.", F_SMALL, C_TEXT2);
  } else {
    lv_obj_t *dg = group();
    for (auto &d : devs) {
      std::string title = d.model.empty() ? d.ieee : (d.mf.empty() ? d.model : d.mf + " " + d.model);
      if (!d.desc.empty()) title += " – " + d.desc;   // Beschreibung aus der Treiberliste
      if (!d.name.empty()) title = d.name + "  (" + (d.model.empty() ? d.ieee : d.model) + ")";   // eigener Name zuerst
      lv_obj_t *v = ui_row(dg, title.c_str(), zb_dev_value(d).c_str(), zb_dev_cb, (void *)(intptr_t)s_zb_ieee.size());
      s_zb_ieee.push_back(d.ieee);
      s_zb_rows.push_back({d.ieee, v});
    }
    lv_obj_t *h2 = ui_label(s_content, "Gerät antippen: Werte, Einstellungen, Name, Entfernen.", F_SMALL, C_TEXT2);
    lv_label_set_long_mode(h2, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(h2, lv_pct(100));
  }

  subheading("Meldungen des Moduls");
  s_zb_log = ui_label(s_content, zb_log_text().c_str(), F_SMALL, C_TEXT2);
  lv_label_set_long_mode(s_zb_log, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(s_zb_log, lv_pct(100));
  if (in.present) {
    lv_obj_t *row2 = button_row();
    ui_button(row2, ICON_REFRESH, "Netz neu bilden", false, zb_reset_cb, nullptr);
  }
}

void ui_settings_tick_zigbee() {
  if (!s_scr || s_sec != SEC_ZIGBEE || ui_input_is_open() || !zbd_enabled()) return;
  if (!s_zb_dev.empty()) {   // Geraeteseite: Einstellungen fertig geladen -> neu aufbauen, sonst Werte nachfuehren
    std::vector<ZbdCfgItem> tmp;
    bool done = zbd_config_get(tmp);
    if (done != s_zb_cfg_done) {
      show_section(SEC_ZIGBEE);
      return;
    }
    auto vals = zbd_values(s_zb_dev);
    if (vals.size() != s_zb_valrows.size()) {
      show_section(SEC_ZIGBEE);
      return;
    }
    for (auto &r : s_zb_valrows)
      for (auto &v : vals)
        if (v.first == r.first) lv_label_set_text(r.second, zb_plain(v.second).c_str());
    return;
  }
  if (zbd_structure_sig() != s_zb_sig) {
    show_section(SEC_ZIGBEE);
    return;
  }
  ZbdInfo in = zbd_info();
  if (s_zb_status) lv_label_set_text(s_zb_status, zb_status_text(in).c_str());
  if (s_zb_net) lv_label_set_text(s_zb_net, zb_net_text(in).c_str());
  if (s_zb_open) lv_label_set_text(s_zb_open, zb_open_text(in).c_str());
  if (s_zb_radio) lv_label_set_text(s_zb_radio, zb_radio_text(in).c_str());
  if (s_zb_log) lv_label_set_text(s_zb_log, zb_log_text().c_str());
  auto devs = zbd_devices();
  for (auto &r : s_zb_rows)
    for (auto &d : devs)
      if (d.ieee == r.first) lv_label_set_text(r.second, zb_dev_value(d).c_str());
}
#endif

// ---------------------------------------------------------------- Info
static const char *INFO_TITLES[] = {"Firmware", "IP-Adresse", "WLAN-Signal", "MQTT", "Geräteliste",
                                    "Touch", "Akku", "Freier Speicher", "Laufzeit", "Panel-WLAN"};
static const int INFO_N = 10;

// Debug-Log am Bildschirm ein/aus (dasselbe wie im Editor unter Info); Stand: SD-Datei bzw. nur Arbeitsspeicher
static void dbg_state_fill() {
  if (!s_dbg_state) return;
  std::string t;
  if (!dbglog_on()) t = tr("Aus – zum Einschalten antippen. Ab Werk aus.");
  else if (!dbglog_current().empty()) t = std::string(tr("Schreibt auf die SD-Karte: ")) + "panel/logs/" + dbglog_current();
  else if (sd_ok()) t = tr("An – SD-Karte wird eingebunden …");
  else t = tr("An – keine SD-Karte, nur die letzten 64 KB im Arbeitsspeicher (im Editor unter Info ansehen).");
  (lv_label_set_text)(s_dbg_state, t.c_str());
}
static void dbg_sw_cb(lv_event_t *e) {
  bool on = lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED);
  dbglog_set(on);
  ui_toast(on ? "Debug-Log läuft – alle Meldungen werden mitgeschrieben." : "Debug-Log ist aus.");
  dbg_state_fill();
}

static void info_fill() {
  dbg_state_fill();
#if WITH_TAILSCALE
  if (s_ts_val) {
    TsStatus t = ts_status();
    std::string v = !t.on ? std::string(tr("aus (einschalten im Editor unter Netzwerk)"))
                    : t.ip.empty() ? std::string(tr(t.state.c_str())) : t.ip + "  ·  " + t.name;
    (lv_label_set_text)(s_ts_val, v.c_str());
  }
#endif
  if (!s_info[0]) return;
#if WITH_C6_UPDATE
  if (s_c6_val) {
    C6Info ci = c6_info();
    std::string v = !ci.ready ? std::string(tr("nicht bereit"))
                    : ci.fw + (ci.update ? std::string(tr(" – passend wäre ")) + ci.host : std::string(tr(" (passend)")));
    if (ci.state == 1) v += tr(" – Update läuft …");
    else if (ci.state == 3) v += " – " + ci.msg;
    (lv_label_set_text)(s_c6_val, v.c_str());
  }
#endif
  char b[96];
  String ip = net_editor_ip();
  if (s_info_url) {
    snprintf(b, sizeof(b), "http://%s/", ip.length() ? ip.c_str() : "…");
    lv_label_set_text(s_info_url, b);
    snprintf(b, sizeof(b), tr("oder http://%s.local/"), g_settings.hostname.c_str());
    lv_label_set_text(s_info_url2, b);
  }
  lv_label_set_text(s_info[0], FW_VERSION);
  lv_label_set_text(s_info[1], ip.length() ? ip.c_str() : "nicht verbunden");
  if (net_connected()) snprintf(b, sizeof(b), "%d dBm", net_rssi());
  else snprintf(b, sizeof(b), "–");
  lv_label_set_text(s_info[2], b);
  snprintf(b, sizeof(b), "%s%s", z2m_status_text(), z2m_connected() && !z2m_bridge_online() ? tr(" (Bridge offline)") : "");
  lv_label_set_text(s_info[3], b);
  lv_label_set_text(s_info[4], z2m_diag_text());
  lv_label_set_text(s_info[5], board_touch_info());
  PowerInfo pw = power_get();
  if (pw.has_battery) snprintf(b, sizeof(b), "%d %%, %.2f V, %s", pw.percent, pw.volt, tr(power_src_text(pw.src)));
  else snprintf(b, sizeof(b), "%s", power_src_text(pw.src));
  lv_label_set_text(s_info[6], b);
  snprintf(b, sizeof(b), "%u KB intern, %u KB PSRAM", (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024),
           (unsigned)(heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024));
  lv_label_set_text(s_info[7], b);
  uint32_t s = millis() / 1000;
  snprintf(b, sizeof(b), "%u d %02u:%02u", (unsigned)(s / 86400), (unsigned)(s / 3600 % 24), (unsigned)(s / 60 % 60));
  lv_label_set_text(s_info[8], b);
  if (net_ap_active()) snprintf(b, sizeof(b), "%s, %d verbunden", g_settings.ap_ssid.c_str(), net_ap_clients());
  else snprintf(b, sizeof(b), "aus");
  lv_label_set_text(s_info[9], b);
}

static void refresh_cb(lv_event_t *) {
  z2m_refresh_states();
  ui_toast("Zustände werden neu abgefragt.");
}

static void reboot_cb(lv_event_t *) {
  ui_confirm("Panel neu starten?", "Das dauert etwa zehn Sekunden.", "Neu starten", false, [] {
    delay(200);
    ESP.restart();
  });
}

#if WITH_C6_UPDATE
// Funkchip (ESP32-C6): Stand anzeigen, Update nur auf Knopfdruck (keine Automatik – Wunsch des Nutzers)
static void c6_start(bool file) {
  std::string err;
  if (!c6_update_start(file, err)) ui_toast(err.c_str());
  else ui_toast("Funkmodul-Update läuft – bitte warten, das Panel startet danach neu.");
}
static void c6_update_cb(lv_event_t *) {
  ui_confirm("Funkmodul aktualisieren?",
             "Lädt die passende Firmware aus dem Internet und schreibt sie in den Funkchip (etwa eine Minute). Danach startet das Panel neu.",
             "Aktualisieren", false, [] { c6_start(false); });
}
static void c6_file_cb(lv_event_t *) {
  ui_confirm("Funkmodul aus SD-Datei aktualisieren?", "Schreibt die Datei c6.bin von der SD-Karte in den Funkchip. Danach startet das Panel neu.",
             "Aktualisieren", false, [] { c6_start(true); });
}
#endif

static void build_info() {
  heading("Info", nullptr);
  lv_obj_t *card = group();
  lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(card, C_CARD, 0);
  lv_obj_set_style_radius(card, 16, 0);
  lv_obj_set_style_pad_all(card, 20, 0);
  lv_obj_set_style_pad_row(card, 6, 0);
  ui_label(card, "Layout-Editor im Browser", F_SMALL, C_TEXT2);
  s_info_url = ui_label(card, "", F_TITLE, C_AMBER);
  s_info_url2 = ui_label(card, "", F_SMALL, C_TEXT2);
  lv_obj_t *g = group();
  for (int i = 0; i < INFO_N; i++) {
    s_info[i] = ui_row(g, INFO_TITLES[i], "", nullptr, nullptr, false);
    if (SOC_VICTRON_EDITION && (i == 3 || i == 4)) lv_obj_add_flag(lv_obj_get_parent(s_info[i]), LV_OBJ_FLAG_HIDDEN);
  }
  lv_obj_t *row = button_row();
  if (!SOC_VICTRON_EDITION) ui_button(row, ICON_REFRESH, "Zustände neu abfragen", false, refresh_cb, nullptr);
  ui_button(row, ICON_POWER, "Neu starten", false, reboot_cb, nullptr);
#if WITH_C6_UPDATE
  subheading("Funkmodul (ESP32-C6)");
  {
    lv_obj_t *cg = group();
    s_c6_val = ui_row(cg, "Firmware im Funkchip", "", nullptr, nullptr, false);
    C6Info ci = c6_info();
    if (ci.update || ci.file) {
      lv_obj_t *cr = button_row();
      if (ci.update) ui_button(cr, ICON_REFRESH, "Funkmodul aktualisieren", true, c6_update_cb, nullptr);
      if (ci.file) ui_button(cr, ICON_REFRESH, "Aus SD-Datei c6.bin", false, c6_file_cb, nullptr);
    }
    lv_obj_t *ch = ui_label(s_content, "Der Funkchip für WLAN und Bluetooth hat eine eigene Firmware. Passt sie nicht zur Panel-Firmware, "
                                       "lädt das Panel die richtige aus dem Internet und schreibt sie selbst – nur auf Knopfdruck, danach Neustart.",
                            F_SMALL, C_TEXT3);
    lv_label_set_long_mode(ch, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(ch, lv_pct(100));
  }
#endif
  // Debug-Log (Fehlersuche): auch am Bildschirm schaltbar, Dateien auf der SD-Karte
  subheading("Fehlersuche (Debug-Log)");
  {
    lv_obj_t *r = lv_obj_create(s_content);
    ui_plain(r);
    lv_obj_set_size(r, lv_pct(100), 64);
    lv_obj_t *t = ui_label(r, "Debug-Log auf die SD-Karte schreiben", F_BODY, C_TEXT);
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
    lv_obj_t *sw = lv_switch_create(r);
    lv_obj_set_size(sw, 64, 34);
    lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (dbglog_on()) lv_obj_add_state(sw, LV_STATE_CHECKED);
    lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
    lv_obj_add_event_cb(sw, dbg_sw_cb, LV_EVENT_VALUE_CHANGED, nullptr);
    s_dbg_state = ui_label(s_content, "", F_SMALL, C_TEXT2);
    lv_label_set_long_mode(s_dbg_state, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_dbg_state, lv_pct(100));
    lv_obj_t *h = ui_label(s_content, "Alle Meldungen mit Uhrzeit, alle 60 s Speicher, WLAN und Verbindungen. Dateien je bis 1 MB, "
                                      "die letzten 10. Ansehen und herunterladen im Editor unter Einstellungen → Info.", F_SMALL, C_TEXT3);
    lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(h, lv_pct(100));
  }
  info_fill();
  // Projekt und Unterstuetzung (Edition: nur das oeffentliche Beta-Repo)
  const char *git = "github.com/cyclemat/open-simple-ha-display";
  lv_obj_t *pg = group();
  ui_row(pg, "Projekt auf GitHub", git, nullptr, nullptr, false);
  subheading("Unterstütze das Projekt");
  lv_obj_t *sup = group();
  lv_obj_set_style_bg_opa(sup, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(sup, C_CARD, 0);
  lv_obj_set_style_radius(sup, 16, 0);
  lv_obj_set_style_pad_all(sup, 20, 0);
  lv_obj_set_style_pad_row(sup, 6, 0);
  lv_obj_t *h = ui_label(sup, "Gefällt dir das Panel? Über eine kleine Spende freue ich mich:", F_SMALL, C_TEXT2);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(h, lv_pct(100));
  lv_obj_t *pp = ui_label(sup, "", F_TITLE, C_AMBER);
  (lv_label_set_text)(pp, "paypal.me/cyclemat");
}


// ---------------------------------------------------------------- Sicherung (SD-Karte)
static std::vector<BackupInfo> s_bk;

static std::string size_text(uint64_t b) {
  char t[32];
  if (b >= 1000000000ull) snprintf(t, sizeof(t), "%.1f GB", b / 1e9);
  else snprintf(t, sizeof(t), "%u MB", (unsigned)(b / 1000000ull));
  for (char *p = t; *p; p++)
    if (*p == '.') *p = ',';
  return t;
}

// Kurz warten, damit Hinweis/Dialog-Schliessen gezeichnet wird, dann die (blockierende) Arbeit erledigen
static void later(std::function<void()> fn) {
  auto *f = new std::function<void()>(fn);
  lv_timer_t *t = lv_timer_create(
      [](lv_timer_t *t) {
        auto *f = (std::function<void()> *)t->user_data;
        (*f)();
        delete f;
        lv_timer_del(t);
      },
      120, f);
  (void)t;   // loescht sich im Callback selbst
}

static void bk_create_cb(lv_event_t *) {
  ui_toast("Sicherung läuft …");
  later([] {
    std::string name, msg;
    if (backup_create(name, msg)) ui_toast("Sicherung liegt auf der SD-Karte.");
    else ui_toast(msg.c_str());
    if (s_scr && s_sec == SEC_BACKUP) show_section(SEC_BACKUP);
  });
}

static void bk_restore_cb(lv_event_t *e) {
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_bk.size()) return;
  if (!s_bk[i].complete) {
    ui_toast("Diese Sicherung ist unvollständig.");
    return;
  }
  std::string name = s_bk[i].name;
  std::string text = tr("Layout, Einstellungen und Hintergründe werden durch den Stand vom ") + s_bk[i].title +
                     tr(" ersetzt. Danach startet das Panel neu.");
  ui_confirm("Sicherung einspielen?", text.c_str(), "Einspielen", true, [name] {
    ui_toast("Sicherung wird eingespielt …");
    later([name] {
      std::string msg;
      if (!backup_restore(name, msg)) {
        ui_toast(msg.c_str());
        return;
      }
      delay(300);
      ESP.restart();
    });
  });
}

static void bk_delete_cb(lv_event_t *e) {
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_bk.size()) return;
  std::string name = s_bk[i].name;
  std::string text = tr("Die Sicherung vom ") + s_bk[i].title + tr(" wird von der SD-Karte entfernt.");
  ui_confirm("Sicherung löschen?", text.c_str(), "Löschen", true, [name] {
    std::string msg;
    if (!backup_delete(name, msg)) ui_toast(msg.c_str());
    if (s_scr && s_sec == SEC_BACKUP) show_section(SEC_BACKUP);
  });
}

static void build_backup() {
  heading("Sicherung",
          "Sichert Layout, Namen, Einstellungen, Logo und Hintergründe auf die "
          "microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.");
  lv_obj_t *g = group();
  if (!sd_ok()) {
    ui_row(g, "SD-Karte", sd_status(), nullptr, nullptr, false);
    lv_obj_t *l = ui_label(s_content, "Karte (FAT32 oder exFAT) einstecken und das Panel neu starten.", F_SMALL, C_TEXT2);
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(l, lv_pct(100));
    s_bk.clear();
    return;
  }
  std::string cap = size_text(sd_free()) + tr(" frei von ") + size_text(sd_total());
  ui_row(g, "SD-Karte", cap.c_str(), nullptr, nullptr, false);
  lv_obj_t *row = button_row();
  ui_button(row, ICON_CHECK, "Jetzt sichern", true, bk_create_cb, nullptr);

  ui_label(s_content, "Tippen zum Einspielen", F_SMALL, C_TEXT2);
  s_bk = backup_list();
  lv_obj_t *list = group();
  if (s_bk.empty()) {
    ui_label(list, "Noch keine Sicherung auf der Karte.", F_BODY, C_TEXT2);
    return;
  }
  for (size_t i = 0; i < s_bk.size() && i < 30; i++) {
    const BackupInfo &b = s_bk[i];
    char v[64];
    if (b.complete) snprintf(v, sizeof(v), b.bg == 1 ? tr("%d Hintergrund") : tr("%d Hintergründe"), b.bg);
    else snprintf(v, sizeof(v), "unvollständig");
    lv_obj_t *r = nullptr;
    lv_obj_t *val = ui_row(list, b.title.c_str(), v, bk_restore_cb, (void *)(intptr_t)i, false, &r);
    lv_obj_set_width(val, 200);
    lv_obj_align(val, LV_ALIGN_RIGHT_MID, -72, 0);
    lv_obj_t *del = ui_icon_button(r, ICON_CLOSE, bk_delete_cb, (void *)(intptr_t)i, 48);
    lv_obj_align(del, LV_ALIGN_RIGHT_MID, -6, 0);
  }
}

// ---------------------------------------------------------------- Home Assistant, Sprachassistent, ESPHome, Ton
// Dieselben Einstellungen wie im Editor (Reiter "Home Assistant" und "Ton"); gespeichert wird sofort.
static void page_rebuild(void *) {
  if (s_scr) show_section(s_sec);
}

static lv_obj_t *switch_row(const char *title, bool on, lv_event_cb_t cb) {
  lv_obj_t *r = lv_obj_create(s_content);
  ui_plain(r);
  lv_obj_set_size(r, lv_pct(100), 64);
  lv_obj_t *t = ui_label(r, title, F_BODY, C_TEXT);
  lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
  lv_obj_t *sw = lv_switch_create(r);
  lv_obj_set_size(sw, 64, 34);
  lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
  if (on) lv_obj_add_state(sw, LV_STATE_CHECKED);
  lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
  lv_obj_add_event_cb(sw, cb, LV_EVENT_VALUE_CHANGED, nullptr);
  return sw;
}

static lv_obj_t *hint_text(const char *text) {
  lv_obj_t *h = ui_label(s_content, text, F_SMALL, C_TEXT2);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(h, lv_pct(100));
  return h;
}

static bool sw_on(lv_event_t *e) { return lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED); }

static std::string ha_status_text() {
  HaInfo in = ha_info();
  std::string s = in.status.empty() ? "–" : in.status;
  if (in.connected && !in.version.empty()) s += " · Home Assistant " + in.version;
  return s;
}

static void ha_on_cb(lv_event_t *e) {
  HaCfg c = ha_cfg();
  c.on = sw_on(e);
  ha_set_cfg(c);
  lv_async_call(page_rebuild, nullptr);
}

static void ha_url_cb(lv_event_t *) {
  InputOptions o;
  o.title = "Adresse von Home Assistant";
  o.hint = "z. B. http://192.168.1.10:8123 oder homeassistant.local";
  o.initial = ha_cfg().url;
  o.max_len = 200;
  o.on_ok = [](const std::string &t, bool) {
    HaCfg c = ha_cfg();
    String v = t.c_str();
    v.trim();
    c.url = v.c_str();
    ha_set_cfg(c);
    lv_async_call(page_rebuild, nullptr);
  };
  ui_input_open(o);
}

static void ha_token_cb(lv_event_t *) {
  InputOptions o;
  o.title = "Zugangs-Token";
  o.hint = "Langlebiges Zugangs-Token aus Home Assistant (dein Name unten links → Sicherheit). Das Token ist sehr lang – "
           "bequemer fügst du es im Editor im Browser ein. Leer lassen = unverändert.";
  o.password = true;
  o.max_len = 1200;
  o.on_ok = [](const std::string &t, bool) {
    String v = t.c_str();
    v.trim();
    if (v.isEmpty()) return;
    HaCfg c = ha_cfg();
    c.token = v.c_str();
    ha_set_cfg(c);
    lv_async_call(page_rebuild, nullptr);
  };
  ui_input_open(o);
}

static void ha_forget_cb(lv_event_t *) {
  ui_confirm("Token löschen?", "Das Display trennt die Verbindung zu Home Assistant.", "Löschen", true, [] {
    HaCfg c = ha_cfg();
    c.token.clear();
    c.on = false;
    ha_set_cfg(c);
    lv_async_call(page_rebuild, nullptr);
  });
}

#if WITH_VOICE
static const char *VC_STATE_TXT[] = {"aus", "bereit", "hört zu", "denkt nach", "antwortet", "Fehler"};

static std::string vc_status_text() {
  VoiceInfo in = voice_info();
  std::string s = tr(VC_STATE_TXT[in.state <= VOICE_ERROR ? in.state : 0]);
  if (!in.status.empty()) s += " · " + in.status;
  char b[32];
  snprintf(b, sizeof(b), " · %s %d\xE2\x80\xAF%%", tr("Pegel"), in.level);
  return s + b;
}

static void vc_on_cb(lv_event_t *e) {
  VoiceCfg c = voice_cfg();
  c.on = sw_on(e);
  voice_set_cfg(c);
  lv_async_call(page_rebuild, nullptr);
}
static void vc_speak_cb(lv_event_t *e) {
  VoiceCfg c = voice_cfg();
  c.speak = sw_on(e);
  voice_set_cfg(c);
}
static void vc_via_cb(lv_event_t *e) {
  VoiceCfg c = voice_cfg();
  c.via = lv_dropdown_get_selected(lv_event_get_target(e)) ? VOICE_VIA_ESPHOME : VOICE_VIA_TOKEN;
  voice_set_cfg(c);
#if WITH_ESPH
  esph_refresh();
#endif
}
static void vc_wake_cb(lv_event_t *e) {
  VoiceCfg c = voice_cfg();
  c.wake = lv_dropdown_get_selected(lv_event_get_target(e)) ? VOICE_WAKE_HA : VOICE_WAKE_DEVICE;
  voice_set_cfg(c);
  lv_async_call(page_rebuild, nullptr);
}
static void vc_word_cb(lv_event_t *e) {
  VoiceCfg c = voice_cfg();
  c.word = lv_dropdown_get_selected(lv_event_get_target(e));
  voice_set_cfg(c);
}
static void vc_gain_cb(lv_event_t *e) {
  int v = lv_slider_get_value(lv_event_get_target(e));
  if (s_vc_gain_val) lv_label_set_text_fmt(s_vc_gain_val, "%d", v);
  if (lv_event_get_code(e) != LV_EVENT_RELEASED) return;
  VoiceCfg c = voice_cfg();
  c.gain = v;
  voice_set_cfg(c);
}
static void vc_strict_text(int v) {
  if (!s_vc_strict_val) return;
  if (v) lv_label_set_text_fmt(s_vc_strict_val, "%d", v);
  else lv_label_set_text(s_vc_strict_val, tr("Standard"));
}
static void vc_strict_cb(lv_event_t *e) {
  int v = lv_slider_get_value(lv_event_get_target(e));
  vc_strict_text(v);
  if (lv_event_get_code(e) != LV_EVENT_RELEASED) return;
  VoiceCfg c = voice_cfg();
  c.strict = v;
  voice_set_cfg(c);
}
static void vc_go_cb(lv_event_t *) { voice_trigger(); }

static void voice_section() {
  VoiceCfg c = voice_cfg();
  subheading("Sprachassistent (Beta)");
  switch_row("Sprachassistent von Home Assistant verwenden", c.on, vc_on_cb);
  hint_text("Das Display hört über sein Mikrofon zu und schickt deine Frage an den Assistenten von Home Assistant. "
            "Dort müssen Spracherkennung und – für die gesprochene Antwort – Sprachausgabe eingerichtet sein.");
  if (!c.on) return;
  dropdown_row("Weg zu Home Assistant", "Über das Zugangs-Token\nAls ESPHome-Sprach-Satellit", c.via ? 1 : 0, vc_via_cb);
  dropdown_row("Aufweckwort", "Am Display\nAus Home Assistant", c.wake ? 1 : 0, vc_wake_cb);
  if (c.wake == VOICE_WAKE_DEVICE && voice_word_count() > 0) {
    std::string words;
    for (int i = 0; i < voice_word_count(); i++) words += std::string(i ? "\n" : "") + voice_word_name(i);
    dropdown_row("Wort am Display", words.c_str(), c.word < voice_word_count() ? c.word : 0, vc_word_cb);
  } else if (c.wake == VOICE_WAKE_HA) {
    hint_text("Das Display sendet dafür laufend den Mikrofon-Ton an Home Assistant (braucht dort openWakeWord).");
  }
  slider_block("Mikrofon-Verstärkung", &s_vc_gain_val, 1, 30, c.gain, vc_gain_cb);
  lv_label_set_text_fmt(s_vc_gain_val, "%d", c.gain);
  hint_text("Beim normalen Sprechen sollte der Pegel etwa 30–70 % zeigen. Bleibt er bei 100 %, ist die Verstärkung zu hoch.");
  if (c.wake == VOICE_WAKE_DEVICE) {
    slider_block("Aufweckwort – Strenge", &s_vc_strict_val, 0, 5, c.strict, vc_strict_cb);
    vc_strict_text(c.strict);
    hint_text("Springt der Assistent von selbst an (Fernseher, Gespräche), höher stellen. Reagiert er auf das Wort nicht "
              "mehr, niedriger.");
  }
  switch_row("Antwort vorlesen", c.speak, vc_speak_cb);
  lv_obj_t *g = group();
  s_vc_status = ui_row(g, "Stand", vc_status_text().c_str(), nullptr, nullptr, false);
  lv_obj_t *row = button_row();
  ui_button(row, ICON_BROADCAST, "Jetzt zuhören", false, vc_go_cb, nullptr);
}
#endif

#if WITH_ESPH
static std::string es_status_text() {
  EsphInfo in = esph_info();
  std::string s = in.status.empty() ? "–" : in.status;
  if (in.connected && !in.client.empty()) s += " · " + in.client;
  return s;
}
static void es_on_cb(lv_event_t *e) {
  esph_set_enabled(sw_on(e));
  lv_async_call(page_rebuild, nullptr);
}
static void esph_section() {
  subheading("ESPHome-Schnittstelle (Beta)");
  switch_row("Als ESPHome-Gerät in Home Assistant erscheinen", esph_enabled(), es_on_cb);
  hint_text("Das Display taucht dann in Home Assistant unter Geräte & Dienste als ESPHome-Gerät auf (Port 6053, ohne "
            "Schlüssel) und bringt einen Media Player für Musik und Ansagen mit – und den Sprach-Satelliten, wenn der "
            "Sprachassistent oben auf „ESPHome“ steht.");
  if (!esph_enabled()) return;
  lv_obj_t *g = group();
  s_es_status = ui_row(g, "Stand", es_status_text().c_str(), nullptr, nullptr, false);
}
#endif

static void build_ha() {
  heading("Home Assistant", "Das Display holt sich die Geräte direkt aus Home Assistant – ohne Integration. Du brauchst "
                            "die Adresse von Home Assistant und ein langlebiges Zugangs-Token. Die Kacheln legst du im "
                            "Editor im Browser an.");
  HaCfg c = ha_cfg();
  switch_row("Mit Home Assistant verbinden", c.on, ha_on_cb);
  lv_obj_t *g = group();
  ui_row(g, "Adresse von Home Assistant", c.url.empty() ? "nicht gesetzt" : c.url.c_str(), ha_url_cb, nullptr);
  ui_row(g, "Zugangs-Token", c.token.empty() ? "fehlt" : "gespeichert", ha_token_cb, nullptr);
  s_ha_status = ui_row(g, "Stand", ha_status_text().c_str(), nullptr, nullptr, false);
  if (!c.token.empty()) {
    lv_obj_t *row = button_row();
    ui_button(row, ICON_CLOSE, "Token löschen", false, ha_forget_cb, nullptr);
  }
#if WITH_VOICE
  voice_section();
#endif
#if WITH_ESPH
  esph_section();
#endif
}

#if WITH_AUDIO
static void aud_on_cb(lv_event_t *e) {
  AudioCfg c = audio_cfg();
  c.on = sw_on(e);
  audio_set_cfg(c);
  lv_async_call(page_rebuild, nullptr);
}
static void aud_vol_cb(lv_event_t *e) {
  int v = lv_slider_get_value(lv_event_get_target(e)) * 5;
  if (s_aud_vol_val) lv_label_set_text_fmt(s_aud_vol_val, "%d\xE2\x80\xAF%%", v);
  if (lv_event_get_code(e) != LV_EVENT_RELEASED) return;
  AudioCfg c = audio_cfg();
  c.vol = v;
  audio_set_cfg(c);
}
static void aud_alert_cb(lv_event_t *e) {
  int v = lv_slider_get_value(lv_event_get_target(e)) * 5;
  if (s_aud_alert_val) lv_label_set_text_fmt(s_aud_alert_val, "%d\xE2\x80\xAF%%", v);
  if (lv_event_get_code(e) != LV_EVENT_RELEASED) return;
  AudioCfg c = audio_cfg();
  c.alert_vol = v;
  audio_set_cfg(c);
}
static void aud_tone_cb(lv_event_t *e) { audio_tone((AudioTone)(intptr_t)lv_event_get_user_data(e)); }
static void aud_stop_cb(lv_event_t *) { audio_stop(); }

static void build_audio() {
  heading("Ton", "Das Display spielt Töne und Ansagen über den Lautsprecher-Anschluss. Home Assistant spielt sie über die "
                 "Benachrichtigung „Ton“ dieses Displays ab (dafür muss MQTT eingerichtet sein) oder über den Media "
                 "Player der ESPHome-Schnittstelle. Beta – noch nicht mit Lautsprecher getestet.");
  AudioCfg c = audio_cfg();
  switch_row("Ton einschalten", c.on, aud_on_cb);
  if (!c.on) return;
  slider_block("Lautstärke Musik", &s_aud_vol_val, 0, 20, c.vol / 5, aud_vol_cb);
  lv_label_set_text_fmt(s_aud_vol_val, "%d\xE2\x80\xAF%%", c.vol / 5 * 5);
  slider_block("Lautstärke Hinweistöne", &s_aud_alert_val, 0, 20, c.alert_vol / 5, aud_alert_cb);
  lv_label_set_text_fmt(s_aud_alert_val, "%d\xE2\x80\xAF%%", c.alert_vol / 5 * 5);
  subheading("Hinweistöne");
  lv_obj_t *row = button_row();
  ui_button(row, ICON_SPEAKER, "Gong", false, aud_tone_cb, (void *)(intptr_t)AUDIO_TONE_GONG);
  ui_button(row, ICON_SPEAKER, "Piepton", false, aud_tone_cb, (void *)(intptr_t)AUDIO_TONE_BEEP);
  ui_button(row, ICON_SIREN, "Alarm", false, aud_tone_cb, (void *)(intptr_t)AUDIO_TONE_ALARM);
  ui_button(row, ICON_CLOSE, "Stopp", false, aud_stop_cb, nullptr);
}
#endif

// ---------------------------------------------------------------- Rahmen
// ---------------------------------------------------------------- Regeln
#if WITH_RULES
// Nur Liste mit Ein/Aus und "Jetzt ausfuehren" – bearbeitet wird im Web-Editor (Blockly, Knopf "Regeln")
static std::vector<lv_obj_t *> s_rule_st, s_rule_sw;
static int s_rule_n = -1;
static void rule_sw_cb(lv_event_t *e) {
  lv_obj_t *sw = lv_event_get_target(e);
  rules_set_enabled((int)(intptr_t)lv_event_get_user_data(e), lv_obj_has_state(sw, LV_STATE_CHECKED));
}
static void rule_run_cb(lv_event_t *e) {
  int i = (int)(intptr_t)lv_event_get_user_data(e);
  rules_run(i);
  app_toast(tr("Regel „%s“ ausgeführt"), rules_name(i).c_str());
}
static void build_rules() {
  s_rule_st.clear();
  s_rule_sw.clear();
  s_rule_n = rules_count();
  heading("Regeln", "Automatisch schalten, direkt am Display: wenn etwas passiert (Taster, Bewegungsmelder, Kachel, "
                    "Uhrzeit), und falls eine Bedingung stimmt, dann Aktionen ausführen. Läuft auch, wenn Home Assistant "
                    "nicht erreichbar ist. Angelegt und bearbeitet werden Regeln im Editor im Browser (Knopf „Regeln“).");
  if (s_rule_n == 0) {
    ui_label(s_content, "Noch keine Regel angelegt.", F_SMALL, C_TEXT2);
    return;
  }
  for (int i = 0; i < s_rule_n; i++) {
    lv_obj_t *r = lv_obj_create(s_content);
    ui_plain(r);
    lv_obj_set_size(r, lv_pct(100), 64);
    lv_obj_set_style_border_side(r, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(r, 1, 0);
    lv_obj_set_style_border_color(r, C_LINE, 0);
    lv_obj_t *n = ui_label(r, rules_name(i).c_str(), F_BODY, C_TEXT);
    lv_label_set_long_mode(n, LV_LABEL_LONG_DOT);
    lv_obj_set_width(n, LV_HOR_RES - 260 - 64 - 160);
    lv_obj_align(n, LV_ALIGN_TOP_LEFT, 8, 8);
    lv_obj_t *st = ui_label(r, rules_status(i).c_str(), F_SMALL, C_TEXT2);
    lv_obj_align(st, LV_ALIGN_TOP_LEFT, 8, 36);
    s_rule_st.push_back(st);
    lv_obj_t *run = ui_icon_button(r, ICON_RIGHT, rule_run_cb, (void *)(intptr_t)i, 48);
    lv_obj_align(run, LV_ALIGN_RIGHT_MID, -84, 0);
    lv_obj_t *sw = lv_switch_create(r);
    lv_obj_set_size(sw, 64, 34);
    lv_obj_set_style_bg_color(sw, C_AMBER, (lv_style_selector_t)LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (rules_enabled(i)) lv_obj_add_state(sw, LV_STATE_CHECKED);
    lv_obj_align(sw, LV_ALIGN_RIGHT_MID, -4, 0);
    lv_obj_add_event_cb(sw, rule_sw_cb, LV_EVENT_VALUE_CHANGED, (void *)(intptr_t)i);
    s_rule_sw.push_back(sw);
  }
  lv_obj_t *h = ui_label(s_content, "Pfeil: Regel sofort ausführen (ohne Auslöser und Bedingung). Schalter: Regel an/aus.",
                         F_SMALL, C_TEXT2);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(h, lv_pct(100));
}
static void show_section(int sec);
static void ui_settings_tick_rules() {
  if (!s_scr || s_sec != SEC_RULES) return;
  if (rules_count() != s_rule_n) {   // im Web-Editor gespeichert
    show_section(SEC_RULES);
    return;
  }
  for (size_t i = 0; i < s_rule_st.size(); i++) lv_label_set_text(s_rule_st[i], rules_status((int)i).c_str());
  for (size_t i = 0; i < s_rule_sw.size(); i++) {   // eine Regel kann eine andere umschalten
    bool on = rules_enabled((int)i);
    if (on != lv_obj_has_state(s_rule_sw[i], LV_STATE_CHECKED)) {
      if (on) lv_obj_add_state(s_rule_sw[i], LV_STATE_CHECKED);
      else lv_obj_clear_state(s_rule_sw[i], LV_STATE_CHECKED);
    }
  }
}
#endif

static const char *NAV_ICONS[SEC_COUNT] = {ICON_WIFI, ICON_HOUSE, ICON_LINK, ICON_MONITOR, ICON_SPEAKER, ICON_BULB, ICON_LIGHTNING, ICON_LOCK, ICON_INFO};
static const char *NAV_TITLES[SEC_COUNT] = {"Netzwerk", "Home Assistant", "MQTT", "Anzeige", "Ton", "Zigbee", "Regeln", "Sicherung", "Info"};

static void show_section(int sec) {
#if WITH_ZB_DIRECT
  if (sec != SEC_ZIGBEE) zb_leave_device();   // Einstellungen eines Zigbee-Geraets nur solange die Seite offen ist
#endif
  s_sec = sec;
  for (int i = 0; i < SEC_COUNT; i++) {
    bool a = i == sec;
    lv_obj_set_style_bg_opa(s_nav_items[i], a ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(s_nav_items[i], a ? 4 : 0, 0);
    lv_obj_t *ic = lv_obj_get_child(s_nav_items[i], 0);
    lv_obj_t *tx = lv_obj_get_child(s_nav_items[i], 1);
    lv_obj_set_style_text_color(ic, a ? C_AMBER : C_TEXT2, 0);
    lv_obj_set_style_text_color(tx, a ? C_TEXT : C_TEXT2, 0);
  }
  lv_obj_scroll_to_view(s_nav_items[sec], LV_ANIM_OFF);   // Leiste scrollt: gewaehlten Punkt sichtbar machen
  lv_obj_clean(s_content);
  reset_dynamic();
  lv_obj_scroll_to_y(s_content, 0, LV_ANIM_OFF);
  switch (sec) {
    case SEC_WIFI: build_wifi(); break;
    case SEC_HA: build_ha(); break;
    case SEC_MQTT: build_mqtt(); break;
    case SEC_DISPLAY: build_display(); break;
#if WITH_AUDIO
    case SEC_AUDIO: build_audio(); break;
#endif
#if WITH_ZB_DIRECT
    case SEC_ZIGBEE: build_zigbee(); break;
#if WITH_RULES
    case SEC_RULES: build_rules(); break;
#endif
#endif
    case SEC_BACKUP: build_backup(); break;
    default: build_info(); break;
  }
}

static void nav_cb(lv_event_t *e) { show_section((int)(intptr_t)lv_event_get_user_data(e)); }
static void back_cb(lv_event_t *) { ui_settings_close(); }

void ui_settings_open(int section) {
  ui_detail_close();
  if (s_scr) {
    show_section(section);
    return;
  }
  s_scr = lv_obj_create(nullptr);
  ui_plain(s_scr);
  lv_obj_set_style_bg_color(s_scr, C_BG, 0);
  lv_obj_set_style_bg_opa(s_scr, LV_OPA_COVER, 0);

  lv_obj_t *nav = lv_obj_create(s_scr);
  ui_plain(nav);
  lv_obj_set_size(nav, 260, LV_VER_RES);
  lv_obj_set_style_bg_color(nav, C_BAR, 0);
  lv_obj_set_style_bg_opa(nav, LV_OPA_COVER, 0);
  lv_obj_set_style_border_side(nav, LV_BORDER_SIDE_RIGHT, 0);
  lv_obj_set_style_border_width(nav, 1, 0);
  lv_obj_set_style_border_color(nav, C_LINE, 0);
  lv_obj_set_style_pad_all(nav, 12, 0);
  lv_obj_set_style_pad_row(nav, 4, 0);
  lv_obj_set_flex_flow(nav, LV_FLEX_FLOW_COLUMN);
  // Leiste scrollt, wenn mehr Punkte da sind als auf den Bildschirm passen (Zeilen werden nicht mehr kleiner)
  lv_obj_add_flag(nav, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(nav, LV_DIR_VER);
  lv_obj_set_scrollbar_mode(nav, LV_SCROLLBAR_MODE_ACTIVE);

  lv_obj_t *back = lv_obj_create(nav);
  ui_plain(back);
  lv_obj_add_flag(back, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_size(back, lv_pct(100), 52);
  lv_obj_set_style_radius(back, 12, 0);
  lv_obj_set_style_bg_color(back, C_FIELD, LV_STATE_PRESSED);
  lv_obj_set_style_bg_opa(back, LV_OPA_COVER, LV_STATE_PRESSED);
  lv_obj_t *bi = ui_icon(back, ICON_LEFT, F_ICON_S, C_TEXT);
  lv_obj_align(bi, LV_ALIGN_LEFT_MID, 10, 0);
  lv_obj_t *bt = ui_label(back, "Zurück", F_BODY, C_TEXT);
  lv_obj_align(bt, LV_ALIGN_LEFT_MID, 46, 0);
  lv_obj_add_event_cb(back, back_cb, LV_EVENT_CLICKED, nullptr);

  lv_obj_t *sp = lv_obj_create(nav);
  ui_plain(sp);
  lv_obj_set_size(sp, 10, 6);

  // Feste Zeilenhoehe; passen nicht alle auf den Bildschirm, scrollt die Leiste
  auto nav_visible = [](int i) { return (i != SEC_ZIGBEE || WITH_ZB_DIRECT) && (i != SEC_AUDIO || WITH_AUDIO); };
  const int nav_h = 46;
  for (int i = 0; i < SEC_COUNT; i++) {
    lv_obj_t *it = lv_obj_create(nav);
    ui_plain(it);
    lv_obj_add_flag(it, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(it, lv_pct(100), nav_h);
    lv_obj_set_style_radius(it, 12, 0);
    lv_obj_set_style_bg_color(it, C_FIELD, 0);
    lv_obj_set_style_border_side(it, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_color(it, C_AMBER, 0);
    lv_obj_t *ic = ui_icon(it, NAV_ICONS[i], F_ICON_S, C_TEXT2);
    lv_obj_align(ic, LV_ALIGN_LEFT_MID, 14, 0);
    lv_obj_t *tx = ui_label(it, NAV_TITLES[i], F_BODY, C_TEXT2);
    lv_obj_align(tx, LV_ALIGN_LEFT_MID, 52, 0);
    lv_obj_add_event_cb(it, nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    s_nav_items[i] = it;
    if (!nav_visible(i)) lv_obj_add_flag(it, LV_OBJ_FLAG_HIDDEN);   // nicht eingebaut
  }

  s_content = lv_obj_create(s_scr);
  ui_plain(s_content);
  lv_obj_set_pos(s_content, 260, 0);
  lv_obj_set_size(s_content, LV_HOR_RES - 260, LV_VER_RES);
  lv_obj_set_style_pad_all(s_content, 32, 0);
  lv_obj_set_style_pad_row(s_content, 14, 0);
  lv_obj_set_flex_flow(s_content, LV_FLEX_FLOW_COLUMN);
  lv_obj_add_flag(s_content, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(s_content, LV_DIR_VER);
  lv_obj_set_scrollbar_mode(s_content, LV_SCROLLBAR_MODE_ACTIVE);

  lv_scr_load(s_scr);
  show_section(section);
}

void ui_settings_close() {
  if (!s_scr) return;
#if WITH_ZB_DIRECT
  zb_leave_device();
#endif
  lv_obj_t *old = s_scr;
  s_scr = nullptr;
  s_content = nullptr;
  reset_dynamic();
  lv_scr_load(ui_main_screen());
  lv_obj_del_async(old);
}

void ui_settings_refresh() {
  if (!s_scr) return;
  if (s_sec == SEC_DISPLAY || s_sec == SEC_INFO) show_section(s_sec);
}

void ui_settings_tick() {
  if (!s_scr) return;
  if (s_wifi_status) {
    lv_label_set_text(s_wifi_status, net_status_text());
    String ip = net_ip();
    String txt = ip.length() ? String(tr("IP-Adresse ")) + ip : String("");
    if (net_ap_active()) txt += String(txt.length() ? ", " : "") + "Panel-WLAN 192.168.4.1";
    lv_label_set_text(s_wifi_ip, txt.c_str());
  }
  if (s_scan_box && net_scan_take(s_scan)) fill_scan();
  if (s_web_val) lv_label_set_text(s_web_val, web_text().c_str());
  if (s_mqtt_status) lv_label_set_text(s_mqtt_status, z2m_status_text());
  if (s_clock_val) lv_label_set_text(s_clock_val, clock_text().c_str());
  if (s_ha_status) lv_label_set_text(s_ha_status, ha_status_text().c_str());
#if WITH_VOICE
  if (s_vc_status) lv_label_set_text(s_vc_status, vc_status_text().c_str());
#endif
#if WITH_ESPH
  if (s_es_status) lv_label_set_text(s_es_status, es_status_text().c_str());
#endif
  info_fill();
#if WITH_ZB_DIRECT
  ui_settings_tick_zigbee();   // Zigbee-Modul: Stand, Anlernen, Geraete und Werte
#if WITH_RULES
  ui_settings_tick_rules();    // Regeln: zuletzt ausgeloest, wartet, Fehler
#endif
#endif
}
