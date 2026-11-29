// HA Display: Home-Assistant-Wanddisplay auf dem CrowPanel Advanced 7" (ESP32-P4), abgeleitet von Simple Open Camper.
// HA-Geraete als Kacheln (WebSocket-API, src/ha.*), eigenes Zigbee-Modul per MQTT nach HA (src/ha_mqtt.*);
// Layout und Einrichtung per Web-Editor (http://<panel>/)
#include <Arduino.h>
#include <LittleFS.h>
#include <lvgl.h>

#include "app.h"
#include "app_config.h"
#include "esp_heap_caps.h"
#include "esp_task_wdt.h"
#include "mbedtls/platform.h"
#include "board.h"
#include "layout.h"
#include "net.h"
#include "settings.h"
#include "ui/ui.h"
#include "web_server.h"
#include "z2m.h"
#include "ha.h"
#include "ha_mqtt.h"
#include "voice.h"
#include "rules.h"
#include "esph.h"
#include "audio.h"
#include "sdcard.h"
#include "user_icons.h"
#include "debug_cmd.h"
#include "zb_direct.h"
#include "dbglog.h"
#include "tailscale.h"

static void apply_settings_event(Settings *st) {
  Settings old = settings_copy();
  bool mqtt_changed = old.mqtt_host != st->mqtt_host || old.mqtt_port != st->mqtt_port || old.mqtt_user != st->mqtt_user ||
                      old.mqtt_pass != st->mqtt_pass || old.mqtt_base != st->mqtt_base;
  bool tz_changed = old.tz != st->tz;
  bool restart = old.net_mode != st->net_mode || old.ap_ssid != st->ap_ssid || old.ap_pass != st->ap_pass ||
                 old.ap_channel != st->ap_channel || old.hostname != st->hostname;
  mqtt_changed |= old.mqtt_auto != st->mqtt_auto || old.mqtt_on != st->mqtt_on;
  settings_apply(*st);
  if (restart) {
    // Betriebsart/Panel-WLAN wirken erst nach Neustart; Antwort an den Browser ist bereits raus
    delay(800);
    ESP.restart();
  }
  board_set_backlight(st->brightness);
  if (tz_changed) configTzTime(st->tz.c_str(), "pool.ntp.org", "time.google.com");
  if (mqtt_changed) z2m_restart();
  ui_settings_changed();
}

static void handle_events() {
  AppEvent ev;
  while (app_poll(ev)) {
    switch (ev.type) {
      case EV_LAYOUT_CHANGED: break;  // Layout-Version wird von der Oberflaeche selbst beobachtet
      case EV_BG_CHANGED: ui_bg_changed(ev.s); break;
      case EV_ICONS_CHANGED: ui_icons_changed(); break;
      case EV_SETTINGS_CHANGED: {
        Settings *st = (Settings *)ev.ptr;
        apply_settings_event(st);
        delete st;
        break;
      }
      case EV_WIFI_CHANGED: {
        Settings *st = (Settings *)ev.ptr;
        Settings cur = settings_copy();
        cur.wifi_ssid = st->wifi_ssid;
        cur.wifi_pass = st->wifi_pass;
        settings_apply(cur);
        delete st;
        net_reconnect();
        break;
      }
      case EV_SAVER_PREVIEW: ui_saver_start(); break;
      case EV_SAVER_LOGO: ui_saver_logo_changed(); break;
      case EV_REBOOT:
        delay(400);
        ESP.restart();
        break;
    }
  }
}

// Debug-Log: Zusatz fuer die Zustandszeile alle 60 s (laeuft im Task "dbglog")
static std::string dbg_status() {
  std::string s = std::string("MQTT ") + (z2m_connected() ? "verbunden" : "getrennt") + " (" + std::to_string(z2m_count()) + ")";
  {
    HaInfo hi = ha_info();
    if (hi.on) s += " · HA " + hi.status + " (" + std::to_string(hi.entities) + ")";
  }
#if WITH_ZB_DIRECT
  if (zbd_enabled()) s += std::string(" · Zigbee-Modul ") + (zbd_present() ? "da" : "fehlt");
#endif
  std::string ts = ts_status_line();
  if (!ts.empty()) s += " · " + ts;
  if (net_ap_active()) s += " · Panel-WLAN " + std::to_string(net_ap_clients()) + " Teilnehmer";
  int used = 0, tcp = 0, udp = 0;
  debug_sockets(&used, &tcp, &udp, false);
  s += " · Sockets " + std::to_string(used) + "/" + std::to_string(CONFIG_LWIP_MAX_SOCKETS) + " (TCP " + std::to_string(tcp) +
       ", UDP " + std::to_string(udp) + ")";
  return s;
}

// Debug-Log an: sind die Sockets fast aufgebraucht, alle mit Gegenstelle ins Log schreiben (hoechstens einmal je Minute).
// Dann weist der Webserver neue Verbindungen ab ("error in accept (23)") – so steht der Verursacher in der Datei.
static void sockets_watch() {
  static uint32_t t_check = 0, t_dump = 0;
  if (!dbglog_on() || millis() - t_check < 5000) return;
  t_check = millis();
  int used = 0;
  debug_sockets(&used, nullptr, nullptr, false);
  if (used < CONFIG_LWIP_MAX_SOCKETS - 1 || (t_dump && millis() - t_dump < 60000)) return;
  t_dump = millis();
  std::string t = "Sockets fast voll (" + std::to_string(used) + "/" + std::to_string(CONFIG_LWIP_MAX_SOCKETS) + "):\n" +
                  debug_sockets(nullptr, nullptr, nullptr, true);
  dbglog_note(t.c_str());
}

