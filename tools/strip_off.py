#!/usr/bin/env python3
"""Loest Praeprozessor-Bloecke fest ausgeschalteter Build-Schalter im Quelltext auf (einmaliges Aufraeumen).

  python tools/strip_off.py WITH_BMS WITH_HYMER ...      # diese Schalter gelten als 0
  python tools/strip_off.py --dry WITH_BMS               # nur zaehlen
  python tools/strip_off.py HA_DISPLAY=1 UI_ROUND        # fest eingeschaltete Schalter mit =1

Bearbeitet src/ (ohne third_party, generated, fonts, zb_h2, i18n). Aus "#if WITH_BMS ... #else ... #endif" bleibt nur
der #else-Teil; Ausdruecke mit anderen (unbekannten) Schaltern bleiben stehen. #ifdef/#ifndef werden nicht angefasst.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src")
SKIP = {"third_party", "generated", "fonts", "zb_h2", "i18n"}
TOK = re.compile(r"\s*(defined\s*\(\s*\w+\s*\)|defined\s+\w+|\w+|\|\||&&|!|\(|\)|.)")


class Unknown(Exception):
    pass


def evaluate(expr, zero):
    """True/False, wenn der Ausdruck allein durch die 0-Schalter feststeht, sonst None."""
    expr = re.sub(r"/\*.*?\*/|//.*$", "", expr).strip()
    toks = [t for t in TOK.findall(expr) if t.strip()]
    pos = [0]

    def peek():
        return toks[pos[0]] if pos[0] < len(toks) else None

    def take():
        pos[0] += 1
        return toks[pos[0] - 1]

    def prim():
        t = take() if peek() is not None else None
        if t == "!":
            v = prim()
            return None if v is None else not v
        if t == "(":
            v = p_or()
            if take() != ")":
                raise Unknown()
            return v
        if t is None:
            raise Unknown()
        if t.startswith("defined"):
            return None
        if re.fullmatch(r"\d+", t):
            return int(t) != 0
        if re.fullmatch(r"\w+", t):
            return zero[t] if t in zero else None
        raise Unknown()   # Vergleich, Rechnung …: nicht anfassen

    def p_and():
        v = prim()
        while peek() == "&&":
            take()
            w = prim()
            v = False if (v is False or w is False) else (True if (v is True and w is True) else None)
        return v

    def p_or():
        v = p_and()
        while peek() == "||":
            take()
            w = p_and()
            v = True if (v is True or w is True) else (False if (v is False and w is False) else None)
        return v

    try:
        v = p_or()
        if peek() is not None:
            return None
        return v
    except (Unknown, IndexError):
        return None


DIR = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")


def strip(text, zero):
    out = []
    # je offener Gruppe: emitted (ein #if steht in der Ausgabe), done (ein sicher wahrer Zweig kam schon),
    # live (aktueller Zweig wird ausgegeben), parent (umgebender Zweig wird ausgegeben)
    stack = []
    changed = 0
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        full = line
        while full.rstrip().endswith("\\") and i + 1 < len(lines):   # Fortsetzungszeilen
            i += 1
            full += "\n" + lines[i]
        i += 1
        live = all(g["live"] for g in stack)
        m = DIR.match(full)
        if not m:
            if live:
                out.append(full)
            continue
        kind, rest = m.group(1), m.group(2)
        if kind in ("if", "ifdef", "ifndef"):
            v = evaluate(rest, zero) if kind == "if" else None
            g = {"parent": live, "emitted": False, "done": False, "live": False}
            stack.append(g)
            if not live:
                g["live"] = False
                g["done"] = True   # im toten Bereich: nichts ausgeben
                g["dead"] = True
            elif v is None:
                out.append(full)
                g["emitted"] = True
                g["live"] = True
            else:
                changed += 1
                g["live"] = v
                g["done"] = v
        elif kind in ("elif", "else"):
            g = stack[-1]
            if g.get("dead"):
                continue
            if g["done"]:
                g["live"] = False
                continue
            v = True if kind == "else" else evaluate(rest, zero)
            if v is None:
                out.append(full if g["emitted"] else re.sub(r"#(\s*)elif", r"#\1if", full, 1))
                g["emitted"] = True
                g["live"] = True
            elif v:
                if g["emitted"]:
                    out.append(re.sub(r"#(\s*)elif\b.*", r"#\1else", full) if kind == "elif" else full)
                g["live"] = True
                g["done"] = True
            else:
                g["live"] = False
        else:   # endif
            g = stack.pop()
            if g["emitted"] and not g.get("dead"):
                out.append(full)
    return "\n".join(out), changed


def main():
    dry = "--dry" in sys.argv
    zero = {}
    for a in sys.argv[1:]:
        if not a.startswith("--"):
            name, _, val = a.partition("=")
            zero[name] = val not in ("", "0")   # NAME oder NAME=0 -> aus, NAME=1 -> an
    total = 0
    for base, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in SKIP]
        for fn in sorted(files):
            if not fn.endswith((".cpp", ".h", ".c", ".inc")):
                continue
            path = os.path.join(base, fn)
            text = open(path, encoding="utf-8", newline="").read()
            new, n = strip(text.replace("\r\n", "\n"), zero)
            if n:
                total += n
                print("%4d  %s  (%d -> %d Zeilen)" % (n, os.path.relpath(path, ROOT), text.count("\n"), new.count("\n")))
                if not dry:
                    open(path, "w", encoding="utf-8", newline="\n").write(new)
    print("%d Bloecke aufgeloest" % total)


if __name__ == "__main__":
    main()
