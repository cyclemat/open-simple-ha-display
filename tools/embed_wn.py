# PlatformIO-Pre-Script: bettet die Aufweckwort-Modelle (WakeNet 9) als C-Array in src/generated/wn_model.h ein.
#   - "Hi ESP" kommt aus der Modelldatei, die das Arduino-Framework fuer den ESP32-P4 mitbringt
#     (esp_sr/srmodels.bin, 3,3 MB mit Sprachbefehls-Modell – davon nur das eine Aufweckwort, ~290 KB)
#   - weitere Woerter liegen in assets/wakenet/<modell>/ (aus github.com/espressif/esp-sr, model/wakenet_model,
#     Lizenz assets/wakenet/LICENSE: nur fuer Espressif-Chips). Ordner hinzufuegen = Wort steht zur Auswahl.
# So braucht die Firmware keinen eigenen Modell-Speicherbereich (die Speicheraufteilung bleibt, wie sie ist);
# geladen wird mit srmodel_load(), ausgewaehlt in den Einstellungen des Sprachassistenten.
#
# Aufbau der Modelldatei (little endian): int32 Anzahl; je Modell: Name[32], int32 Dateien; je Datei: Name[32],
# int32 Anfang (ab Dateibeginn), int32 Laenge; danach die Daten.
import os
import struct

try:
    Import("env")  # noqa: F821  (nur innerhalb von PlatformIO vorhanden)
    root = os.path.dirname(env.subst("$PROJECT_SRC_DIR"))  # noqa: F821
    libs = env.PioPlatform().get_package_dir("framework-arduinoespressif32-libs")  # noqa: F821
except NameError:
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    libs = os.path.join(root, ".pio", "packages", "framework-arduinoespressif32-libs")

WANT = "wn9_"   # nur WakeNet 9 (voice.cpp spricht esp_sr_wakenet9_quantized direkt an)
src = os.path.join(libs or "", "esp32p4", "esp_sr", "srmodels.bin")
extra = os.path.join(root, "assets", "wakenet")
dst = os.path.join(root, "src", "generated", "wn_model.h")
head = ("// Automatisch erzeugt von tools/embed_wn.py aus esp_sr/srmodels.bin des Arduino-Frameworks und assets/wakenet\n"
        "// (Espressif esp-sr) – nicht bearbeiten.\n#pragma once\n#include <stdint.h>\n#include <stddef.h>\n\n")
NAMES = {"wn9_hiesp": "Hi ESP"}


def word_of(name, files):
    """Lesbares Wort: aus _MODEL_INFO_ ("wakenet9l_tts1h8_Jarvis_3_0.627_0.632" -> "Jarvis")."""
    if name in NAMES:
        return NAMES[name]
    for f, data in files:
        if f == b"_MODEL_INFO_":
            rows = [r.strip() for r in data.decode("utf-8", "replace").splitlines() if r.strip() and not r.startswith("#")]
            parts = rows[-1].split("_") if rows else []
            if len(parts) >= 3 and parts[2]:
                return parts[2].replace(",", " ")
    return name[len(WANT):].split("_")[0].capitalize()


models = []   # (Name, [(Dateiname, Daten)])
if os.path.isfile(src):
    d = open(src, "rb").read()
    n = struct.unpack_from("<i", d, 0)[0]
    off = 4
    for _ in range(n):
        mname = d[off:off + 32].split(b"\0")[0].decode()
        fn = struct.unpack_from("<i", d, off + 32)[0]
        off += 36
        files = []
        for _ in range(fn):
            f = d[off:off + 32].split(b"\0")[0]
            st, ln = struct.unpack_from("<ii", d, off + 32)
            off += 40
            files.append((f, d[st:st + ln]))
        if mname.startswith(WANT):
            models.append((mname, files))
            break   # aus dem Framework nur das eine
if os.path.isdir(extra):
    for mname in sorted(os.listdir(extra)):
        p = os.path.join(extra, mname)
        if not os.path.isdir(p) or not mname.startswith(WANT) or len(mname) > 31 or any(m[0] == mname for m in models):
            continue
        files = [(f.encode(), open(os.path.join(p, f), "rb").read()) for f in sorted(os.listdir(p))
                 if os.path.isfile(os.path.join(p, f))]
        if any(f == b"wn9_data" for f, _ in files) and any(f == b"wn9_index" for f, _ in files):
            models.append((mname, files))

out = head + "#define WN_MODEL_LEN 0\n#define WN_WORD_N 0\n"
if models:
    hdr_len = 4 + sum(36 + 40 * len(files) for _, files in models)
    blob = struct.pack("<i", len(models))
    pos = hdr_len
    for mname, files in models:
        blob += mname.encode().ljust(32, b"\0") + struct.pack("<i", len(files))
        for f, data in files:
            blob += f.ljust(32, b"\0") + struct.pack("<ii", pos, len(data))
            pos += len(data)
    for mname, files in models:
        for f, data in files:
            blob += data
    words = [(m, word_of(m, files)) for m, files in models]
    rows = [", ".join("0x%02x" % b for b in blob[i:i + 24]) for i in range(0, len(blob), 24)]
    out = (head + "#define WN_MODEL_LEN %d\n#define WN_WORD_N %d\n" % (len(blob), len(words)) +
           "// Modellname (srmodel_load) und gesprochenes Wort; das erste ist die Vorgabe\n"
           "static const struct { const char *id; const char *word; } WN_WORDS[] = {\n" +
           "".join('    {"%s", "%s"},\n' % w for w in words) + "};\n" +
           "alignas(16) static const uint8_t WN_MODEL[] = {\n    " + ",\n    ".join(rows) + "\n};\n")
    print("Aufweckwort-Modelle eingebettet: %s, %d Bytes" % (", ".join(w[1] for w in words), len(blob)))
else:
    print("WARNUNG: kein Aufweckwort-Modell gefunden (%s) – Sprachassistent ohne Aufweckwort" % src)
os.makedirs(os.path.dirname(dst), exist_ok=True)
old = open(dst, encoding="utf-8", errors="replace").read() if os.path.exists(dst) else ""
if old != out:
    with open(dst, "w", encoding="utf-8") as f:
        f.write(out)
