// Panel -> Home Assistant ueber MQTT-Discovery (Broker von HA, z. B. Add-on Mosquitto):
// - Zigbee-Geraete am Funkmodul des Panels (zb_direct): Lampen/Schalter schaltbar, alle gemeldeten Werte als Sensoren
// - das Panel selbst: Display-Beleuchtung (Licht), Ton abspielen (notify), Lautstaerke (number)
// Themen:  <basis>/<id>/status                 online/offline (Letzter Wille)
//          <basis>/<id>/zb/<ieee>/state        alle Werte eines Geraets als JSON (wie Zigbee2MQTT)
//          <basis>/<id>/zb/<ieee>/<kanal>      Zustand eines Schaltkanals ("main", "l1", "l2" …), …/set = Befehl
//          <basis>/<id>/display, …/volume      Zustand; …/display/set, …/volume/set, …/sound/set = Befehle
// Kein Kreislauf: gemeldet wird nur, was am Panel selbst haengt – nie etwas, das aus Home Assistant kommt. Jede
// gemeldete Entitaet traegt das Attribut "open_simple_ha" (Kennung des Panels); der Editor blendet sie in der Liste der
// HA-Entitaeten aus. Themen unter homeassistant/ werden nie ausgewertet (nur homeassistant/status = HA neu gestartet).
#pragma once
#include <string>
#include <vector>

void ha_mqtt_begin();
std::string ha_mqtt_id();                    // Kennung des Panels (6 Hex-Zeichen)
std::string ha_mqtt_status_topic();          // fuer den Letzten Willen
std::vector<std::string> ha_mqtt_topics();   // zu abonnierende Themen
void ha_mqtt_on_connect();                   // Broker (neu) verbunden: alles neu melden
bool ha_mqtt_handle(const std::string &topic, const char *payload, size_t len);   // true = war fuer uns
void ha_mqtt_zb_changed(const std::string &ieee);   // neuer Wert eines Zigbee-Geraets (aus dem Zigbee-Task)
void ha_mqtt_tick();                         // aus dem MQTT-Arbeitstask: Ausstehendes gedrosselt senden
