# open-simple-HA Display

🇩🇪 [Deutsch](#deutsch) · 🇬🇧 [English](#english)

## Deutsch

Ein Wanddisplay für **Home Assistant** auf dem ELECROW CrowPanel Advanced 7" (ESP32-P4 + ESP32-C6, 1024 × 600)
mit Zigbee-Funkmodul ESP32-H2. Abgeleitet von Simple Open Camper – gleiche Oberfläche, gleicher Web-Editor.

**Stand:** frühe Entwicklung, vieles ist *(Beta)* – siehe [CHANGELOG.md](CHANGELOG.md).

- Geräte aus Home Assistant als Kacheln, ohne eigene Integration (WebSocket-API mit Zugangs-Token)
- Zigbee-Geräte am Display erscheinen per MQTT in Home Assistant
- Kameras als Bildfolge, Ton, Tailscale
- Einrichtung im Browser: beim ersten Start WLAN `open-simple-HA-XXXX` wählen, Adresse `4.3.2.1`;
  Zugangspasswort ab Werk `panelsat`, beim ersten Öffnen muss ein eigenes vergeben werden

### Einrichten in Home Assistant
1. Langlebiges Zugangs-Token erstellen: Profil → Sicherheit → „Langlebige Zugangs-Token“.
2. Im Editor des Displays: Einstellungen → Home Assistant → Adresse und Token eintragen.
3. Für Zigbee-Geräte und Ton: Add-on „Mosquitto broker“, im Editor unter Einstellungen → MQTT eintragen.

### Bauen
PlatformIO (pioarduino), Umgebung `ha-display-p4`: `pio run` bzw. `pio run -t upload`.
Zigbee-Modul: `pio run -d h2`.

### Lizenzen fremder Bestandteile
LVGL (MIT), ArduinoJson (MIT), Inter (SIL OFL 1.1), Phosphor Icons (MIT), minimp3 (CC0), microlink/WireGuard-lwIP
(MIT/BSD), Material Design Icons (Apache 2.0 – werden nur auf Wunsch einzeln aus dem Internet nachgeladen).

## English

A wall display for **Home Assistant** on the ELECROW CrowPanel Advanced 7" (ESP32-P4 + ESP32-C6, 1024 × 600)
with an ESP32-H2 Zigbee radio module. Derived from Simple Open Camper – same on-screen UI, same web editor.

**Status:** early development, much of it is *(beta)* – see [CHANGELOG.md](CHANGELOG.md) (German).

- Home Assistant devices as tiles, no custom integration needed (WebSocket API with an access token)
- Zigbee devices paired to the display show up in Home Assistant via MQTT
- Cameras as image sequence, sound, Tailscale
- Setup in the browser: on first start join Wi-Fi `open-simple-HA-XXXX`, address `4.3.2.1`;
  factory password `panelsat`, you must set your own when first opening the web UI

### Setting up Home Assistant
1. Create a long-lived access token: Profile → Security → “Long-lived access tokens”.
2. In the display's editor: Settings → Home Assistant → enter address and token.
3. For Zigbee devices and sound: install the “Mosquitto broker” add-on and enter it under Settings → MQTT.

### Building
PlatformIO (pioarduino), environment `ha-display-p4`: `pio run` / `pio run -t upload`.
Zigbee module: `pio run -d h2`.
