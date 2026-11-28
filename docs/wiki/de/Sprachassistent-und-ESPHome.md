# Sprachassistent und ESPHome *(Beta)*

[← Übersicht](Home.md) · [🇬🇧 English](../en/Voice-assistant-and-ESPHome.md)

## Sprachassistent

Das Display hört über sein eingebautes Mikrofon zu und schickt die Frage an den Assistenten von Home Assistant
(Assist). Dort müssen eine **Spracherkennung** und – für die gesprochene Antwort – eine **Sprachausgabe**
eingerichtet sein.

**Einstellungen → Home Assistant → Sprachassistent**

| Einstellung | Bedeutung |
|---|---|
| **Weg zu Home Assistant** | über das Zugangs-Token (nichts weiter nötig) oder als ESPHome-Sprach-Satellit |
| **Aufweckwort** | am Display erkannt oder aus Home Assistant (braucht dort openWakeWord; das Display sendet dann laufend den Mikrofon-Ton) |
| **Wort am Display** | „Hi ESP“, „Alexa“, „Jarvis“ oder „Computer“ |
| **Mikrofon-Verstärkung** | Beim normalen Sprechen sollte der Pegel etwa 30–70 % zeigen |
| **Strenge** | höher stellen, wenn der Assistent von selbst anspringt (Fernseher, Gespräche) |
| **Antwort vorlesen** | braucht einen Lautsprecher am Display |
| **Jetzt zuhören** | startet ohne Aufweckwort |

Die Antwort erscheint als Text auf dem Display.

**Stand:** Spracherkennung und Antworttext sind am Gerät getestet. Aufweckwort gesprochen, gesprochene Antwort und
Aufweckwort aus Home Assistant sind noch nicht bestätigt. Es gibt keine Echo-Unterdrückung.

## ESPHome-Schnittstelle

**Einstellungen → Home Assistant → ESPHome-Schnittstelle** einschalten. Home Assistant findet das Display dann unter
*Geräte & Dienste* als ESPHome-Gerät (Port 6053, ohne Schlüssel).

- **Media Player:** Musik und Ansagen aus Home Assistant über den Lautsprecher des Displays
- **Sprach-Satellit:** wenn der Sprachassistent auf den Weg „ESPHome“ gestellt ist; die Aufweckwörter lassen sich dann
  auch in Home Assistant umstellen

Die Verbindung über das Zugangs-Token (Kacheln) und MQTT (Zigbee) bleibt daneben bestehen.

**Stand:** Home Assistant verbindet sich mit der Schnittstelle. Media Player und Sprach-Satellit sind noch nicht
getestet. Die Verbindung ist unverschlüsselt.

> Die Schnittstelle ist eine eigene Umsetzung nach der Protokollbeschreibung aus
> [aioesphomeapi](https://github.com/esphome/aioesphomeapi) (MIT). Sie enthält keinen Code aus ESPHome.
