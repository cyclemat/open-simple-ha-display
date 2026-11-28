<p align="center">
  <img src="assets/GitHub-Banner.png" alt="open-simple-HA Display – touch wall display for Home Assistant" width="100%">
</p>

<h1 align="center">open-simple-HA Display</h1>
<h3 align="center">Touch wall display for Home Assistant: tiles for every device, Zigbee right on the display, cameras – no custom integration</h3>

<p align="center">
  <img src="https://img.shields.io/badge/Hardware-ESP32--P4%20%2B%20ESP32--H2-0089D0" alt="Hardware">
  <img src="https://img.shields.io/badge/Display-1024%C3%97600%20touch-blue" alt="Display">
  <img src="https://img.shields.io/badge/Framework-Arduino%20%2F%20ESP--IDF%205-orange" alt="Framework">
  <img src="https://img.shields.io/badge/Connection-Home%20Assistant%20%7C%20MQTT%20%7C%20Zigbee-blueviolet" alt="Connection">
  <img src="https://img.shields.io/badge/Integration-not%20needed-brightgreen" alt="No integration">
  <img src="https://img.shields.io/badge/License-PolyForm%20Noncommercial-blue" alt="License PolyForm Noncommercial">
  <img src="https://img.shields.io/badge/Status-early%20beta-yellow" alt="Status">
</p>

<p align="center">
  <a href="README.md">🇩🇪 Deutsch</a> · <strong>🇬🇧 English</strong>
</p>

> **Your Home Assistant on the wall – lights, climate, covers, cameras and Zigbee on a 7-inch touch screen.**

<p align="center">
  <img src="assets/screenshot.png" alt="Screenshot of the display: Home Assistant tiles, an icon-only tile and a background image" width="85%">
  <br><em>Screenshot taken straight from the display (1024 × 600): Home Assistant tiles, an icon-only tile and a custom background – top bar set to “settings icon only”.</em>
</p>

---

## 🚧 Early beta – testers and ideas welcome!

This project is brand new. Running on the real device: boot, Wi-Fi, tiles from Home Assistant, camera tiles, a
Zigbee plug and a button on the radio module (fast switching too), Zigbee devices in Home Assistant, channel change,
speech recognition through the microphone. Much of the rest is built but **not yet, or only briefly, tested on real
hardware** – marked *(beta)* below. The exact state is in the **[CHANGELOG](CHANGELOG.md)** (German).

