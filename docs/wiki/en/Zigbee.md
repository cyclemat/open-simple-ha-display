# Zigbee

[← Overview](Home.md) · [🇩🇪 Deutsch](../de/Zigbee.md)

Zigbee devices connect directly to the display – through the ESP32-H2 radio module in the slot on the back. No
Zigbee2MQTT and no Zigbee stick needed. The supplied antenna must be plugged onto the module.

## Pairing devices

1. **Settings → Zigbee → “Pair device”** (on the display or in the editor). The network is open for 3 minutes.
2. Put the device into pairing mode – usually hold its button until it blinks fast; switch lamps off and on several
   times.
3. The module interviews the device and sets up its reports. New devices get a tile automatically.

Tap a device for values, settings, a custom name, or to remove it.

## Showing them in Home Assistant

1. Install the **Mosquitto broker** add-on in Home Assistant and set up the MQTT integration.
2. In the editor: **Settings → MQTT** → broker address, user and password.
3. The devices appear under *Devices & services → MQTT* – switchable and with all readings.

When you remove a device on the display, it is removed from Home Assistant too.

## Radio settings

**Settings → Zigbee → Radio**

| Setting | Meaning |
|---|---|
| **Channel** (11–26) | The module asks all devices to move along. Mains-powered devices follow at once, battery devices when they next wake up; some have to be paired again. |
| **Transmit power** | 20 dBm (full) down to −24 dBm |
| **Poll measurements** | Polls power, voltage and energy when a device does not report by itself. Off up to every 10 min. |

| Button | Effect |
|---|---|
| **Measure channels** | signal level on every channel – shows where Wi-Fi or other networks interfere |
| **Check reception** | signal strength (RSSI) and link quality (LQI) per device |
| **Set up devices again** | repeats binding and reporting setup |
| **Restart module** | network and devices are kept |

Results appear under **“Messages of the module”** (“Module messages” in the editor).

### Finding the right channel

Zigbee and Wi-Fi share the 2.4 GHz band. One Wi-Fi channel covers several Zigbee channels:

| Wi-Fi channel | interferes with Zigbee channel | quiet next to it |
|---|---|---|
| 1 | 11–14 | 15 |
| 6 | 16–19 | 20 |
| 11 | 21–24 | 25, 26 |

“Measure channels” shows the levels in dBm. Around −110 is quiet, anything above roughly −90 is occupied.

## Troubleshooting

| Symptom | What to do |
|---|---|
| Devices react late – fast at first, then nothing, then everything at once | “Measure channels” and move to a quiet channel. In testing this was the cause (Wi-Fi on Zigbee channel 17). |
| A mains-powered device stops reacting entirely | unplug it for 10 seconds |
| A battery device is missing after a channel change | operate it once; if that does not help, pair it again |
| “Module does not answer” | check that the module sits properly in its slot, restart the display |
| The “send errors” counter keeps rising | check reception: RSSI better than about −80 dBm and LQI above 30 are fine |

Switch commands go out in order per device: one at a time, and when tapping quickly the last request wins.

## Re-forming the network

**Settings → Zigbee → “Re-form network”** (on the display only): all devices lose their connection and must be
paired again. Only needed for stubborn problems. The new network uses the configured channel.
