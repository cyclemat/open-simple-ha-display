#!/usr/bin/env python3
"""Legt die zuletzt gebaute Firmware in release/ ab und schreibt die Manifeste des Web-Flashers (flasher/m/).

  python tools/make_release.py            (nach "pio run")

release/open-simple-ha-display.bin        komplett (Bootloader + Partitionen + Firmware), ab Adresse 0x0 – loescht Einstellungen
release/ota/open-simple-ha-display.bin    nur die Firmware – Update ueber die Weboberflaeche bzw. ab 0x10000
release/ota/bootloader.bin, partitions.bin  fuer "Nur Firmware" im Web-Flasher (Einstellungen bleiben)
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


def version():
    t = open(os.path.join(ROOT, "src", "soc_version.h"), encoding="utf-8").read()
    m = re.search(r'SOC_VERSION\s+"([^"]+)"', t)
    return m.group(1) if m else "0.0.0"


def main():
    need = ["firmware.factory.bin", "firmware.bin", "bootloader.bin", "partitions.bin"]
    for n in need:
        if not os.path.isfile(os.path.join(BUILD, n)):
            sys.exit("Fehlt: %s – zuerst bauen (pio run)" % os.path.join(BUILD, n))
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
                "`0x10000`. Einstellungen bleiben.\n\n" % NAME +
                "Am einfachsten über den Web-Flasher im Ordner `flasher/` (Chrome oder Edge am PC).\n\n---\n\n"
                "# Ready-made firmware – version %s\n\nBuilt on %s.\n\n" % (ver, when) +
                "- **`%s.bin`** – complete image, via USB at address `0x0`. **Erases all settings.**\n" % NAME +
                "- **`ota/%s.bin`** – firmware only: update through the web UI (Settings → Info) or via USB at `0x10000`. "
                "Settings are kept.\n" % NAME)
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


if __name__ == "__main__":
    main()