#if APP_MBEDTLS_PSRAM
// TLS-Puffer ins PSRAM (app_config.h); reicht das PSRAM nicht, wie bisher intern
static void *tls_calloc(size_t n, size_t size) {
  void *p = heap_caps_calloc(n, size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  return p ? p : heap_caps_calloc(n, size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
}
#endif

void setup() {
  heap_caps_malloc_extmem_enable(APP_EXTMEM_MIN);   // kleine Speicherstuecke ins PSRAM (app_config.h)
#if APP_MBEDTLS_PSRAM
  mbedtls_platform_set_calloc_free(tls_calloc, free);
#endif
  Serial.begin(115200);
  delay(50);
  log_i("%s %s startet", FW_NAME, FW_VERSION);
  app_events_init();
  debug_mark("start");
  settings_load();
  if (!LittleFS.begin(false)) {
    // Erster Start nach dem Loeschen: LittleFS formatiert die ganze Partition (fast 8 MB, viele Sekunden). Solange
    // kommen die Leerlauf-Tasks nicht dran -> Watchdog-Neustart. Darum fuer das Formatieren nur warnen statt neu starten.
    esp_task_wdt_config_t slow = {.timeout_ms = 120000, .idle_core_mask = 0, .trigger_panic = false};
    esp_task_wdt_reconfigure(&slow);
    log_w("Dateisystem wird eingerichtet (erster Start) …");
    if (!LittleFS.begin(true)) log_e("LittleFS konnte nicht eingebunden werden");
    uint32_t mask = 0;
#if CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU0
    mask |= 1u << 0;
#endif
#if CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1
    mask |= 1u << 1;
#endif
    esp_task_wdt_config_t normal = {.timeout_ms = CONFIG_ESP_TASK_WDT_TIMEOUT_S * 1000, .idle_core_mask = mask,
#if CONFIG_ESP_TASK_WDT_PANIC
                                    .trigger_panic = true};
#else
                                    .trigger_panic = false};
#endif
    esp_task_wdt_reconfigure(&normal);
  }
  layout_init();
  debug_mark("layout");

  if (!board_init()) {
    log_e("Display-Initialisierung fehlgeschlagen");
  }
  debug_mark("display");
  ui_boot_show();      // Startbildschirm mit echtem Fortschritt (ui/ui_boot.cpp)
  ui_boot_step(2);
  board_set_backlight(g_settings.brightness);
  debug_mark("startbild");
  log_i("Akkuspannung: %.2f V", board_battery_voltage());
  sd_begin();          // braucht den IO-Expander (CS) aus board_init
  // Debug-Log (ab Werk aus, Editor: Einstellungen > Info): 64 KB im PSRAM, Dateien auf der SD-Karte (panel/logs)
  dbglog_begin(64 * 1024, []() -> const char * { return sd_ok() ? SD_DIR "/logs" : ""; });
  dbglog_set_status(dbg_status);
  bg_migrate();        // Hintergruende auf die SD-Karte verschieben bzw. alte Rohbilder entfernen
  debug_mark("sd");
  ui_boot_step(5);
#if WITH_USER_ICONS
  user_icons_begin();  // eigene Kachel-Symbole aus Flash und SD-Karte (vor der Oberflaeche)
  debug_mark("symbole");
#endif
  net_begin();         // WLAN/Netzwerk-Stack zuerst – MQTT setzt darauf auf
  debug_mark("wlan");
  ui_boot_step(10);
  ha_mqtt_begin();      // Kennung/Themen fuer MQTT nach Home Assistant – vor dem MQTT-Client
  ha_begin();           // Home Assistant (WebSocket-API mit Token), ab Werk aus
  z2m_begin();         // vor der Oberflaeche, damit das Geraetemodell existiert
  debug_mark("mqtt");
  audio_begin();       // Ton/Musik (nur P4, Verstaerker bleibt aus, bis etwas spielt) – ab Werk aus
  ts_begin();          // Tailscale (nur P4, ab Werk aus): eigener Task, startet mit WLAN
  zbd_begin();         // Zigbee-Funkmodul (ESP32-H2) per UART – nur mit WITH_ZB_DIRECT, sonst leer
  debug_mark("module");
  ui_boot_step(13);
  ui_init();
  debug_mark("oberflaeche");
  ui_boot_step(16);
  lv_timer_handler();  // erstes Bild zeichnen, dann Licht an
  board_set_backlight(g_settings.brightness);
  web_begin();
  debug_mark("webserver");
  voice_begin();       // Sprachassistent (Mikrofon, Aufweckwort) – ab Werk aus
  esph_begin();        // ESPHome-Schnittstelle (Media Player, Sprach-Satellit) – ab Werk aus
  rules_begin();       // Regeln aus /rules.json (ohne Regeln laeuft nichts)
}

void loop() {
  debug_poll();       // Befehle ueber die serielle Schnittstelle (debug, tasks, boot, reboot, help)
  static uint8_t marked = 0;   // Speicher nach 10 s und 60 s merken (Geraeteliste von Zigbee2MQTT ist dann da)
  if (marked == 0 && millis() > 10000) { debug_mark("nach 10 s"); marked = 1; }
  if (marked == 1 && millis() > 60000) { debug_mark("nach 60 s"); marked = 2; }
  ui_boot_tick();     // Startbildschirm: Fortschritt nach echtem Stand, schliesst sich selbst
  uint32_t wait = lv_timer_handler();
  handle_events();
  net_loop();
  web_loop();         // Webinterface "bei Bedarf": nach 15 min ohne Zugriff beenden
  sockets_watch();    // nur mit Debug-Log: volle Sockets protokollieren
  ui_loop();
  rules_loop();       // Regeln: nur bei Ereignissen (Zigbee-Meldung, Kachel aendert sich, Uhrzeit)
  delay(wait > 10 ? 10 : (wait < 2 ? 2 : wait));
}
