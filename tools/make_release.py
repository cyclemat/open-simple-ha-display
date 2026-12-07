#!/usr/bin/env python3
"""Legt die zuletzt gebaute Firmware in release/ ab und schreibt die Manifeste des Web-Flashers (flasher/m/).

  python tools/make_release.py            (nach "pio run" und "pio run -d h2"; was nicht gebaut ist, wird uebersprungen)
  python tools/make_release.py h2         nur das Zigbee-Modul
  python tools/make_release.py display    nur das Display
  python tools/make_release.py drivers    nur die Geraetetreiber neu in release/zigbee-modul-h2.bin einsetzen
                                          (ohne Build des Moduls – fuer den GitHub-Lauf "Zigbee-Geraeteliste")

release/open-simple-ha-display.bin        komplett (Bootloader + Partitionen + Firmware), ab Adresse 0x0 – loescht Einstellungen
release/ota/open-simple-ha-display.bin    nur die Firmware – Update ueber die Weboberflaeche bzw. ab 0x10000
release/ota/bootloader.bin, partitions.bin  fuer "Nur Firmware" im Web-Flasher (Einstellungen bleiben)
release/open-simple-ha-display-en.bin, release/ota/open-simple-ha-display-en.bin   dasselbe mit englischer Oberflaeche
                                          (Umgebung ha-display-p4-en; Bootloader und Partitionen sind gleich)

release/zigbee-modul-h2.bin               Zigbee-Modul ESP32-H2 komplett (Programm + Geraetetreiber), ab 0x0
release/ota/zigbee-modul-h2.bin           nur das Programm des Moduls (0x10000)
release/ota/h2-bootloader.bin, h2-partitions.bin   fuer "Nur Firmware" (0x0 / 0x8000)
release/zb_drivers.bin                    Geraetetreiber des Moduls (0x1F0000) – erzeugt zigbee-h2/tools/z2m_drivers.js, liegt fertig im Repo
"""
import json
import os
import re
import shutil
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENV = "ha-display-p4"
BUILD = os.path.join(ROOT, ".pio", "build", ENV)
REL = os.path.join(ROOT, "release")
NAME = "open-simple-ha-display"
H2_BUILD = os.path.join(ROOT, "h2", ".pio", "build", "zigbee-h2")
H2_NAME = "zigbee-modul-h2"
H2_DRV_OFF = 0x1F0000   # Bereich zbdrv (zigbee-h2/partitions_h2.csv)


def version():
    t = open(os.path.join(ROOT, "src", "soc_version.h"), encoding="utf-8").read()
    m = re.search(r'SOC_VERSION\s+"([^"]+)"', t)
    return m.group(1) if m else "0.0.0"


def h2_version():
    # eigene Versionsnummer der Modul-Firmware (Untermodul zigbee-h2, Repo zigbee-h2-coordinator)
    t = open(os.path.join(ROOT, "zigbee-h2", "include", "zb_link.h"), encoding="utf-8").read()
    m = re.search(r'ZB_H2_FW\s+"([^"]+)"', t)
    return m.group(1) if m else "0.0.0"


def h2():
    need = ["firmware.factory.bin", "firmware.bin", "bootloader.bin", "partitions.bin"]
    for n in need:
        if not os.path.isfile(os.path.join(H2_BUILD, n)):
            print("Zigbee-Modul uebersprungen – nicht gebaut (pio run -d h2)")
            return
    drv = os.path.join(REL, "zb_drivers.bin")
    if not os.path.isfile(drv):
        sys.exit("Fehlt: release/zb_drivers.bin (Geraetetreiber, zigbee-h2/tools/z2m_drivers.js)")
    os.makedirs(os.path.join(REL, "ota"), exist_ok=True)
    shutil.copyfile(os.path.join(H2_BUILD, "firmware.bin"), os.path.join(REL, "ota", H2_NAME + ".bin"))
    shutil.copyfile(os.path.join(H2_BUILD, "bootloader.bin"), os.path.join(REL, "ota", "h2-bootloader.bin"))
    shutil.copyfile(os.path.join(H2_BUILD, "partitions.bin"), os.path.join(REL, "ota", "h2-partitions.bin"))
    fac = open(os.path.join(H2_BUILD, "firmware.factory.bin"), "rb").read()
    if len(fac) > H2_DRV_OFF:
        sys.exit("Programm des Zigbee-Moduls ist zu gross (reicht in den Treiberbereich)")
    with open(os.path.join(REL, H2_NAME + ".bin"), "wb") as f:   # Programm, Luecke mit 0xFF, Treiber
        f.write(fac + b"\xff" * (H2_DRV_OFF - len(fac)) + open(drv, "rb").read())
    ver = h2_version()
    mdir = os.path.join(ROOT, "flasher", "m")
    os.makedirs(mdir, exist_ok=True)
    # "Komplett" fragt, ob vorher alles geloescht werden soll (dann ist auch das Zigbee-Netz weg)
    full = {"name": "open-simple-HA Zigbee-Modul", "version": ver, "new_install_prompt_erase": True,
            "new_install_improv_wait_time": 0,
            "builds": [{"chipFamily": "ESP32-H2", "parts": [{"path": "../../release/%s.bin" % H2_NAME, "offset": 0}]}]}
    upd = {"name": "open-simple-HA Zigbee-Modul", "version": ver, "new_install_prompt_erase": False,
           "new_install_improv_wait_time": 0,
           "builds": [{"chipFamily": "ESP32-H2", "parts": [
               {"path": "../../release/ota/h2-bootloader.bin", "offset": 0},
               {"path": "../../release/ota/h2-partitions.bin", "offset": 0x8000},
               {"path": "../../release/ota/%s.bin" % H2_NAME, "offset": 0x10000},
               {"path": "../../release/zb_drivers.bin", "offset": H2_DRV_OFF}]}]}
    json.dump(full, open(os.path.join(mdir, "h2-komplett.json"), "w", encoding="utf-8"))
    json.dump(upd, open(os.path.join(mdir, "h2-update.json"), "w", encoding="utf-8"))
    when = time.strftime("%Y-%m-%d %H:%M", time.localtime(os.path.getmtime(os.path.join(H2_BUILD, "firmware.bin"))))
    print("Zigbee-Modul %s (%s) in release/ abgelegt, Manifeste in flasher/m/ geschrieben" % (ver, when))


