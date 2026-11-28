# Voice assistant and ESPHome *(beta)*

[← Overview](Home.md) · [🇩🇪 Deutsch](../de/Sprachassistent-und-ESPHome.md)

## Voice assistant

The display listens through its built-in microphone and sends your question to Home Assistant's assistant (Assist).
A **speech-to-text** engine and – for the spoken reply – a **text-to-speech** engine must be set up there.

**Settings → Home Assistant → Voice assistant**

| Setting | Meaning |
|---|---|
| **Route to Home Assistant** | via the access token (nothing else needed) or as an ESPHome voice satellite |
| **Wake word** | detected on the display, or by Home Assistant (needs openWakeWord there; the display then continuously sends the microphone audio) |
| **Word on the display** | “Hi ESP”, “Alexa”, “Jarvis” or “Computer” |
| **Microphone gain** | when speaking normally the level should show about 30–70 % |
| **Strictness** | raise it if the assistant starts by itself (TV, conversations) |
| **Read the reply aloud** | needs a speaker on the display |
| **Listen now** | starts without a wake word |

The reply is shown as text on the display.

**Status:** speech recognition and the text reply are tested on the device. A spoken wake word, the spoken reply and
the wake word from Home Assistant are not yet confirmed. There is no echo cancellation.

## ESPHome interface

Enable **Settings → Home Assistant → ESPHome interface**. Home Assistant then finds the display under
*Devices & services* as an ESPHome device (port 6053, no key).

- **Media player:** music and announcements from Home Assistant through the display's speaker
- **Voice satellite:** when the voice assistant's route is set to “ESPHome”; the wake words can then also be changed
  from Home Assistant

The access-token connection (tiles) and MQTT (Zigbee) stay in place alongside.

**Status:** Home Assistant connects to the interface. Media player and voice satellite are not tested yet. The
connection is unencrypted.

> The interface is an independent implementation based on the protocol description in
> [aioesphomeapi](https://github.com/esphome/aioesphomeapi) (MIT). It contains no ESPHome code.
