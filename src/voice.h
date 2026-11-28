// Sprachassistent (Beta): Mikrofon des CrowPanel (PDM, 16 kHz) + Assist-Pipeline von Home Assistant (ha.cpp).
// Aufweckwort wahlweise
//   - am Display: WakeNet "Hi ESP" (Modell aus dem Arduino-Framework, in die Firmware eingebettet) – Ton geht erst
//     nach dem Aufwecken an Home Assistant, oder
//   - in Home Assistant: das dort beim Assistenten eingestellte Wort (z. B. openWakeWord) – das Display sendet dafuer
//     laufend Ton.
// Antwort: Text in der Einblendung am Display (ui/ui_voice.cpp), auf Wunsch gesprochen ueber den Lautsprecher
// (audio.cpp, MP3 von HA). Ab Werk AUS (NVS "voice"); Task, Mikrofon und Modell gibt es nur, wenn eingeschaltet.
#pragma once
#include <stdint.h>
#include <string>

#ifndef WITH_VOICE
#define WITH_VOICE 0
#endif

#ifndef VOICE_PIN_CLK
#define VOICE_PIN_CLK 24    // PDM-Takt (Elecrow-Beispiel "Playback After Recording")
#endif
#ifndef VOICE_PIN_DIN
#define VOICE_PIN_DIN 26    // PDM-Daten
#endif

enum VoiceState : uint8_t { VOICE_OFF = 0, VOICE_IDLE, VOICE_LISTEN, VOICE_THINK, VOICE_SPEAK, VOICE_ERROR };
enum VoiceWake : uint8_t { VOICE_WAKE_DEVICE = 0, VOICE_WAKE_HA = 1 };
// Weg zu Home Assistant: Token (WebSocket-API, ha.cpp) oder als ESPHome-Sprach-Satellit (esph.cpp)
enum VoiceVia : uint8_t { VOICE_VIA_TOKEN = 0, VOICE_VIA_ESPHOME = 1 };

struct VoiceCfg {
  bool on = false;
  uint8_t wake = VOICE_WAKE_DEVICE;
  uint8_t gain = 8;      // Mikrofon-Verstaerkung 1..30 (PDM-Mikrofone sind leise)
  bool speak = true;     // Antwort vorlesen (braucht eingeschalteten Ton und einen Lautsprecher)
  uint8_t via = VOICE_VIA_TOKEN;
  uint8_t word = 0;      // Aufweckwort am Display: Nummer in der Liste voice_word_name() (0 = "Hi ESP")
  uint8_t strict = 0;    // Aufweckwort am Display: 0 = Vorgabe des Modells, 1..5 = strenger (weniger Fehlausloesungen)
};
struct VoiceInfo {
  uint8_t state = VOICE_OFF;
  std::string heard, reply, error;   // erkannter Satz, Antwort, Fehlermeldung
  std::string status;                // lesbarer Stand fuer die Einstellungen
  std::string word;                  // Aufweckwort am Display, z. B. "Hi ESP"
  int level = 0;                     // Mikrofon-Pegel 0..100 (zum Einstellen der Verstaerkung)
  uint32_t ver = 0;                  // aendert sich bei jeder Aenderung
};

#if WITH_VOICE
void voice_begin();
VoiceCfg voice_cfg();
void voice_set_cfg(const VoiceCfg &c);   // speichert, startet bzw. beendet den Task
VoiceInfo voice_info();
uint32_t voice_version();
void voice_trigger();                    // ohne Aufweckwort starten (Knopf, Diagnose)
void voice_cancel();                     // laufende Anfrage abbrechen, Einblendung schliessen
int voice_word_count();                  // eingebaute Aufweckwoerter (am Display)
const char *voice_word_name(int i);      // gesprochenes Wort, z. B. "Jarvis"
const char *voice_word_id(int i);        // Kennung, z. B. "wn9_jarvis_tts"
#else
inline void voice_begin() {}
inline VoiceCfg voice_cfg() { return VoiceCfg(); }
inline void voice_set_cfg(const VoiceCfg &) {}
inline VoiceInfo voice_info() { return VoiceInfo(); }
inline uint32_t voice_version() { return 0; }
inline void voice_trigger() {}
inline void voice_cancel() {}
inline int voice_word_count() { return 0; }
inline const char *voice_word_name(int) { return ""; }
inline const char *voice_word_id(int) { return ""; }
#endif