def drivers():
    """Neue release/zb_drivers.bin in das Komplett-Abbild des Moduls einsetzen; das Programm davor bleibt unveraendert."""
    img = os.path.join(REL, H2_NAME + ".bin")
    drv = os.path.join(REL, "zb_drivers.bin")
    for f in (img, drv):
        if not os.path.isfile(f):
            sys.exit("Fehlt: " + os.path.relpath(f, ROOT))
    d = open(drv, "rb").read()
    if d[:4] != b"SOCZ":
        sys.exit("release/zb_drivers.bin ist kein Treiberpaket")
    old = open(img, "rb").read()
    if len(old) < H2_DRV_OFF:
        sys.exit("release/%s.bin ist kuerzer als erwartet" % H2_NAME)
    with open(img, "wb") as f:
        f.write(old[:H2_DRV_OFF] + d)
    print("Geraetetreiber (%d Byte) in release/%s.bin eingesetzt" % (len(d), H2_NAME))


def display_en():
    """Englische Fassung: eigene Firmware-Dateien und Manifeste, Bootloader/Partitionen wie bei der deutschen."""
    build = os.path.join(ROOT, ".pio", "build", ENV + "-en")
    for n in ["firmware.factory.bin", "firmware.bin"]:
        if not os.path.isfile(os.path.join(build, n)):
            print("Display (englisch) uebersprungen – nicht gebaut (pio run -e %s-en)" % ENV)
            return
    name = NAME + "-en"
    os.makedirs(os.path.join(REL, "ota"), exist_ok=True)
    shutil.copyfile(os.path.join(build, "firmware.factory.bin"), os.path.join(REL, name + ".bin"))
    shutil.copyfile(os.path.join(build, "firmware.bin"), os.path.join(REL, "ota", name + ".bin"))
    ver = version()
    mdir = os.path.join(ROOT, "flasher", "m")
    os.makedirs(mdir, exist_ok=True)
    full = {"name": "open-simple-HA Display (English)", "version": ver, "new_install_prompt_erase": True,
            "new_install_improv_wait_time": 0,
            "builds": [{"chipFamily": "ESP32-P4", "parts": [{"path": "../../release/%s.bin" % name, "offset": 0}]}]}
    upd = {"name": "open-simple-HA Display (English)", "version": ver, "new_install_prompt_erase": False,
           "new_install_improv_wait_time": 0,
           "builds": [{"chipFamily": "ESP32-P4", "parts": [
               {"path": "../../release/ota/bootloader.bin", "offset": 0x2000},
               {"path": "../../release/ota/partitions.bin", "offset": 0x8000},
               {"path": "../boot_app0.bin", "offset": 0xE000},
               {"path": "../../release/ota/%s.bin" % name, "offset": 0x10000}]}]}
    json.dump(full, open(os.path.join(mdir, "display-en-komplett.json"), "w", encoding="utf-8"))
    json.dump(upd, open(os.path.join(mdir, "display-en-update.json"), "w", encoding="utf-8"))
    when = time.strftime("%Y-%m-%d %H:%M", time.localtime(os.path.getmtime(os.path.join(build, "firmware.bin"))))
    print("Release %s englisch (%s) in release/ abgelegt, Manifeste in flasher/m/ geschrieben" % (ver, when))