📖 Detailed guides are in the **[wiki](https://github.com/cyclemat/open-simple-ha-display/wiki/Overview)**.

> ℹ️ There is a German and an English firmware. The English one is built but has not been reviewed on the device
> yet – a few texts may still show up in German.

---

## 🚀 About

A wall display with a 7-inch touch screen (1024 × 600) that connects straight to **Home Assistant** and shows and
controls its devices as tiles. You build the pages in a browser editor served by the display itself.

> 💡 **Where it comes from:** The display grew out of my camper project
> [Simple Open Camper](https://github.com/cyclemat/simple-open-camper), where the same panel runs a caravan without
> any Home Assistant. For home I wanted exactly that UI and editor – but **only** for Home Assistant.

- 🏠 Connects **directly** to Home Assistant – no integration, no HACS, just an access token
- 🐝 **Zigbee on the display**: devices paired to the built-in radio module appear in Home Assistant automatically
- 📶 Lives on your **home network**; it only opens its own Wi-Fi for setup
- 🖥️ All settings in the browser, stored permanently

---

## ✨ Features

**On the display**
- 💡 **Tiles** show the real light colour (colour, white tone, brightness bar). Tap to switch, long-press for controls
- 🧩 **Every Home Assistant device type** *(beta)*: lights and switches with dimming and colour; sensors, binary
  sensors, climate, covers, locks, media players, scenes, scripts, fans, vacuums, alarm panels, numbers, selects and
  more as value tiles with their own control window
- 🔘 **“Icon only” tile**: no frame, no text, freely sized – ideal on a floor plan background
- 📷 **Cameras** *(beta)*: preview in the tile, full screen on tap (image sequence, no video with sound)
- 🖼️ **Background image per page**, up to eight pages, swipe to change
- 🔝 **Switchable top bar** *(beta)*: full (page tabs, clock, status) or just the settings icon
- 🌙 **Idle mode** with dimming, clock or screensaver
- ⚙️ **Settings on the display too**: network, Home Assistant, MQTT, display, sound, Zigbee, backup, info

**Home Assistant**
- 🔑 Signs in with a **long-lived access token** on the WebSocket API – the display only subscribes to what is
  placed as a tile
- 🐝 **Zigbee → Home Assistant** via MQTT: lights and plugs switchable, all readings as sensors
- 🔆 **Display brightness**, 🔔 **play sound** *(beta)* and volume as devices in Home Assistant
- 🎙️ **Voice assistant** *(beta)*: microphone in the display, wake word on the device (“Hi ESP”, “Alexa”, “Jarvis”,
  “Computer”) or from Home Assistant, reply as text and spoken
- 🔌 **ESPHome interface** *(beta)*: the display additionally shows up as an ESPHome device – media player for music
  and announcements, voice satellite
- 📡 **Configurable Zigbee radio**: channel, transmit power and polling of measurements, plus channel scan and
  reception readout
- 🔁 **No data loop**: the display only reports what is attached to itself

**Browser editor**
- ✏️ Drag tiles, resize, manage pages and backgrounds – also on a phone
- 🎨 **Home Assistant icon catalogue** *(beta)*: search any Material Design icon and load it onto the display
- 📱 **Live view** (`/live`): operate the display from the browser
- 🔐 **Tailscale** *(beta)*: reach the editor from anywhere, no open port
- 💾 Backup to SD card, update through the web UI

---

## 📋 Requirements

- **Display:** Elecrow CrowPanel Advanced 7" (ESP32-P4), board V1.2 – **[on Amazon](https://link.amazon/B04j2pDnV)**
- **Zigbee** (optional): Elecrow's ESP32-H2 radio module for the display's module slot
- **Home Assistant** on the same network
- For Zigbee devices and sound also the **Mosquitto broker** add-on in Home Assistant
- To build it yourself: [PlatformIO](https://platformio.org/) with [pioarduino](https://github.com/pioarduino/platform-espressif32)

> ℹ️ Only the 7" panel in revision V1.2 (chip revision 1.3) has been tested so far. Elecrow's 9" and 10.1" variants
> are untested.

---

## 📦 Installation

### ⚡ Web flasher (no toolchain needed)

Flash the ready-made firmware over USB straight from the browser – on a PC with Chrome or Edge:

- **Local:** download the repository and double-click `flasher.bat`. The flasher opens at
  `http://localhost:8766/flasher/`.
- **Online:** **[cyclemat.github.io/open-simple-ha-display/flasher](https://cyclemat.github.io/open-simple-ha-display/flasher/)**
  – nothing to download, just open it.

“Firmware only (update)” keeps all settings; “Complete” sets the device up from scratch and **erases all
settings**. The firmware comes in **German and English** – pick the language in the flasher. The files are in the
[`release/`](release/) folder (English ones end in `-en`).

The **Zigbee module** (ESP32-H2) has its own card in the flasher *(beta)*: flash it through the module's own
USB-C port, module first, then the display. An update keeps the Zigbee network and the paired devices.

### 🛠 Build it yourself

1. Flash the firmware (USB-C on the display):
   ```
   pio run -t upload
   ```
   Environment `ha-display-p4` (German) or `ha-display-p4-en` (English).
2. Zigbee module (once, through its own USB-C port): `pio run -d h2 -t upload`
3. The display shows the boot screen and then a “Welcome” card with the name and password of its setup Wi-Fi.

### 🧭 First setup

1. On your phone join the Wi-Fi **`open-simple-HA-XXXX`** – setup opens by itself, otherwise go to
   **`http://4.3.2.1/`**. (Or enter your home network directly on the display.)
2. Factory password: **`panelsat`**. You must set your own when you first open the web UI.
3. Enter your home network under **Settings → Network**. The display is then reachable at
   `http://open-simple-ha.local/` and closes its own Wi-Fi again.

---

## 🏠 Connecting Home Assistant

1. In Home Assistant click your name (bottom left) → **Security** → **Long-lived access tokens** → create a token.
2. In the display's editor: **Settings → Home Assistant** → enter the address (e.g. `http://192.168.1.10:8123`) and
   the token → “Save and connect”.
3. Your devices now appear in the device list on the left. Drag them onto the display, save – done.

The token stays stored in the display and is never shown. Encrypted connections (`https://`) work with a publicly
valid certificate, not with a self-signed one.

### 🐝 Zigbee devices in Home Assistant

1. Install the **Mosquitto broker** add-on in Home Assistant and set up the MQTT integration.
2. In the editor: **Settings → MQTT** → broker address, user and password.
3. Pair devices under **Settings → Zigbee**. They appear in Home Assistant under *Devices & services → MQTT* –
   switchable and with all their readings.

The display also registers itself as a device: **Display** (brightness, on/off), **Sound** and **Volume**.

### 🔁 No data loop

- The display only reports what is attached to its own Zigbee module – never anything that comes from Home Assistant.
- It recognises its own devices in Home Assistant and does not offer them again in the device list.
- If you remove a Zigbee device on the display, it is removed from Home Assistant too – even later, if the display
  was off in between.

---

## ⚙ More features

### 🔘 “Icon only” tile
Enable it for a tile under **Appearance** in the editor. The icon fills the tile and grows with it when you resize
(minimum 40 × 40). Colour = state; tap and long-press work like on the normal tile.

### 🎨 Icons
Besides the built-in icons you can upload your own PNGs or use the **HA** button to search Home Assistant's icon
catalogue (English names as after `mdi:`). The chosen icon is loaded onto the display; the browser needs internet
access for that. Up to 96 custom icons.

### 📷 Cameras *(beta)*
Drag a camera entity onto the display. The tile fetches a new image every 10 seconds; tapping shows the camera full
screen with continuously refreshed images. It is an image sequence – no smooth video and no sound.

### 🔔 Sound from Home Assistant *(beta)*
Connect a speaker (4–8 Ω) to the display's speaker socket. In Home Assistant call the display's “Ton” (sound)
notification with the message `gong`, `beep`, `alarm`, `stop` or the name of an MP3 file in the SD card's `/sounds`
folder.

### 🎙️ Voice assistant *(beta)*
**Settings → Home Assistant → Voice assistant**. The display listens through its built-in microphone and sends your
question to Home Assistant's assistant (speech-to-text and – for the spoken reply – text-to-speech must be set up
there). Wake word on the display: “Hi ESP”, “Alexa”, “Jarvis” or “Computer”; alternatively Home Assistant detects
the word (openWakeWord). If the assistant starts by itself, raise the **strictness**. The reply is shown as text;
the spoken reply needs a speaker on the display.

### 🔌 ESPHome interface *(beta)*
Enable **Settings → Home Assistant → ESPHome interface**. Home Assistant then finds the display under
*Devices & services* as an ESPHome device (port 6053, no key) with a **media player** for music and announcements
and – if the voice assistant is set to “ESPHome” – as a **voice satellite**. The access-token connection (tiles) and
MQTT (Zigbee) stay in place alongside. It is an independent implementation of the protocol, not ESPHome code.

### 📡 Zigbee radio
**Settings → Zigbee → Radio** (on the display and in the editor):
- **Channel** 11–26 – the devices move along. Zigbee shares the 2.4 GHz band with Wi-Fi; next to Wi-Fi channels 1, 6
  and 11 the Zigbee channels 15, 20 and 25 are usually the quietest. “Measure channels” shows where it is quiet.
- **Transmit power** and **poll measurements** (power, voltage, energy of devices that do not report by themselves)
- **Check reception** shows signal strength and link quality per device, plus counters for send errors
- Switch commands go out in order per device; when tapping quickly the last request wins

> 💡 Zigbee devices reacting late or not at all: first “Measure channels” and move to a quiet channel. In testing
> exactly that was the cause (Wi-Fi sitting on the Zigbee channel).

### 🔝 Top bar *(beta)*
**Settings → Display → Top bar**: “Show only the settings icon” hides page tabs, clock and status icons. You then
change pages by swiping; dots at the bottom show the current page.

### 🔐 Tailscale *(beta)*
**Settings → Network → Tailscale**: the display joins your tailnet and the editor becomes reachable from anywhere at
its 100.x address.

### 🛠 Maintenance and diagnostics
- **Update:** Settings → Info → choose the firmware file (settings are kept)
- **Reset the web password:** on the display under Settings → Network
- **Serial console** (115200 baud): `help` lists the commands, e.g. `debug`, `zb`, `zb nb`, `zb scan`, `voice`, `esph`
- **Screenshot** over USB: `python tools/shot.py COM5 image.png`

---

## ⚠ Known limitations

- Zigbee on a channel occupied by Wi-Fi: reports arrive late or not at all. Remedy: change the channel
  (Settings → Zigbee → Radio).
- Battery devices follow a channel change only when they next wake up; some have to be paired again.
- Zigbee device settings can only be changed on the display, not from Home Assistant. Button actions arrive there as
  a plain sensor.
- Alarm panels that need a code cannot be operated.
- The English firmware is built but not yet reviewed on the device; a few texts may still be German.
- Voice assistant: speech recognition and the text reply are tested on the device; wake word, spoken reply, media
  player and voice satellite via ESPHome are not yet. No echo cancellation.
- The ESPHome interface is unencrypted (no Noise key).

---

## 🧩 Libraries, fonts and icons

| Part | Source | Licence |
|---|---|---|
| LVGL 8.4 | [lvgl/lvgl](https://github.com/lvgl/lvgl) | MIT |
| ArduinoJson | [bblanchon/ArduinoJson](https://github.com/bblanchon/ArduinoJson) | MIT |
| Arduino-ESP32 / ESP-IDF | [espressif](https://github.com/espressif/arduino-esp32) | Apache-2.0 |
| microlink, WireGuard for lwIP (Tailscale) | `src/third_party/microlink` | MIT / BSD |
| minimp3 | [lieff/minimp3](https://github.com/lieff/minimp3) | CC0 |
| WakeNet (wake words), models in `assets/wakenet` | [espressif/esp-sr](https://github.com/espressif/esp-sr) | Espressif MIT (Espressif chips only) |
| Inter (font) | [rsms/inter](https://github.com/rsms/inter) | SIL OFL 1.1 |
| Phosphor Icons (built-in icons) | [phosphor-icons](https://github.com/phosphor-icons/core) | MIT |
| Material Design Icons (loaded on request only) | [Pictogrammers](https://pictogrammers.com/library/mdi/) | Apache-2.0 |

The names of Zigbee values follow [Zigbee2MQTT](https://www.zigbee2mqtt.io/) (protocol knowledge only, own code).
The Zigbee module's device list (`release/zb_drivers.bin`) is generated from
[zigbee-herdsman-converters](https://github.com/Koenkk/zigbee-herdsman-converters) (MIT).
The ESPHome interface is an independent implementation based on the protocol description in
[aioesphomeapi](https://github.com/esphome/aioesphomeapi) (MIT) – without any ESPHome code.

---

## 📝 Changes

See **[CHANGELOG.md](CHANGELOG.md)** (German).

## 🛠 Feedback & contributions

- Please report bugs and ideas as an issue – ideally with a log from the serial console
- Tested something marked *(beta)* here? Let me know – also if it does not work!

---

## ❤ Support

This project is built in my spare time. If it helps you, I'm happy about a coffee:

**[☕ PayPal – support CycleMat](https://paypal.me/cyclemat)**

---

## 📜 Licence

**[PolyForm Noncommercial 1.0.0](LICENSE)** – Copyright © 2026 cyclemat.

- ✅ **Allowed:** private use, modification and sharing – without commercial purpose.
- ❌ **Not allowed without a separate licence:** selling the firmware or devices running it, commercial
  installation, or offering it as a service.
- Parts in `src/third_party/` are under their own permissive licences.

---

## 📄 Trademarks

**A private hobby project.** Not affiliated with Home Assistant (Open Home Foundation), Elecrow, Espressif, Tailscale
or Zigbee2MQTT. The names mentioned are trademarks of their owners and are used for description only.
