# Installation

[← Overview](Home.md) · [🇩🇪 Deutsch](../de/Installation.md)

## Flashing the firmware (web flasher)

1. Download the repository and double-click **`flasher.bat`**. The flasher opens at
   `http://localhost:8766/flasher/` (Chrome or Edge on a PC).
2. Pick the **firmware language**: Deutsch or English.
3. Connect the display to the PC via USB-C, press the matching button and choose the serial port.

| Button | Effect |
|---|---|
| **Firmware only (update)** | settings, Wi-Fi, tiles and token are kept |
| **Complete** | for new devices – **erases all settings** |

Stuck at “Connecting …”: hold **BOOT** on the display, tap **RESET**, release BOOT.

### Zigbee module (ESP32-H2)

The module has its own card in the flasher. Flash it through the **module's own USB-C port**, not the display's.
Order: module first, then the display. “Firmware only” keeps the Zigbee network and the paired devices.

### The files

| File in `release/` | Content |
|---|---|
| `open-simple-ha-display.bin` | display, complete image, German (at `0x0`) |
| `open-simple-ha-display-en.bin` | display, complete image, English |
| `ota/open-simple-ha-display.bin`, `ota/open-simple-ha-display-en.bin` | firmware only – for updating through the web UI |
| `zigbee-modul-h2.bin` | Zigbee module, complete (firmware + device drivers) |
| `ota/zigbee-modul-h2.bin` | Zigbee module, firmware only (at `0x10000`) |

## First setup

1. The display shows a “Welcome” card with the name and password of its setup Wi-Fi.
2. On your phone join the Wi-Fi **`open-simple-HA-XXXX`** – setup opens by itself, otherwise go to
   **`http://4.3.2.1/`**.
3. Factory password: **`panelsat`**. You must set your own the first time you open it.
4. Enter your home network under **Settings → Network**. The display is then reachable at
   `http://open-simple-ha.local/` and closes its own Wi-Fi again.

The home network can also be entered directly on the display (gear icon → Network).

## Updating without a cable

In the editor: **Settings → Info → choose the firmware file** – the file from `release/ota/`. Settings are kept.

## Build it yourself

```
pio run -t upload                       # display, German (environment ha-display-p4)
pio run -e ha-display-p4-en -t upload   # display, English
pio run -d h2 -t upload                 # Zigbee module, through its own USB-C port
```

Needs [PlatformIO](https://platformio.org/) with [pioarduino](https://github.com/pioarduino/platform-espressif32).
