"""Geraeteliste aus release/zb_drivers.bin lesen und als Wiki-Seiten schreiben.

  python tools/zb_wiki_list.py release/zb_drivers.bin stats
  python tools/zb_wiki_list.py release/zb_drivers.bin wiki <wiki-ordner>

Schreibt die Seiten Zigbee-Liste-*.md neu und fuehrt die Zahlen in Zigbee-Geräteliste.md, Zigbee-device-list.md und
Home.md nach (zwischen den Marken <!--zb:…-->). Die Einstufung ist berechnet, nicht getestet; am Geraet bestaetigte
Modelle stehen in TESTED. Laeuft im GitHub-Lauf "Zigbee-Geraeteliste" (.github/workflows/zigbee-drivers.yml).
"""
import collections
import io
import struct
import sys

NONE = 0xFFFFFFFF
F_TUYA, F_LUMI, F_DYN, F_MULTI = 1, 2, 4, 8
# Werte, die die Modul-Firmware aus Standard-Clustern, IAS-Meldungen und Tasterbefehlen umsetzt (zigbee-h2/src/zb_conv.inc)
STD = {'state', 'brightness', 'color_temp', 'color', 'color_xy', 'color_hs', 'temperature', 'humidity', 'pressure',
       'illuminance', 'occupancy', 'presence', 'contact', 'water_leak', 'smoke', 'gas', 'carbon_monoxide', 'vibration',
       'tamper', 'battery_low', 'alarm', 'battery', 'power', 'voltage', 'current', 'energy', 'position',
       'local_temperature', 'current_heating_setpoint', 'action', 'linkquality'}
# Hauptwerte: mindestens einer davon muss dabei sein, sonst ist das Geraet ohne Tuya-Tabelle nicht nutzbar
MAIN = STD - {'linkquality', 'battery', 'battery_low', 'tamper', 'voltage'}
GROUPS = ['', 'light', 'switch', 'climate', 'cover', 'lock', 'fan', '']


def load(path):
    d = open(path, 'rb').read()
    assert d[:4] == b'SOCZ', 'kein Treiberpaket'
    fmt, _, defs, index_n, index_off, str_off, total, crc, source, created = struct.unpack_from('<HHIIIIIIII', d, 4)

    def s(off):
        if off == NONE:
            return ''
        a = str_off + off
        return d[a:d.index(b'\0', a)].decode('utf-8', 'replace')

    recs = sorted({struct.unpack_from('<III', d, index_off + 12 * i)[2] for i in range(index_n)})
    out = []
    for r in recs:
        vendor, model, desc, n_exp, n_dps, flags, n_fz, fz_off, exp_off, dp_off = struct.unpack_from('<IIIBBBBIII', d, r)
        props, groups = [], set()
        if exp_off != NONE:
            p = exp_off
            for _ in range(n_exp):
                prop, unit, mn, mx, step, typ, access, group, n_values, ep = struct.unpack_from('<IIfffBBBBI', d, p)
                props.append(s(prop))
                if 0 < group < 7:
                    groups.add(GROUPS[group])
                p += 28 + 4 * n_values
        dps_known = dps_all = 0
        if dp_off != NONE:
            p = dp_off
            for _ in range(n_dps):
                dp, kind, n_map, _res, name, factor = struct.unpack_from('<BBBBIf', d, p)
                dps_all += 1
                dps_known += kind != 0
                p += 12 + 8 * n_map
        out.append(dict(vendor=s(vendor), model=s(model), desc=s(desc), props=props, groups=groups, flags=flags,
                        n_dps=n_dps, dps_known=dps_known, dps_all=dps_all))
    return out, s(source)


import re
SUF = re.compile(r'_(l\d+|left|right|center|top|bottom|\d+|ch\d+|relay\d*|usb)$')


def base(q):
    return SUF.sub('', q)