def display():
    need = ["firmware.factory.bin", "firmware.bin", "bootloader.bin", "partitions.bin"]
    for n in need:
        if not os.path.isfile(os.path.join(BUILD, n)):
            print("Display uebersprungen – nicht gebaut (pio run)")
            return
    os.makedirs(os.path.join(REL, "ota"), exist_ok=True)
    shutil.copyfile(os.path.join(BUILD, "firmware.factory.bin"), os.path.join(REL, NAME + ".bin"))
    shutil.copyfile(os.path.join(BUILD, "firmware.bin"), os.path.join(REL, "ota", NAME + ".bin"))
    shutil.copyfile(os.path.join(BUILD, "bootloader.bin"), os.path.join(REL, "ota", "bootloader.bin"))
    shutil.copyfile(os.path.join(BUILD, "partitions.bin"), os.path.join(REL, "ota", "partitions.bin"))
    ver = version()
    when = time.strftime("%Y-%m-%d %H:%M", time.localtime(os.path.getmtime(os.path.join(BUILD, "firmware.bin"))))
    with open(os.path.join(REL, "version.json"), "w", encoding="utf-8") as f:
        json.dump({"version": ver, "built": when}, f)
    with open(os.path.join(REL, "README.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write("# Fertige Firmware – Version %s\n\nGebaut am %s.\n\n" % (ver, when) +
                "- **`%s.bin`** – komplett, per USB ab Adresse `0x0`. **Löscht alle Einstellungen.**\n" % NAME +
                "- **`ota/%s.bin`** – nur die Firmware: Update über die Weboberfläche (Einstellungen → Info) oder per USB ab "
                "`0x10000`. Einstellungen bleiben.\n" % NAME +
                "- **`%s-en.bin`**, **`ota/%s-en.bin`** – dasselbe mit englischer Oberfläche.\n\n" % (NAME, NAME) +
                "Am einfachsten über den Web-Flasher im Ordner `flasher/` (Chrome oder Edge am PC).\n\n---\n\n"
                "# Ready-made firmware – version %s\n\nBuilt on %s.\n\n" % (ver, when) +
                "- **`%s.bin`** – complete image, via USB at address `0x0`. **Erases all settings.**\n" % NAME +
                "- **`ota/%s.bin`** – firmware only: update through the web UI (Settings → Info) or via USB at `0x10000`. "
                "Settings are kept.\n" % NAME +
                "- **`%s-en.bin`**, **`ota/%s-en.bin`** – the same with the English user interface "
                "(the files without `-en` are German).\n" % (NAME, NAME) +
                "\n---\n\n# Zigbee-Modul (ESP32-H2) / Zigbee module\n\n"
                "- **`%s.bin`** – komplett (Programm + Gerätetreiber), über die USB-C-Buchse des Moduls ab `0x0`. "
                "Wird vorher alles gelöscht, ist das Zigbee-Netz weg (Geräte neu anlernen). / complete image "
                "(firmware + device drivers), via the module's own USB-C port at `0x0`.\n" % H2_NAME +
                "- **`ota/%s.bin`** – nur das Programm, ab `0x10000`. / firmware only, at `0x10000`.\n" % H2_NAME +
                "- **`zb_drivers.bin`** – Gerätetreiber, ab `0x1F0000` (aus der Gerätedatenbank von Zigbee2MQTT, "
                "zigbee-herdsman-converters, MIT). / device drivers, at `0x1F0000`.\n")
    mdir = os.path.join(ROOT, "flasher", "m")
    os.makedirs(mdir, exist_ok=True)
    full = {"name": "open-simple-HA Display", "version": ver, "new_install_prompt_erase": True,
            "new_install_improv_wait_time": 0,
            "builds": [{"chipFamily": "ESP32-P4", "parts": [{"path": "../../release/%s.bin" % NAME, "offset": 0}]}]}
    upd = {"name": "open-simple-HA Display", "version": ver, "new_install_prompt_erase": False,
           "new_install_improv_wait_time": 0,
           "builds": [{"chipFamily": "ESP32-P4", "parts": [
               {"path": "../../release/ota/bootloader.bin", "offset": 0x2000},
               {"path": "../../release/ota/partitions.bin", "offset": 0x8000},
               {"path": "../boot_app0.bin", "offset": 0xE000},
               {"path": "../../release/ota/%s.bin" % NAME, "offset": 0x10000}]}]}
    json.dump(full, open(os.path.join(mdir, "display-komplett.json"), "w", encoding="utf-8"))
    json.dump(upd, open(os.path.join(mdir, "display-update.json"), "w", encoding="utf-8"))
    boot = os.path.join(ROOT, ".pio", "packages", "framework-arduinoespressif32", "tools", "partitions", "boot_app0.bin")
    dst = os.path.join(ROOT, "flasher", "boot_app0.bin")
    if os.path.isfile(boot) and not os.path.isfile(dst):
        shutil.copyfile(boot, dst)
    print("Release %s (%s) in release/ abgelegt, Manifeste in flasher/m/ geschrieben" % (ver, when))


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if what == "drivers":
        return drivers()
    if what not in ("all", "display", "h2"):
        sys.exit("Aufruf: python tools/make_release.py [display|h2|drivers]")
    if what in ("all", "display"):
        display()
        display_en()
    if what in ("all", "h2"):
        h2()


if __name__ == "__main__":
    main()
