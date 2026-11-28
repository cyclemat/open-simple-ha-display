// Home Assistant: Verbindung zur WebSocket-API (ws://<ha>:8123/api/websocket) mit langlebigem Zugangs-Token.
//
// - Das Panel abonniert nur die Entitaeten, die als Kachel auf dem Panel liegen (subscribe_entities) – wenig RAM,
//   auch bei grossen HA-Installationen. Die volle Liste fuer den Editor holt der Browser ueber /api/hass/states
//   (webserver.cpp reicht /api/states von HA durch, ohne sie im Panel zu speichern).
// - Kachel-Schluessel: "ha:<entity_id>", z. B. "ha:light.wohnzimmer".
// - Lampen und Schalter (light, switch, input_boolean, siren) erscheinen wie Zigbee-Geraete (ControlView): Kachel,
//   Dimm-/Farbfenster. Alle anderen Geraetearten bekommen eine Wert-Kachel und ein Bedienfenster (ui/ui_ha.cpp).
// - Kein Kreislauf: Zustaende aus HA werden nur angezeigt, nie weitergemeldet.
// Ab Werk AUS (NVS "ha": on, url, tok). Der Task laeuft nur, wenn eingeschaltet und eingerichtet.
#pragma once
#include <stdint.h>
#include <functional>
#include <string>
#include <vector>
#include <ArduinoJson.h>
#include "z2m.h"

#define HA_KEY_PREFIX "ha:"
inline bool ha_is_key(const std::string &k) { return k.compare(0, 3, HA_KEY_PREFIX) == 0; }
inline std::string ha_entity_of(const std::string &key) { return ha_is_key(key) ? key.substr(3) : std::string(); }
std::string ha_domain(const std::string &key_or_entity);   // "light" aus "ha:light.x" bzw. "light.x"
bool ha_is_ctl_key(const std::string &key);                 // Lampe/Schalter -> Kachel wie Zigbee (ControlView)
inline bool ha_is_camera_key(const std::string &key) { return key.compare(0, 10, "ha:camera.") == 0; }

struct HaCfg {
  bool on = false;
  std::string url;     // "http://192.168.1.10:8123" (auch ohne http:// und ohne Port)
  std::string token;   // langlebiges Zugangs-Token (HA: Profil > Sicherheit)
};
struct HaInfo {
  bool on = false, configured = false, connected = false;
  std::string status;    // lesbarer Stand
  std::string version;   // HA-Version
  int entities = 0;      // abonnierte Entitaeten
};

void ha_begin();
HaCfg ha_cfg();
void ha_set_cfg(const HaCfg &c);          // speichert und verbindet neu
HaInfo ha_info();
bool ha_connected();
// Entitaet ist ein eigenes Geraet dieses Displays (per MQTT an HA gemeldet): wird nie ueber HA angezeigt/geschaltet
bool ha_is_own(const std::string &entity_id);
uint32_t ha_version();                    // aendert sich bei jeder Zustandsaenderung
// Adresse fuer HTTP-Abrufe (Kamerabilder, Liste fuer den Editor): "http://host:8123", leer = nicht eingerichtet
std::string ha_http_base();
std::string ha_token();

// Welche Entitaeten gebraucht werden (alle "ha:"-Kacheln des Layouts) – aus dem UI-Task, wenn sich das Layout aendert
void ha_want(const std::vector<std::string> &entity_ids);
// Zustand einer Entitaet lesen: fn laeuft unter der Sperre (kurz halten). false = (noch) unbekannt
bool ha_with(const std::string &entity_id, const std::function<void(const std::string &state, JsonObjectConst attrs)> &fn);
// Dienst aufrufen, z. B. ha_call("light", "turn_on", "light.x", "{\"brightness_pct\":50}")
bool ha_call(const char *domain, const char *service, const std::string &entity_id, const std::string &data_json = "");

