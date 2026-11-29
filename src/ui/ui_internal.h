// Interne Schnittstellen zwischen den UI-Modulen
#pragma once
#include <functional>
#include <string>
#include <lvgl.h>
#include <vector>
#include "../z2m.h"
struct Layout;

enum SettingsSection { SEC_WIFI = 0, SEC_HA, SEC_MQTT, SEC_DISPLAY, SEC_AUDIO, SEC_ZIGBEE, SEC_RULES, SEC_BACKUP, SEC_INFO, SEC_COUNT };

// ui_main.cpp
void ui_main_rebuild();
lv_obj_t *ui_main_screen();

// ui_detail.cpp
// Texte fuer fehlende Geraete je nach Herkunft (Zigbee2MQTT, eingebautes Zigbee, Shelly, Shelly-BT, WLED)
const char *ui_dev_missing_text(const std::string &key);   // Kachel-Unterzeile
const char *ui_dev_gone_text(const std::string &key);      // Hinweis beim Antippen
void ui_detail_open(const std::string &key);
void ui_detail_update();
void ui_detail_close();
bool ui_detail_is_open();

// ui_settings.cpp
void ui_settings_open(int section);
void ui_settings_close();
bool ui_settings_is_open();
void ui_settings_tick();                 // 1x pro Sekunde
void ui_settings_refresh();

std::string ui_age_text(int32_t age_s);
std::vector<ControlView> ui_arrange_items();   // Zigbee-Geraete fuer "automatisch anordnen"
std::string ui_num(float v, int decimals, const char *unit);   // "12,84 V", NAN -> "–"

// ui_main.cpp: fertige Kachel-Daten (Zusatzdisplays bekommen sie vom Hauptpanel, ui_remote.cpp)
struct TileModel {
  std::string name, icon, value, sub;   // icon = Zeichen aus der Icon-Schrift (UTF-8)
  uint32_t accent = 0x9AA5B1;           // Farbe von Icon/Pegel (RGB)
  int fill = -1;                        // Pegel 0..100, -1 = keiner
  bool lit = false;                     // eingeschaltet (Licht/Schalter)
  uint32_t lit_color = 0;               // Lichtfarbe bei lit (RGB)
  bool dim = false;                     // nicht erreichbar / veraltet
  uint8_t act = 0;                      // 1 = Antippen schaltet um
  // Licht (Zigbee): dimmbar, Farbe, Farbtemperatur – fuer das Dimm-Fenster der Zusatzdisplays
  int bri = -1;                         // Helligkeit 0..100, -1 = nicht dimmbar
  bool color = false;                   // Farbrad moeglich
  int hue = -1, sat = -1;               // aktuelle Farbe 0..360 / 0..100
  int ct = -1, ct_min = 0, ct_max = 0;  // Farbtemperatur in Mired (-1 = keine)
  // MultiPlus/Ladegeraet ueber den GX – fuer das Bedienfenster der Zusatzdisplays
  uint8_t vset = 0;                     // 0 nicht schaltbar, 1 MultiPlus (1/2/3/4), 2 Ladegeraet (1 ein, 4 aus)
  int vmode = -1;                       // aktuelle Schalterstellung
  int vlim = -1;                        // Netzstrom-Begrenzung in 0,1 A, -1 = nicht einstellbar
};
bool ui_tile_model(const std::string &key, TileModel &m);   // false = unbekannte Kachel
bool ui_tile_action(const std::string &key, std::string *err);   // wie Antippen am Panel
// Fest ein- bzw. ausschalten (Regeln): sendet ON/OFF statt umzuschalten – mehrfaches Ausloesen bleibt ohne Wirkung
bool ui_tile_switch(const std::string &key, bool on, std::string *err);
// Licht: 'b' Helligkeit %, 'h' hue*1000+sat, 'c' Mired; MultiPlus/Ladegeraet: 'm' Schalter, 'l' Begrenzung in 0,1 A
bool ui_tile_set(const std::string &key, char what, int value);
std::vector<std::string> ui_tile_keys();   // alle Kacheln aller Seiten (Reihenfolge der Seiten)
// Alle Werte eines Geraets als (Bezeichnung, Wert) – Akku, Victron, Gas, Heizung, Zigbee (UI-Task); name = Anzeigename
std::vector<std::pair<std::string, std::string>> ui_tile_rows(const std::string &key, std::string *name = nullptr);
void ui_live_tick();                        // ui_live.cpp: Befehle der Live-Ansicht ausfuehren (UI-Task)

// ui_ha.cpp (Home Assistant: Bedienfenster aller Geraetearten, Kamerabilder)
void ui_ha_open(const std::string &key);   // Bedienfenster bzw. Kamera im Vollbild
void ui_ha_update();                       // in jeder ui_loop-Runde
void ui_ha_close();
bool ui_ha_is_open();
void ui_ha_cam_tiles_reset();              // bevor die Kacheln neu aufgebaut werden
// Vorschaubild in eine Kachel haengen; live = laufend neues Bild (Kachel-Art "live", z. B. als ganze Seite)
void ui_ha_cam_tile(lv_obj_t *tile, const std::string &key, int w, int h, bool live = false);
// Energiefluss-Kachel "ha:energy" (ui_energy.cpp): Solar, Netz, Haus, Batterie mit laufenden Punkten
void ui_energy_reset();                    // bevor die Kacheln neu aufgebaut werden
void ui_energy_tile(lv_obj_t *tile, int w, int h);
void ui_energy_update();

// ui_voice.cpp (Sprachassistent: Einblendung)
void ui_voice_tick();

// ui_saver.cpp
void ui_saver_start();
void ui_saver_stop();
void ui_saver_tick();                    // in jeder ui_loop-Runde
bool ui_saver_active();
void ui_saver_logo_changed();

// ui_input.cpp
struct InputOptions {
  std::string title;
  std::string hint;
  std::string initial;
  bool password = false;
  bool numeric = false;
  int max_len = 64;
  std::string check_label;              // optionales Kontrollkaestchen
  bool check_value = false;
  std::function<void(const std::string &text, bool checked)> on_ok;
};
void ui_input_open(const InputOptions &opt);
void ui_confirm(const char *title, const char *text, const char *ok_label, bool danger, std::function<void()> on_ok);
bool ui_input_is_open();

// Gemeinsame Hilfen
void ui_rename_device(const std::string &key);   // Dialog zum Umbenennen
