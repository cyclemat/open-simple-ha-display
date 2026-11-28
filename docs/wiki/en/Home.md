# open-simple-HA Display – Wiki

[🇩🇪 Deutsch](../de/Home.md) · 🇬🇧 English

Touch wall display for Home Assistant on the ELECROW CrowPanel Advanced 7" (ESP32-P4) with an optional Zigbee module
(ESP32-H2). *(beta)* = built in, but not yet or only briefly tested on real hardware.

## Pages

1. **[Installation](Installation.md)** – flashing the firmware (web flasher), first setup, updates
2. **[Home Assistant](Home-Assistant.md)** – access token, tiles, cameras, sound
3. **[Zigbee](Zigbee.md)** – pairing devices, MQTT, radio settings, changing the channel, troubleshooting
4. **[Voice assistant and ESPHome](Voice-assistant-and-ESPHome.md)** – microphone, wake words, media player
5. **[Diagnostics](Diagnostics.md)** – serial commands, screenshot, frequent questions

## At a glance

| What | How |
|---|---|
| Home Assistant devices on the display | WebSocket API with a long-lived access token – no integration needed |
| The display's Zigbee devices in Home Assistant | MQTT discovery through the Mosquitto broker |
| Music, announcements, voice satellite | ESPHome interface *(beta)* |
| Settings | in the browser editor (`http://open-simple-ha.local/`) and on the display (gear icon) |

## What you need

- Elecrow CrowPanel Advanced 7" (ESP32-P4), board V1.2
- for Zigbee: Elecrow's ESP32-H2 radio module in the display's module slot
- Home Assistant on the same network; for Zigbee and sound the **Mosquitto broker** add-on
- for flashing: a PC with Chrome or Edge and a USB-C data cable

Changes from version to version: [CHANGELOG](../../../CHANGELOG.md) (German)
