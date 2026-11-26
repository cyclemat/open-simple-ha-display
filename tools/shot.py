#!/usr/bin/env python3
"""Bildschirmfoto des HA Display ueber die serielle Schnittstelle holen (Befehl "shot", halbe Aufloesung) -> PNG.

Aufruf:  python tools/shot.py COM15 [datei.png] [full]     (full = volle Aufloesung 1024x600, dauert ~2 min)
Braucht pyserial (steckt in PlatformIO: ~/.platformio/penv/Scripts/python.exe tools/shot.py COM15).
Der Anschluss wird ohne DTR/RTS geoeffnet, das Panel startet dabei nicht neu.
"""
import struct
import sys
import time
import zlib

import serial


def png(path, w, h, rgb):
    def chunk(tag, data):
        c = struct.pack(">I", len(data)) + tag + data
        return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)
    raw = b"".join(b"\x00" + bytes(rgb[y * w * 3:(y + 1) * w * 3]) for y in range(h))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)) +
                chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def main():
    port = sys.argv[1] if len(sys.argv) > 1 else "COM15"
    out = sys.argv[2] if len(sys.argv) > 2 else time.strftime("screenshot_%Y%m%d_%H%M%S.png")
    s = serial.Serial()
    s.port = port
    s.baudrate = 115200
    s.timeout = 5
    s.dtr = False
    s.rts = False
    s.open()
    s.reset_input_buffer()
    s.write(b"\nshotfull\n" if len(sys.argv) > 3 and sys.argv[3] == "full" else b"\nshot\n")
    s.flush()
    head = b""
    t0 = time.time()
    while b"SOCSHOT " not in head:
        b = s.read(1)
        if not b:
            if time.time() - t0 > 10:
                sys.exit("Keine Antwort vom Panel")
            continue
        head = (head + b)[-64:]
    line = s.read_until(b"\n")[:-1]
    w, h, _fmt = line.decode().split()
    w, h = int(w), int(h)
    n = w * h * 2
    data = bytearray()
    while len(data) < n:
        chunk = s.read(min(8192, n - len(data)))
        if not chunk:
            sys.exit("Abgebrochen nach %d von %d Bytes" % (len(data), n))
        data += chunk
    s.close()
    rgb = bytearray(w * h * 3)
    for i in range(w * h):
        v = data[2 * i] | (data[2 * i + 1] << 8)
        r, g, b = (v >> 11) & 0x1F, (v >> 5) & 0x3F, v & 0x1F
        rgb[3 * i] = (r << 3) | (r >> 2)
        rgb[3 * i + 1] = (g << 2) | (g >> 4)
        rgb[3 * i + 2] = (b << 3) | (b >> 2)
    png(out, w, h, rgb)
    print("Gespeichert: %s (%dx%d, %.0f s)" % (out, w, h, time.time() - t0))


if __name__ == "__main__":
    main()