def kind(x):
    """Geraeteart (de, en) aus den Werten, ersatzweise aus der Beschreibung"""
    p, g, d = {base(q) for q in x['props']}, x['groups'], x['desc'].lower()
    if 'light' in g or 'brightness' in p or 'color_temp' in p:
        return 'Licht', 'Light'
    if 'cover' in g or 'position' in p:
        return 'Rollladen', 'Cover'
    if 'climate' in g or 'local_temperature' in p or 'current_heating_setpoint' in p:
        return 'Heizung/Klima', 'Climate'
    if 'lock' in g:
        return 'Schloss', 'Lock'
    if 'fan' in g:
        return 'Lüfter', 'Fan'
    if 'switch' in g or 'state' in p:
        return ('Steckdose/Schalter mit Messung', 'Plug/switch with metering') if p & {'power', 'energy'} else ('Schalter/Steckdose', 'Switch/plug')
    if p & {'occupancy', 'presence'}:
        return 'Bewegung/Präsenz', 'Motion/presence'
    if p & {'contact'}:
        return 'Tür-/Fensterkontakt', 'Door/window contact'
    if p & {'water_leak'}:
        return 'Wassermelder', 'Water leak'
    if p & {'smoke', 'gas', 'carbon_monoxide'}:
        return 'Rauch-/Gasmelder', 'Smoke/gas'
    if p & {'temperature', 'humidity', 'pressure', 'illuminance', 'co2', 'pm25', 'voc', 'soil_moisture'}:
        return 'Sensor', 'Sensor'
    if p & {'power', 'energy', 'current'}:
        return 'Stromzähler', 'Power meter'
    if 'action' in p:
        return 'Taster/Fernbedienung', 'Button/remote'
    if 'vibration' in p:
        return 'Erschütterung', 'Vibration'
    for words, k in (
            (('bulb', 'light', 'lamp', 'led ', 'dimmer', 'spot', 'strip'), ('Licht', 'Light')),
            (('plug', 'socket', 'outlet'), ('Schalter/Steckdose', 'Switch/plug')),
            (('curtain', 'blind', 'shutter', 'cover', 'roller'), ('Rollladen', 'Cover')),
            (('thermostat', 'radiator', 'trv', 'heating'), ('Heizung/Klima', 'Climate')),
            (('motion', 'presence', 'occupancy', 'pir'), ('Bewegung/Präsenz', 'Motion/presence')),
            (('remote', 'button', 'knob', 'scene'), ('Taster/Fernbedienung', 'Button/remote')),
            (('sensor', 'detector', 'meter'), ('Sensor', 'Sensor')),
            (('switch', 'relay'), ('Schalter/Steckdose', 'Switch/plug'))):
        if any(w in d for w in words):
            return k
    return 'Sonstiges', 'Other'


# Hauptfunktionen, die die Modul-Firmware (noch) nicht umsetzt
HARD = {'system_mode', 'occupied_heating_setpoint', 'occupied_cooling_setpoint', 'running_state', 'lock_state',
        'fan_mode', 'fan_state', 'pin_code', 'warning', 'co2', 'pm25', 'voc', 'soil_moisture', 'formaldehyd', 'tilt'}


def status(x):
    """A = sollte funktionieren, B = Grundfunktionen, C = fraglich"""
    ps = {base(q) for q in x['props'] if q}
    k = kind(x)[1]
    if x['flags'] & F_TUYA and x['n_dps']:
        return 'A' if x['dps_known'] * 2 >= x['dps_all'] else 'B'
    if k in ('Lock', 'Fan'):
        return 'C'
    if x['flags'] & F_LUMI:
        return 'B' if (ps & MAIN or not ps) else 'C'
    if not ps:
        return 'B' if (x['flags'] & F_DYN and k != 'Other') else 'C'
    if not ps & MAIN:
        return 'C'
    return 'B' if ps & HARD else 'A'


TESTED = {('Tuya', 'TS011F_plug_1'), ('Moes', 'ERS-10TZBVB-AA')}   # am Geraet gesehen


