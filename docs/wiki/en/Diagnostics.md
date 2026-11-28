# Diagnostics

[← Overview](Home.md) · [🇩🇪 Deutsch](../de/Diagnose.md)

Diagnostics only run on request – the display does not write a permanent log.

## Serial console

The display's USB-C port, 115200 baud. `help` lists all commands.

| Command | Shows / does |
|---|---|
| `debug` | overview: network, memory, connections |
| `zb` | state of the Zigbee module, devices, messages |
| `zb nb` | reception per device (RSSI, LQI), error counters |
| `zb scan` | signal level on every channel |
| `zb channel 20` | change the channel |
| `zb txpower 20`, `zb poll 60` | transmit power, polling of measurements |
| `zb setup`, `zb reboot` | set up devices again, restart the module |
| `zb trace on`, `zb diag on` | log switch commands / every radio message |
| `voice`, `voice go` | state of the voice assistant, listen without a wake word |
| `esph` | state of the ESPHome interface |
| `shot` | screenshot (fetch it with `tools/shot.py`) |

The results of the `zb` commands then appear under `zb` in the `log` section.

## Screenshot

```
python tools/shot.py COM5 image.png          # half resolution, about 30 s
python tools/shot.py COM5 image.png full     # full resolution, about 2 min
```

## Debug log

Can be switched on in the editor under **Settings → Info**; writes to the SD card or to memory.

## Frequent questions

**The display is not reachable at `open-simple-ha.local`.**
The IP address is shown on the display under gear icon → Info. Some networks do not pass on `.local` names.

**Forgot the web password.**
Reset it on the display under gear icon → Network.

**Tiles from Home Assistant stay empty.**
Look at gear icon → Home Assistant → “Status”. Usually the address is wrong or the token was deleted in Home
Assistant.

**Zigbee devices do not appear in Home Assistant.**
Check MQTT (gear icon → MQTT): the Mosquitto broker must be running and the MQTT integration set up.

**Zigbee reacts sluggishly.**
See [Zigbee → Troubleshooting](Zigbee.md#troubleshooting) – almost always a channel occupied by Wi-Fi.
