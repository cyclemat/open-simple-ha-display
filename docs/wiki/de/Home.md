# open-simple-HA Display – Wiki

🇩🇪 Deutsch · [🇬🇧 English](../en/Home.md)

Touch-Wanddisplay für Home Assistant auf dem ELECROW CrowPanel Advanced 7" (ESP32-P4) mit optionalem Zigbee-Modul
(ESP32-H2). *(Beta)* = eingebaut, aber noch nicht oder nur kurz an echter Hardware getestet.

## Seiten

1. **[Installation](Installation.md)** – Firmware aufspielen (Web-Flasher), erste Einrichtung, Update
2. **[Home Assistant](Home-Assistant.md)** – Zugangs-Token, Kacheln, Kameras, Ton
3. **[Zigbee](Zigbee.md)** – Geräte anlernen, MQTT, Funk-Einstellungen, Kanal wechseln, Fehlersuche
4. **[Sprachassistent und ESPHome](Sprachassistent-und-ESPHome.md)** – Mikrofon, Aufweckwörter, Media Player
5. **[Diagnose](Diagnose.md)** – serielle Befehle, Bildschirmfoto, häufige Fragen

## Kurzüberblick

| Was | Wie |
|---|---|
| Geräte aus Home Assistant aufs Display | WebSocket-API mit langlebigem Zugangs-Token – keine Integration nötig |
| Zigbee-Geräte des Displays nach Home Assistant | MQTT-Discovery über den Mosquitto-Broker |
| Musik, Ansagen, Sprach-Satellit | ESPHome-Schnittstelle *(Beta)* |
| Einstellungen | im Browser-Editor (`http://open-simple-ha.local/`) und am Display (Zahnrad) |

## Was du brauchst

- Elecrow CrowPanel Advanced 7" (ESP32-P4), Platine V1.2
- für Zigbee: das ESP32-H2-Funkmodul von Elecrow im Steckplatz des Displays
- Home Assistant im selben Netzwerk; für Zigbee und Ton das Add-on **Mosquitto broker**
- zum Aufspielen: PC mit Chrome oder Edge und ein USB-C-Datenkabel

Änderungen von Version zu Version: [CHANGELOG](../../../CHANGELOG.md)