// ---- Sprachassistent: Assist-Pipeline von Home Assistant ueber dieselbe Verbindung (voice.cpp)
// Ablauf: ha_voice_start() -> Ereignis "run-start" -> Mikrofon-Ton mit ha_voice_audio() nachschieben (wird gepuffert,
// bis HA bereit ist) -> bei "stt-vad-end"/"stt-end" ha_voice_end() -> "intent-end" (Antworttext), "tts-end"
// (Adresse der gesprochenen Antwort), "run-end". Fehler kommen als "error" mit {code, message}.
// Der Rueckruf laeuft im HA-Task: nur kurz Werte uebernehmen, nichts Langes tun.
typedef std::function<void(const char *type, JsonObjectConst data)> HaVoiceCb;
// wake_in_ha: Home Assistant erkennt das Aufweckwort selbst (Stufe "wake_word", braucht dort z. B. openWakeWord) –
// dann laeuft der Ton schon vor dem Aufwecken; Ereignis "wake_word-end" = erkannt. Sonst beginnt HA gleich mit dem Zuhoeren.
bool ha_voice_start(bool want_tts, bool wake_in_ha, HaVoiceCb cb);   // false = nicht verbunden oder schon eine Anfrage aktiv
void ha_voice_audio(const int16_t *pcm, size_t samples);     // 16 kHz, 16 Bit, mono
void ha_voice_end();                                         // Aufnahme zu Ende
void ha_voice_cancel();                                      // Anfrage verwerfen (kein Rueckruf mehr)
bool ha_voice_active();

// ---- Lampen/Schalter wie Zigbee-Geraete (z2m.cpp reicht "ha:"-Schluessel hierher weiter)
bool ha_ctl_get(const std::string &key, ControlView &out);
void ha_ctl_toggle(const std::string &key);
void ha_ctl_set_on(const std::string &key, bool on);
void ha_ctl_set_brightness_pct(const std::string &key, int pct);
void ha_ctl_set_ct(const std::string &key, int mired);
void ha_ctl_set_color_hs(const std::string &key, float hue, float sat);

// ---- Wert-Kachel fuer alle anderen Geraetearten
struct HaTile {
  bool found = false;       // Entitaet bekannt
  bool dim = false;         // nicht erreichbar
  bool lit = false;         // aktiv (Symbol in Akzentfarbe)
  std::string name, value, sub;
  const char *icon = "";    // Zeichen aus der Icon-Schrift
  uint32_t accent = 0x9AA5B1;
  int fill = -1;            // Pegel 0..100 (Batterie), -1 = keiner
  uint8_t tap = 0;          // kurzes Tippen: 0 = Bedienfenster, 1 = ausfuehren/umschalten
};
bool ha_tile(const std::string &key, HaTile &t);
// Kurzes Tippen auf die Kachel: schaltet/startet, wenn die Geraeteart das hergibt. msg = Hinweis fuer den Nutzer.
// false = nichts ausgefuehrt (dann oeffnet die Oberflaeche das Bedienfenster)
bool ha_tile_tap(const std::string &key, std::string *msg);

// ---- Bedienfenster: was es zu einer Entitaet zu sehen und zu bedienen gibt (ohne LVGL, gebaut in ui/ui_ha.cpp)
struct HaBtn {
  std::string label;
  const char *icon = nullptr;
  std::string domain, service, data;   // data: JSON-Objekt als Text oder leer
  bool active = false;                 // aktueller Zustand (hervorgehoben)
  bool confirm = false;                // erst nach Rueckfrage
};
struct HaSlider {
  std::string label, unit;
  float min = 0, max = 100, step = 1, value = 0;
  std::string domain, service, field;  // Dienst mit {field: wert}
  float scale = 1;                     // gesendeter Wert = Anzeige * scale
};
struct HaSpec {
  bool found = false;
  std::string name, line;              // Titel, Zustandszeile
  const char *icon = "";
  uint32_t accent = 0x9AA5B1;
  std::vector<HaBtn> buttons;          // Hauptknoepfe
  std::vector<HaSlider> sliders;
  std::string opt_title;               // Auswahl (Betriebsart, Quelle …)
  std::vector<HaBtn> options;
  std::vector<std::pair<std::string, std::string>> rows;   // weitere Werte
};
HaSpec ha_spec(const std::string &key);
