// Befehle ueber die serielle Schnittstelle – siehe debug_cmd.h
#include "debug_cmd.h"
#include <Arduino.h>
#include <ctype.h>
#include "esp_heap_caps.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hal/usb_serial_jtag_ll.h"   // USB des ESP32-S3 direkt lesen, ohne Treiber und Puffer
#include "app_config.h"
#include "net.h"
#include "z2m.h"
#include "zb_direct.h"
#include "voice.h"
#include "rules.h"
#include "esph.h"
#include "board.h"
#include "settings.h"
#include <lwip/sockets.h>
#include "dbglog.h"
#include "web_server.h"
#if defined(BOARD_P4) && BOARD_P4
// P4: WLAN und Bluetooth laufen im ESP32-C6 (ESP-Hosted). Dessen Firmware laesst sich vom P4 aus aktualisieren:
// Befehl "c6update" laedt sie von espressif.github.io (WLAN mit Internet noetig) und schreibt sie in den C6.
#include "esp32-hal-hosted.h"
#include "c6_update.h"
#define HAS_C6 1
#else
#define HAS_C6 0
#endif

#ifndef DISPLAY_TESTING
#define DISPLAY_TESTING 0
#endif

static char s_line[160];   // lang genug fuer "zb raw {…}"
static uint8_t s_len = 0;

// ---------------------------------------------------------------- Speicher nach jedem Startschritt
struct Mark {
  const char *name;
  uint32_t ms, free_int, min_int, min_ps;   // min_ps: Tiefstwert PSRAM in KB
};
static Mark s_marks[20];
static uint8_t s_nmarks = 0;

void debug_mark(const char *name) {
  if (s_nmarks >= sizeof(s_marks) / sizeof(s_marks[0])) return;
  s_marks[s_nmarks++] = {name, millis(), (uint32_t)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                         (uint32_t)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
                         (uint32_t)(heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM) / 1024)};
}

static void print_boot() {
  log_printf("\nInterner RAM beim Start (frei nach dem Schritt, Verbrauch des Schritts, Tiefstwert bis dahin):\n");
  uint32_t prev = 0;
  for (uint8_t i = 0; i < s_nmarks; i++) {
    const Mark &m = s_marks[i];
    long used = i ? (long)prev - (long)m.free_int : 0;
    log_printf("  %6lu ms  %-14s frei %4u KB  Verbrauch %6ld B  Tiefstwert %4u KB  PSRAM-Tiefstwert %5u KB\n",
               (unsigned long)m.ms, m.name, (unsigned)(m.free_int / 1024), used, (unsigned)(m.min_int / 1024),
               (unsigned)m.min_ps);
    prev = m.free_int;
  }
  log_printf("  jetzt              frei %4u KB, Tiefstwert %u KB\n\n",
             (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024),
             (unsigned)(heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024));
}

// ---------------------------------------------------------------- Tasks (Liste nur waehrend der Ausgabe im PSRAM)
static void print_tasks() {
  UBaseType_t n = uxTaskGetNumberOfTasks() + 4;
  TaskStatus_t *t = (TaskStatus_t *)heap_caps_malloc(n * sizeof(TaskStatus_t), MALLOC_CAP_SPIRAM);
  if (!t) return;
  n = uxTaskGetSystemState(t, n, nullptr);
  log_printf("\n%u Tasks (Reserve = nie benutzter Stack in Byte):\n", (unsigned)n);
  for (UBaseType_t i = 0; i < n; i++) {
    int core = t[i].xCoreID == tskNO_AFFINITY ? -1 : (int)t[i].xCoreID;
    log_printf("  %-16s Prio %2u  Kern %2d  Reserve %6u\n", t[i].pcTaskName, (unsigned)t[i].uxCurrentPriority, core,
               (unsigned)(t[i].usStackHighWaterMark * sizeof(StackType_t)));
  }
  log_printf("\n");
  heap_caps_free(t);
}

