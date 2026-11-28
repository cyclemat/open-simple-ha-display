// ESPHome-kompatible Schnittstelle (Beta): Home Assistant verbindet sich ueber seine eingebaute ESPHome-Integration
// mit dem Display (TCP 6053, unverschluesselt, gefunden per mDNS "_esphomelib._tcp"). Das Display erscheint dort als
//   - Media Player: Musik/Radio und Ansagen aus Home Assistant ueber den Lautsprecher (MP3-Stream, audio.cpp)
//   - Sprach-Satellit ("Assist-Satellit"): Mikrofon-Ton an HA, Ansagen, "Gespraech starten" (voice.cpp)
// Eigene Umsetzung nach der Protokollbeschreibung api.proto aus aioesphomeapi (MIT) – kein Code aus ESPHome (GPL).
// Laeuft neben der Token-Verbindung (Kacheln, ha.cpp) und MQTT (Zigbee, ha_mqtt.cpp). Ab Werk AUS (NVS "esph").
#pragma once
#include <stdint.h>
#include <string>
#include "ha.h"   // HaVoiceCb

#ifndef WITH_ESPH
#define WITH_ESPH 0
#endif

struct EsphInfo {
  bool on = false, connected = false, voice = false;   // voice: HA hat den Sprach-Satelliten abonniert
  std::string status, client;
};

#if WITH_ESPH
void esph_begin();
bool esph_enabled();
void esph_set_enabled(bool on);
EsphInfo esph_info();
void esph_refresh();   // Home Assistant neu verbinden lassen (z. B. Sprach-Satellit an/aus)
// Sprach-Satellit (gleiche Ereignisse wie ha_voice_*: "stt-vad-end", "stt-end", "intent-end", "tts-end", "run-end", "error")
bool esph_voice_ready();
bool esph_voice_start(bool wake_in_ha, const char *wake_phrase, HaVoiceCb cb);
void esph_voice_audio(const int16_t *pcm, size_t samples);
void esph_voice_end();
void esph_voice_cancel();
bool esph_voice_active();
#else
inline void esph_begin() {}
inline bool esph_enabled() { return false; }
inline void esph_set_enabled(bool) {}
inline EsphInfo esph_info() { return EsphInfo(); }
inline void esph_refresh() {}
inline bool esph_voice_ready() { return false; }
inline bool esph_voice_start(bool, const char *, HaVoiceCb) { return false; }
inline void esph_voice_audio(const int16_t *, size_t) {}
inline void esph_voice_end() {}
inline void esph_voice_cancel() {}
inline bool esph_voice_active() { return false; }
#endif
