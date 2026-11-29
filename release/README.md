# Fertige Firmware – Version 0.1.0

Gebaut am 2026-11-29 00:27.

- **`open-simple-ha-display.bin`** – komplett, per USB ab Adresse `0x0`. **Löscht alle Einstellungen.**
- **`ota/open-simple-ha-display.bin`** – nur die Firmware: Update über die Weboberfläche (Einstellungen → Info) oder per USB ab `0x10000`. Einstellungen bleiben.
- **`open-simple-ha-display-en.bin`**, **`ota/open-simple-ha-display-en.bin`** – dasselbe mit englischer Oberfläche.

Am einfachsten über den Web-Flasher im Ordner `flasher/` (Chrome oder Edge am PC).

---

# Ready-made firmware – version 0.1.0

Built on 2026-11-29 00:27.

- **`open-simple-ha-display.bin`** – complete image, via USB at address `0x0`. **Erases all settings.**
- **`ota/open-simple-ha-display.bin`** – firmware only: update through the web UI (Settings → Info) or via USB at `0x10000`. Settings are kept.
- **`open-simple-ha-display-en.bin`**, **`ota/open-simple-ha-display-en.bin`** – the same with the English user interface (the files without `-en` are German).

---

# Zigbee-Modul (ESP32-H2) / Zigbee module

- **`zigbee-modul-h2.bin`** – komplett (Programm + Gerätetreiber), über die USB-C-Buchse des Moduls ab `0x0`. Wird vorher alles gelöscht, ist das Zigbee-Netz weg (Geräte neu anlernen). / complete image (firmware + device drivers), via the module's own USB-C port at `0x0`.
- **`ota/zigbee-modul-h2.bin`** – nur das Programm, ab `0x10000`. / firmware only, at `0x10000`.
- **`zb_drivers.bin`** – Gerätetreiber, ab `0x1F0000` (aus der Gerätedatenbank von Zigbee2MQTT, zigbee-herdsman-converters, MIT). / device drivers, at `0x1F0000`.