// ---------------------------------------------------------------- Screenshot (nur Display-Tests)
// Schickt den Bildspeicher roh ueber USB: "SOCSHOT <b> <h> RGB565\n", Pixel (little endian), "\nSOCEND\n".
// Abholen mit tools/screenshot.py. Liest direkt aus dem PSRAM – kein zusaetzlicher Speicher.
#if DISPLAY_TESTING
static bool jtag_write(const uint8_t *p, size_t n) {
  while (n) {
    uint32_t t0 = millis();
    while (!usb_serial_jtag_ll_txfifo_writable()) {
      if (millis() - t0 > 1000) return false;   // niemand liest mit
      delayMicroseconds(50);
    }
    uint32_t k = usb_serial_jtag_ll_write_txfifo(p, n);
    usb_serial_jtag_ll_txfifo_flush();
    p += k;
    n -= k;
  }
  return true;
}

static void send_screenshot() {
  const uint8_t *fb = (const uint8_t *)board_framebuffer();
  if (!fb) {
    log_printf("Kein Bildspeicher\n");
    return;
  }
  char head[48];
  int hn = snprintf(head, sizeof(head), "SOCSHOT %d %d RGB565\n", LCD_H_RES, LCD_V_RES);
  uint32_t t0 = millis();
  bool ok = jtag_write((const uint8_t *)head, hn);
  size_t total = (size_t)LCD_H_RES * LCD_V_RES * 2;
  for (size_t pos = 0; ok && pos < total; pos += 4096) ok = jtag_write(fb + pos, total - pos < 4096 ? total - pos : 4096);
  if (ok) jtag_write((const uint8_t *)"\nSOCEND\n", 8);
  log_printf("Screenshot %s (%lu ms)\n", ok ? "gesendet" : "abgebrochen", (unsigned long)(millis() - t0));
}
#endif

// Bildschirmfoto auf Anfrage ("shot") ueber die serielle Schnittstelle (UART/USB-Wandler, 115200): halbe Aufloesung,
// damit es in etwa einer halben Minute durch ist. Gleiches Format wie tools/screenshot.py ("SOCSHOT b h RGB565").
// div = 2: halbe Aufloesung (~27 s), div = 1: volle Aufloesung (~1 3/4 min, Befehl "shotfull")
static void send_shot(int div) {
  const uint16_t *fb = (const uint16_t *)board_framebuffer();
  if (!fb) {
    log_printf("Kein Bildspeicher\n");
    return;
  }
  const int w = LCD_H_RES / div, h = LCD_V_RES / div;
  Serial.printf("SOCSHOT %d %d RGB565\n", w, h);
  static uint16_t line[LCD_H_RES];
  for (int y = 0; y < h; y++) {
    const uint16_t *src = fb + (size_t)(y * div) * LCD_H_RES;
    for (int x = 0; x < w; x++) line[x] = src[x * div];
    Serial.write((const uint8_t *)line, (size_t)w * 2);
    if ((y & 15) == 0) delay(1);
  }
  Serial.print("\nSOCEND\n");
}

#if HAS_C6
// Funkchip (ESP32-C6) aus einer Datei auf der SD-Karte aktualisieren – z. B. zurueck auf Elecrows Original
// (network_adapter.bin, V2.12.3) als /sd/c6.bin. Prueft vorher, ob es wirklich eine C6-Firmware ist.
#endif

// ---------------------------------------------------------------- Status
static void ram_line(const char *name, uint32_t caps) {
  log_printf("  %-8s frei %5u KB, Tiefstwert %5u KB, groesster Block %5u KB, gesamt %5u KB\n", name,
             (unsigned)(heap_caps_get_free_size(caps) / 1024), (unsigned)(heap_caps_get_minimum_free_size(caps) / 1024),
             (unsigned)(heap_caps_get_largest_free_block(caps) / 1024), (unsigned)(heap_caps_get_total_size(caps) / 1024));
}

static const char *reset_reason() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "Einschalten";
    case ESP_RST_SW: return "Neustart (Software)";
    case ESP_RST_PANIC: return "Absturz";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT: return "Watchdog";
    case ESP_RST_BROWNOUT: return "Unterspannung";
    case ESP_RST_DEEPSLEEP: return "Tiefschlaf";
    default: return "sonstiges";
  }
}

