// Oeffentliche Schnittstelle der Panel-Oberflaeche
#pragma once
#include <string>
void ui_init();
// Startbildschirm (ui_boot.cpp, nur HA Display): zeigen, waehrend setup() laeuft Fortschritt setzen (0..18 %),
// danach in jeder loop()-Runde ui_boot_tick() – er schliesst sich selbst, wenn WLAN/Home Assistant stehen
void ui_boot_show();
void ui_boot_step(int pct);
void ui_boot_tick();
bool ui_boot_active();
void ui_loop();                          // regelmaessig aus dem Arduino-loop aufrufen
void ui_bg_changed(const char *page);    // Hintergrundbild einer Seite wurde ersetzt
void ui_settings_changed();              // Einstellungen wurden extern (Web) geaendert
// Hinweis ueber den ganzen Bildschirm (aus Home Assistant, z. B. Tuerklingel). Aus jedem Task aufrufbar.
// camera: Entitaet "camera.xyz" oder leer; seconds: Anzeigedauer (0 = 30 s)
void ui_alert(const std::string &title, const std::string &text, const std::string &camera, int seconds);
void ui_saver_start();                   // Bildschirmschoner sofort zeigen (auch Vorschau)
void ui_saver_logo_changed();            // eigenes Logo neu laden
void ui_icons_changed();                 // eigene Kachel-Symbole (Flash/SD) neu einlesen und Kacheln neu aufbauen
#include <string>
// Live-Ansicht (Browser/App unter /live): Schaltbefehl in den UI-Task geben. a: 't' umschalten (wie Antippen),
// 'b' Helligkeit %, 'h' hue*1000+sat, 'c' Mired, 'm' MultiPlus-Schalter, 'l' Begrenzung 0,1 A. Nur Kacheln, die auf
// dem Panel liegen. false = Warteschlange voll bzw. unbekannte Aktion.
bool ui_live_queue(const std::string &key, char a, int value);
// Live-Ansicht: alle Kacheln fertig berechnet wie am Panel (Wert, Unterzeile, Farbe, Pegel, Ein/Aus) als JSON
// {"v":n,"t":{"<key>":{"n","v","s","a","f","l","lc","d","x","b"}}}. Aufruf aus dem Webserver; der UI-Task baut den Stand
// nur, solange jemand abfragt (15 s), und gibt ihn danach frei. Leer = noch kein Stand (gleich nochmal fragen).
// detail = Kachel, deren Fenster gerade offen ist: dann zusaetzlich "dk" und "r":[[Bezeichnung,Wert],…] (alle Werte)
std::string ui_live_snapshot(const std::string &detail = std::string());
