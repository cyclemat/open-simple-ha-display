# Installation

[← Übersicht](Home.md) · [🇬🇧 English](../en/Installation.md)

## Firmware aufspielen (Web-Flasher)

1. Repository herunterladen und **`flasher.bat`** doppelklicken. Der Flasher öffnet sich unter
   `http://localhost:8766/flasher/` (Chrome oder Edge am PC).
2. **Sprache der Firmware** wählen: Deutsch oder English.
3. Display per USB-C an den PC, den passenden Knopf drücken und den seriellen Anschluss wählen.

| Knopf | Wirkung |
|---|---|
| **Nur Firmware (Update)** | Einstellungen, WLAN, Kacheln und Token bleiben erhalten |
| **Komplett** | für neue Geräte – **löscht alle Einstellungen** |

Hängt es bei „Connecting …“: am Display **BOOT** gedrückt halten, kurz **RESET** drücken, BOOT loslassen.

### Zigbee-Modul (ESP32-H2)

Das Modul hat im Flasher eine eigene Karte. Über die **USB-C-Buchse des Moduls** aufspielen, nicht die des Displays.
Reihenfolge: erst das Modul, dann das Display. „Nur Firmware“ behält das Zigbee-Netz und die angelernten Geräte.

### Die Dateien

| Datei in `release/` | Inhalt |
|---|---|
| `open-simple-ha-display.bin` | Display komplett, deutsch (ab `0x0`) |
| `open-simple-ha-display-en.bin` | Display komplett, englisch |
| `ota/open-simple-ha-display.bin`, `ota/open-simple-ha-display-en.bin` | nur die Firmware – für das Update über die Weboberfläche |
| `zigbee-modul-h2.bin` | Zigbee-Modul komplett (Programm + Gerätetreiber) |
| `ota/zigbee-modul-h2.bin` | Zigbee-Modul, nur das Programm (ab `0x10000`) |

## Erste Einrichtung

1. Das Display zeigt die Karte „Willkommen“ mit Name und Passwort seines Einrichtungs-WLANs.
2. Am Handy das WLAN **`open-simple-HA-XXXX`** wählen – die Einrichtung öffnet sich von selbst, sonst
   **`http://4.3.2.1/`** aufrufen.
3. Zugangspasswort ab Werk: **`panelsat`**. Beim ersten Öffnen musst du ein eigenes vergeben.
4. Unter **Einstellungen → Netzwerk** dein Heimnetz eintragen. Danach ist das Display unter
   `http://open-simple-ha.local/` erreichbar und schließt sein eigenes WLAN wieder.

Das Heimnetz lässt sich auch direkt am Display eintragen (Zahnrad → Netzwerk).

## Update ohne Kabel

Im Editor: **Einstellungen → Info → Firmware-Datei wählen** – die Datei aus `release/ota/`. Einstellungen bleiben
erhalten.

## Selbst bauen

```
pio run -t upload                       # Display, deutsch (Umgebung ha-display-p4)
pio run -e ha-display-p4-en -t upload   # Display, englisch
pio run -d h2 -t upload                 # Zigbee-Modul, über dessen eigene USB-C-Buchse
```

Braucht [PlatformIO](https://platformio.org/) mit [pioarduino](https://github.com/pioarduino/platform-espressif32).
