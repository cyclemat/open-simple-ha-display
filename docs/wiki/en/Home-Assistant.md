# Home Assistant

[← Overview](Home.md) · [🇩🇪 Deutsch](../de/Home-Assistant.md)

## Connecting

1. In Home Assistant click your name at the bottom left → **Security** → **Long-lived access tokens** → create a
   token.
2. In the display's editor: **Settings → Home Assistant** → enter the address (e.g. `http://192.168.1.10:8123`) and
   the token → “Save and connect”.
3. The devices now appear in the device list on the left. Drag them onto the display and save.

The token stays stored in the display and is never shown. It can also be entered on the display itself (gear icon →
Home Assistant) – as it is very long, pasting it in the browser is easier.

`https://` works with a publicly valid certificate, not with a self-signed one.

## Tiles

- **Lights and switches:** tap to switch, long-press for brightness and colour. The tile shows the real light colour.
- **Everything else** (sensors, climate, covers, locks, media players, scenes, scripts …) *(beta)*: value tile with
  its own control window.
- **“Icon only”:** in the editor under *Appearance*. No frame, no text, freely sized – good on a floor plan used as
  the background image.
- The display only subscribes to what is placed as a tile.

## Cameras *(beta)*

Drag a camera entity onto the display. The tile fetches a new image every 10 seconds; tapping shows the camera full
screen. It is an image sequence – no smooth video, no sound.

## Sound from Home Assistant *(beta)*

Connect a speaker (4–8 Ω) to the display's speaker socket. Two ways:

- The display's **“Ton” (sound) notification** (needs MQTT): message `gong`, `beep`, `alarm`, `stop` or the name of
  an MP3 file in the SD card's `/sounds` folder.
- The **media player** of the [ESPHome interface](Voice-assistant-and-ESPHome.md): music and announcements.

## Icons

Besides the built-in icons you can upload your own PNGs or use the **HA** button to search Home Assistant's icon
catalogue (English names as after `mdi:`). The browser needs internet access for that. Up to 96 custom icons.

## No data loop

- The display only reports what is attached to its own Zigbee module – never anything that comes from Home Assistant.
- It recognises its own devices in Home Assistant and does not offer them again in the device list.

## Limitations

- Alarm panels that need a code cannot be operated.
- Settings of the display's Zigbee devices can only be changed on the display or in the editor, not from Home
  Assistant.