static void print_info() {
  uint32_t up = millis() / 1000;
  log_printf("\n===== %s %s - Status =====\n", FW_NAME, FW_VERSION);
  log_printf("Laufzeit %luh %02lum %02lus, letzter Start: %s\n", (unsigned long)(up / 3600), (unsigned long)(up / 60 % 60),
             (unsigned long)(up % 60), reset_reason());
  log_printf("Speicher:\n");
  ram_line("intern", MALLOC_CAP_INTERNAL);
  ram_line("DMA", MALLOC_CAP_DMA);
  ram_line("PSRAM", MALLOC_CAP_SPIRAM);
  log_printf("Netz: %s, WLAN \"%s\" %d dBm, IP %s\n", net_status_text(), net_ssid().c_str(), net_rssi(), net_ip().c_str());
  log_printf("Panel-WLAN: %s \"%s\", Kanal %u, %d Teilnehmer, %s\n", net_ap_active() ? "an" : "aus", g_settings.ap_ssid.c_str(),
             g_settings.ap_channel, net_ap_clients(), net_ap_ip().c_str());
  log_printf("MQTT: %s (%s), %u Geraete\n", z2m_connected() ? "verbunden" : "getrennt", z2m_status_text(), (unsigned)z2m_count());
#if HAS_C6
  {
    uint32_t a = 0, b = 0, c = 0, x = 0, y = 0, z = 0;
    hostedGetHostVersion(&a, &b, &c);
    hostedGetSlaveVersion(&x, &y, &z);
    bool upd = hostedIsInitialized() && hostedHasUpdate();
    log_printf("Funkchip %s: Firmware %u.%u.%u, passend zum P4 waere %u.%u.%u%s\n", hostedGetSlaveTargetName(), (unsigned)x,
               (unsigned)y, (unsigned)z, (unsigned)a, (unsigned)b, (unsigned)c, upd ? " – Update verfuegbar (Befehl c6update)" : "");
  }
#endif
  float bv = board_battery_voltage();
  if (bv > 0) log_printf("Akku: %.2f V\n", bv);
  log_printf("Hintergrundbeleuchtung: %u %%%s\n", board_backlight(), board_is_dimmed() ? " (Ruhezustand)" : "");
  log_printf("==========================================\n\n");
}

// Belegte lwIP-Sockets zaehlen und (list) je Zeile mit Art, lokalem Port und Gegenstelle beschreiben
std::string debug_sockets(int *used, int *tcp, int *udp, bool list) {
  int n = 0, nt = 0, nu = 0;
  std::string out;
  for (int fd = LWIP_SOCKET_OFFSET; fd < LWIP_SOCKET_OFFSET + CONFIG_LWIP_MAX_SOCKETS; fd++) {
    int type = 0;
    socklen_t tl = sizeof(type);
    if (lwip_getsockopt(fd, SOL_SOCKET, SO_TYPE, &type, &tl) != 0) continue;
    n++;
    if (type == SOCK_STREAM) nt++;
    if (type == SOCK_DGRAM) nu++;
    if (!list) continue;
    struct sockaddr_storage la = {}, ra = {};
    socklen_t ll = sizeof(la), rl = sizeof(ra);
    char ls[32] = "-", rs[32] = "-", line[120];
    if (lwip_getsockname(fd, (struct sockaddr *)&la, &ll) == 0 && la.ss_family == AF_INET) {
      struct sockaddr_in *x = (struct sockaddr_in *)&la;
      snprintf(ls, sizeof(ls), "%s:%u", inet_ntoa(x->sin_addr), ntohs(x->sin_port));
    }
    if (lwip_getpeername(fd, (struct sockaddr *)&ra, &rl) == 0 && ra.ss_family == AF_INET) {
      struct sockaddr_in *x = (struct sockaddr_in *)&ra;
      snprintf(rs, sizeof(rs), "%s:%u", inet_ntoa(x->sin_addr), ntohs(x->sin_port));
    }
    snprintf(line, sizeof(line), "  fd %2d  %s  lokal %-21s  Gegenstelle %s\n", fd,
             type == SOCK_STREAM ? "TCP" : type == SOCK_DGRAM ? "UDP" : "RAW", ls, rs);
    out += line;
  }
  if (used) *used = n;
  if (tcp) *tcp = nt;
  if (udp) *udp = nu;
  return out;
}

