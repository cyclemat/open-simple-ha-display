// Persistente Einstellungen (NVS)
#pragma once
#include <Arduino.h>

enum NetMode : uint8_t {
  NET_STA = 0,    // Netzwerk-Modus: Panel im Heimnetz
  NET_AP = 1,     // Router-Modus: Panel spannt eigenes WLAN mit DHCP auf
  NET_APSTA = 2,  // Kombi: eigenes WLAN + Heimnetz mit Weiterleitung ins Internet
  NET_OFF = 3,    // WLAN ganz aus: spart internen RAM (~40 KB) und stoert Bluetooth nicht
};

enum SaverMode : uint8_t {
  SAVER_DIM = 0,     // Dashboard abgedunkelt
  SAVER_BLACK = 1,   // schwarzes Bild, Beleuchtung aus (schont das LCD am meisten)
  SAVER_CLOCK = 2,   // dunkle Uhr, wechselt jede Minute die Position
  SAVER_BOUNCE = 3,  // huepfendes Logo mit Farbwechsel
  SAVER_DUEL = 4,    // Ball-Duell: zwei Schlaeger spielen automatisch
};

struct Settings {
  uint8_t net_mode = NET_STA;
  uint8_t web_mode = 0;        // Webinterface: 0 immer an, 1 nur bei Bedarf (Knopf am Panel, aus nach 15 min ohne Zugriff)
  String ap_ssid, ap_pass;     // Panel-WLAN (Router/Kombi)
  uint8_t ap_channel = 13;
  bool mqtt_on = true;         // MQTT ganz aus: kein Client, keine Verbindungsversuche (Zigbee2MQTT faellt weg)
  bool mqtt_auto = true;       // Broker im Panel-WLAN automatisch suchen (Router/Kombi)
  String wifi_ssid, wifi_pass;
  String hostname;
  String mqtt_host, mqtt_user, mqtt_pass, mqtt_base;
  uint16_t mqtt_port = 1883;
  uint8_t brightness = 80;     // %
  uint16_t dim_after = 120;    // Sekunden, 0 = nie
  uint8_t dim_level = 10;      // %, 0 = Display aus
  uint8_t saver = 0;           // SaverMode: Ruhezustand
  bool saver_recolor = true;   // Huepfendes Logo: Farbe beim Abprallen wechseln
  bool bar_min = false;        // Kopfleiste: nur das Einstellungs-Symbol (ohne Reiter, Uhr, Statussymbole);
                               // Seiten wechseln dann nur durch Wischen, unten zeigen Punkte die Seite
  String tz;
  // LED-Ring (nur Boards mit UI_LEDRING, z. B. CrowPanel 1.46")
  bool ring_knob = true;       // beim Drehen zeigt ein Lichtpunkt die Stelle in der Geraeteliste
  bool ring_warn = true;       // rot pulsieren, wenn eine Gasflasche/Batterie auf dem Panel knapp wird
  uint8_t ring_warn_pct = 10;  // Grenze in %
  uint8_t ring_bri = 30;       // Helligkeit in %
};

extern Settings g_settings;

void settings_load();
void settings_save();
bool settings_mqtt_configured();            // Host gesetzt oder automatische Suche aktiv
bool settings_mqtt_auto_active();           // automatische Broker-Suche im Panel-WLAN
Settings settings_copy();                    // thread-sicher (fuer den Web-Task)
void settings_apply(const Settings &s);      // uebernimmt + speichert (nur aus dem Haupt-Task)