def main():
    devs, source = load(sys.argv[1])
    for x in devs:
        x['st'] = 'T' if (x['vendor'], x['model']) in TESTED else status(x)
        x['kind'] = kind(x)
    if sys.argv[2] == 'stats':
        print(source, len(devs), 'Geraete')
        print(collections.Counter(x['st'] for x in devs))
        print(collections.Counter(x['kind'][0] for x in devs).most_common())
        print(collections.Counter(x['vendor'] for x in devs).most_common(25))
        print(len({x['vendor'] for x in devs}), 'Hersteller')
        unk = collections.Counter(q for x in devs if x['st'] != 'A' and not x['flags'] & F_TUYA for q in set(x['props']) - STD)
        print(unk.most_common(40))
        for m in ('TS011F_plug_1', 'ERS-10TZBVB-AA'):
            print([(x['vendor'], x['model'], x['st'], x['kind'][0], x['props'][:8]) for x in devs if x['model'] == m])
        return
    out = sys.argv[3]
    devs.sort(key=lambda x: (x['vendor'].lower(), x['model'].lower()))
    SYM = {'T': '⭐', 'A': '✅', 'B': '🟡', 'C': '❔'}
    # Seiten nach Anfangsbuchstabe des Herstellers, grosse Hersteller bekommen eigene Seiten
    by = collections.OrderedDict()
    for x in devs:
        c = x['vendor'][:1].upper()
        c = c if 'A' <= c <= 'Z' else '0-9'
        by.setdefault(c, []).append(x)
    pages, cur, n = [], [], 0
    for c, lst in by.items():
        if cur and n + len(lst) > 420:
            pages.append(cur)
            cur, n = [], 0
        cur.append(c)
        n += len(lst)
        if n > 420:
            pages.append(cur)
            cur, n = [], 0
    if cur:
        pages.append(cur)

    def pname(p):
        return 'Zigbee-Liste-' + (p[0] if len(p) == 1 else p[0] + '-' + p[-1])

    def esc(t):
        return t.replace('|', '\\|').replace('\n', ' ').replace('<', '&lt;').strip()

    import glob
    import os
    for old in glob.glob(out + '/Zigbee-Liste-*.md'):
        os.remove(old)
    nav = ' · '.join('[%s](%s)' % (pname(p)[13:].replace('-', '–'), pname(p)) for p in pages)
    cnt = collections.Counter(x['st'] for x in devs)
    for p in pages:
        rows = [x for c in p for x in by[c]]
        vend = collections.OrderedDict()
        for x in rows:
            vend.setdefault(x['vendor'], []).append(x)
        t = ['[🇩🇪 Übersicht](Zigbee-Geräteliste) · [🇬🇧 Overview](Zigbee-device-list)', '',
             '# Zigbee: %s' % pname(p)[13:].replace('-', '–'), '', nav, '',
             '⭐ getestet / tested · ✅ sollte funktionieren / should work · 🟡 Grundfunktionen / basic functions · '
             '❔ fraglich / uncertain – '
             'aus der Gerätedatenbank abgeleitet, **nicht einzeln getestet** / derived from the device database, '
             '**not tested individually**.', '']
        for v, lst in vend.items():
            t += ['## %s' % esc(v), '', '| Modell / Model | Beschreibung / Description | Art / Type | |', '|---|---|---|---|']
            for x in lst:
                t.append('| `%s` | %s | %s / %s | %s |' % (esc(x['model']), esc(x['desc']), x['kind'][0], x['kind'][1], SYM[x['st']]))
            t.append('')
        io.open('%s/%s.md' % (out, pname(p)), 'w', encoding='utf-8', newline='\n').write('\n'.join(t))
        print(pname(p), len(rows), sum(len(l) for l in t) // 1024, 'KB')
    # Uebersichtsseiten und Startseite: Zahlen zwischen den Marken <!--zb:name-->…<!--/zb:name--> ersetzen
    kinds = collections.Counter(x['kind'] for x in devs).most_common()
    vendors = collections.Counter(x['vendor'] for x in devs).most_common(20)
    nv = len({x['vendor'] for x in devs})
    ver = source.split(' ')[-1]
    navs = ' ·\n'.join('[%s](%s)' % (pname(p)[13:].replace('-', '–'), pname(p)) for p in pages)
    vline = ' · '.join('%s (%d)' % (esc(v), c) for v, c in vendors)
    main_kinds = [(k, c) for k, c in kinds if c >= 40]
    rest = sum(c for k, c in kinds if c < 40)
    rest_de = ', '.join(k[0] for k, c in kinds if c < 40)
    rest_en = ', '.join(k[1] for k, c in kinds if c < 40)
    for page, de in (('Zigbee-Geräteliste', True), ('Zigbee-device-list', False)):
        blocks = {
            'head': ('**%d Geräte von %d Herstellern**' if de else '**%d devices from %d manufacturers**') % (len(devs), nv),
            'ver': ver,
            'nav': navs,
            'status': '\n'.join([
                '| Zeichen | Bedeutung | Anzahl |' if de else '| Symbol | Meaning | Count |', '|---|---|---|',
                ('| ⭐ | **getestet** – läuft am echten Gerät | %d |' if de else
                 '| ⭐ | **tested** – works on real hardware | %d |') % cnt['T'],
                ('| ✅ | **sollte funktionieren** – das Gerät wird erkannt, seine Hauptfunktion kann die Firmware umsetzen | %d |' if de else
                 '| ✅ | **should work** – the device is recognised and the firmware can handle its main function | %d |') % cnt['A'],
                ('| 🟡 | **Grundfunktionen** – wird erkannt, aber ein Teil fehlt wahrscheinlich (siehe unten) | %d |' if de else
                 '| 🟡 | **basic functions** – recognised, but part of it is probably missing (see below) | %d |') % cnt['B'],
                ('| ❔ | **fraglich** – wird erkannt, die Hauptfunktion ist aber (noch) nicht umgesetzt | %d |' if de else
                 '| ❔ | **uncertain** – recognised, but the main function is not implemented (yet) | %d |') % cnt['C']]),
            'kinds': '\n'.join(['| Art | Anzahl |' if de else '| Type | Count |', '|---|---|'] +
                               ['| %s | %d |' % (k[0 if de else 1], c) for k, c in main_kinds] +
                               (['| %s | %d |' % (rest_de if de else rest_en, rest)] if rest else [])),
            'vendors': vline,
        }
        fill('%s/%s.md' % (out, page), blocks)
    fill(out + '/Home.md', {'n': str(len(devs))})
    print(len(devs), 'Geraete,', nv, 'Hersteller,', dict(cnt))
    if len(devs) < 3000:
        sys.exit('Zu wenige Geraete – Treiberdatei pruefen')


def fill(path, blocks):
    t = io.open(path, encoding='utf-8', newline='').read().replace('\r\n', '\n')
    for name, text in blocks.items():
        pat = re.compile(r'(<!--zb:%s-->)(.*?)(<!--/zb:%s-->)' % (name, name), re.S)
        if not pat.search(t):
            sys.exit('Marke zb:%s fehlt in %s' % (name, path))
        nl = '\n' if '\n' in text else ''
        t = pat.sub(lambda m: m.group(1) + nl + text + nl + m.group(3), t)
    io.open(path, 'w', encoding='utf-8', newline='\n').write(t)


main()