static void run(const char *cmd) {
  if (!strcmp(cmd, "debug") || !strcmp(cmd, "info") || !strcmp(cmd, "ram") || !strcmp(cmd, "status")) {
    print_info();
  } else if (!strcmp(cmd, "tasks")) {
    print_tasks();
  } else if (!strcmp(cmd, "boot")) {
    print_boot();
  } else if (!strcmp(cmd, "sockets")) {   // belegte lwIP-Sockets (Vorrat ist klein, z. B. 16 fuer alles)
    int used = 0;
    std::string t = debug_sockets(&used, nullptr, nullptr, true);
    log_printf("%s%d von %d Sockets belegt\n", t.c_str(), used, CONFIG_LWIP_MAX_SOCKETS);
  } else if (!strcmp(cmd, "log on") || !strcmp(cmd, "log an")) {   // Debug-Log (SD-Karte) seriell schalten
    dbglog_set(true);
    log_printf("Debug-Log an%s\n", dbglog_dir().empty() ? " (noch keine SD-Karte/Ordner – nur Ringpuffer)" : "");
  } else if (!strcmp(cmd, "log off") || !strcmp(cmd, "log aus")) {
    dbglog_set(false);
    log_printf("Debug-Log aus\n");
  } else if (!strcmp(cmd, "log")) {
    log_printf("Debug-Log %s, Ordner %s, Datei %s, %lu Zeichen verloren\n", dbglog_on() ? "an" : "aus",
               dbglog_dir().empty() ? "-" : dbglog_dir().c_str(), dbglog_current().empty() ? "-" : dbglog_current().c_str(),
               (unsigned long)dbglog_lost());
    for (auto &f : dbglog_files()) log_printf("  %s  %ld Byte\n", f.name.c_str(), f.size);
  } else if (!strcmp(cmd, "log zeigen") || !strcmp(cmd, "log show")) {   // letzte 8 KB des Ringpuffers
    std::string r = dbglog_ring();
    if (r.size() > 8192) r = r.substr(r.size() - 8192);
    for (size_t i = 0; i < r.size(); i += 256) {   // in Stuecken, damit die Ausgabe nicht abreisst
      log_printf("%s", r.substr(i, 256).c_str());
      delay(2);
    }
    log_printf("\n----- Ende (%u Zeichen) -----\n", (unsigned)r.size());
#if DISPLAY_TESTING
  } else if (!strcmp(cmd, "screenshot")) {
    send_screenshot();
#endif
  } else if (!strcmp(cmd, "rules") || !strcmp(cmd, "regeln")) {   // Regeln: Stand und letzte Ereignisse
    rules_debug();
  } else if (!strcmp(cmd, "voice") || !strcmp(cmd, "voice go")) {   // Sprachassistent: Stand bzw. ohne Aufweckwort starten
    if (!strcmp(cmd, "voice go")) voice_trigger();
    VoiceInfo vi = voice_info();
    VoiceCfg vc = voice_cfg();
    log_printf("Sprachassistent: %s, Aufweckwort %s, Verstaerkung %d, Zustand %d, Pegel %d %%, %s\n", vc.on ? "an" : "aus",
               vc.wake ? "in Home Assistant" : vi.word.c_str(), vc.gain, vi.state, vi.level, vi.status.c_str());
    if (!vi.heard.empty() || !vi.reply.empty() || !vi.error.empty())
      log_printf("  verstanden: %s | Antwort: %s | Fehler: %s\n", vi.heard.c_str(), vi.reply.c_str(), vi.error.c_str());
  } else if (!strcmp(cmd, "esph")) {   // ESPHome-Schnittstelle: Stand
    EsphInfo ei = esph_info();
    log_printf("ESPHome: %s, %s, Sprach-Satellit %s, Gegenstelle %s\n", ei.on ? "an" : "aus", ei.status.c_str(),
               ei.voice ? "abonniert" : "nein", ei.client.c_str());
  } else if (!strcmp(cmd, "energy") || !strcmp(cmd, "energie")) {   // Energiefluss: Quellen und Werte
    extern void ha_energy_diag(void (*line)(const char *));
    ha_energy_diag([](const char *s) { log_printf("%s\n", s); });
  } else if (!strcmp(cmd, "cam")) {   // Kamerabilder aus Home Assistant: Zaehler
    extern void ui_ha_cam_diag(char *out, size_t n);
    char b[120];
    ui_ha_cam_diag(b, sizeof(b));
    log_printf("%s\n", b);
  } else if (!strcmp(cmd, "shot")) {
    send_shot(2);
  } else if (!strcmp(cmd, "shotfull")) {
    send_shot(1);
#if HAS_C6
  } else if (!strcmp(cmd, "c6update")) {
    std::string err;   // eigener Task (c6_update.cpp), blockiert die Konsole nicht mehr
    if (c6_update_start(false, err)) log_printf("Funkchip-Update: lade %s ... Panel startet danach neu.\n", hostedGetUpdateURL());
    else log_printf("Funkchip-Update nicht moeglich: %s\n", err.c_str());
  } else if (!strcmp(cmd, "c6datei")) {
    std::string err;
    if (c6_update_start(true, err)) log_printf("Funkchip-Update aus /sd/c6.bin laeuft – Panel startet danach neu.\n");
    else log_printf("Nicht moeglich: %s\n", err.c_str());
#endif
#if WITH_ZB_DIRECT
  } else if (!strncmp(cmd, "zb", 2) && (cmd[2] == 0 || cmd[2] == ' ')) {
    zbd_debug(cmd + 2);   // zb | zb list | zb permit [s] | zb refresh | zb trace | zb diag | zb raw {"c":…}
#endif
  } else if (!strcmp(cmd, "webpw")) {
    web_password_reset();
    log_printf("Zugangspasswort der Weboberflaeche ist wieder \"panelsat\" - beim naechsten Oeffnen ein neues festlegen.\n");
  } else if (!strcmp(cmd, "reboot") || !strcmp(cmd, "neustart")) {
    log_printf("Neustart ...\n");
    delay(200);
    ESP.restart();
  } else if (!strcmp(cmd, "help") || !strcmp(cmd, "?") || !strcmp(cmd, "hilfe")) {
    log_printf("Befehle: debug (bzw. info/ram/status), tasks, boot, webpw (Web-Passwort zuruecksetzen), rules, reboot, help%s%s\n",
               DISPLAY_TESTING ? ", screenshot (tools/screenshot.py)" : "",
               HAS_C6 ? ", c6update (Funkchip aus dem Internet), c6datei (Funkchip aus /sd/c6.bin)" : "");
#if WITH_ZB_DIRECT
    log_printf("Zigbee-Modul: zb (Stand), zb list, zb permit [Sekunden], zb refresh, zb trace, zb diag, zb nb (Funk), zb setup, zb channel [11..26], zb txpower [dBm], zb poll [s], zb reboot, zb raw {\"c\":\"info\"}\n");
#endif
  } else {
    log_printf("Unbekannter Befehl \"%s\" - help zeigt die Befehle\n", cmd);
  }
}

static void feed(char c) {
  if (c == '\r' || c == '\n') {
    if (s_len) {
      s_line[s_len] = 0;
      s_len = 0;
      run(s_line);
    }
  } else if (s_len < sizeof(s_line) - 1 && (uint8_t)c >= ' ') {
    s_line[s_len++] = tolower((unsigned char)c);
  }
}

void debug_poll() {
  uint8_t b[16];
  while (usb_serial_jtag_ll_rxfifo_data_available()) {
    uint32_t n = usb_serial_jtag_ll_read_rxfifo(b, sizeof(b));
    if (!n) break;
    for (uint32_t i = 0; i < n; i++) feed((char)b[i]);
  }
  while (Serial.available()) feed((char)Serial.read());   // UART0 (Stiftleiste / USB-Seriell-Wandler)
}
