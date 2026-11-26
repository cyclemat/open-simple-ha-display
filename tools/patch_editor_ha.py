# Einmalig ausgefuehrt (2026-11-26): baut den Web-Editor von Simple Open Camper zum Editor des HA Display um.
# Wendet dieselben Ersetzungen auf web/editor.src.html und web/editor.html an (in editor.html sind nur Schriften und
# Symbole zusaetzlich eingebettet). Bleibt als Nachweis im Projekt; ein zweiter Lauf bricht ab (Anker fehlen dann).
import io
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

EDITS = []


def rep(a, b, expect=1):
    EDITS.append((a, b, expect))


# ---------------------------------------------------------------- Name
rep('<title>Simple Open Camper – Editor</title>', '<title>HA Display – Editor</title>')
rep('<span class="brand-mark" aria-hidden="true"></span>Simple Open Camper</div>',
    '<span class="brand-mark" aria-hidden="true"></span>HA Display</div>')
rep("document.title = 'Simple Open Camper – Live';", "document.title = 'HA Display – Live';")

# ---------------------------------------------------------------- Schluessel und Kacheln
rep("const isSioKey = k => k.startsWith('satio:');",
    "// Home Assistant: 'ha:<entity_id>'. Licht/Schalter sehen aus wie Zigbee-Geraete, alles andere bekommt eine Wert-Kachel\n"
    "const HA_CTL = /^ha:(light|switch|input_boolean|siren)\\./;\n"
    "const isHaKey = k => String(k || '').startsWith('ha:');\n"
    "const isHaSioKey = k => isHaKey(k) && !HA_CTL.test(k);\n"
    "const isSioKey = k => k.startsWith('satio:') || isHaSioKey(k);")
rep("const SIO_ICON = {tank: 'bath', temp: 'thermo', analog: 'info', tilt: 'house', input: 'door', switch: 'plug'};",
    "const SIO_ICON = {tank: 'bath', temp: 'thermo', analog: 'info', tilt: 'house', input: 'door', switch: 'plug', ha: 'info'};")
rep("const SIO_KIND = {tank: 'Tank', temp: 'Temperatur', analog: 'Analogsensor', tilt: 'Neigung', input: 'Eingang', switch: 'Schalter'};",
    "const SIO_KIND = {tank: 'Tank', temp: 'Temperatur', analog: 'Analogsensor', tilt: 'Neigung', input: 'Eingang', switch: 'Schalter', ha: 'Home Assistant'};")
rep("    case 'switch': r.value = T(st.on ? 'An' : 'Aus'); r.accent = st.on ? '#F3A43B' : '#9AA5B1'; if (!r.sub) r.sub = T('Tippen zum Schalten'); break;",
    "    case 'switch': r.value = T(st.on ? 'An' : 'Aus'); r.accent = st.on ? '#F3A43B' : '#9AA5B1'; if (!r.sub) r.sub = T('Tippen zum Schalten'); break;\n"
    "    case 'ha': r.value = st.value == null ? '–' : st.value; r.sub = st.sub || ''; r.accent = st.accent || [0x9A, 0xA5, 0xB1]; r.fill = st.fill == null ? null : st.fill; break;")
rep("  if (sio && small && d && d.sio === 'switch') v.sub = '';\n"
    "  const name = d ? labelOf(d) : (S.layout.names[t.key] || (sio ? T('Sensor') : 'Victron'));",
    "  if (sio && small && d && d.sio === 'switch') v.sub = '';\n"
    "  if (!d && isHaKey(t.key)) { v.accent = [0x9A, 0xA5, 0xB1]; v.sub = T(S.haErr ? 'Home Assistant nicht verbunden' : 'nicht in Home Assistant'); }\n"
    "  if (d && d.sio === 'ha') v.stale = d.online === false;\n"
    "  const name = d ? labelOf(d) : (S.layout.names[t.key] || (isHaKey(t.key) ? t.key.slice(3) : sio ? T('Sensor') : 'Victron'));")
rep("const autoIcon = d => d && d.kind === 'satio' ? (SIO_ICON[d.sio] || 'info')",
    "const autoIcon = d => d && d.kind === 'satio' ? (d.haicon || SIO_ICON[d.sio] || 'info')")
rep("const fromZ2m = k => !/^(zb|shelly|shb|wled):/.test(String(k || ''));",
    "const fromZ2m = k => !/^(zb|shelly|shb|wled|ha):/.test(String(k || ''));")

# ---------------------------------------------------------------- Geraeteliste: lokale Geraete + Home Assistant
rep("""function setDevices(list) {
  S.devices = list || [];
  S.dev = new Map(S.devices.map(d => [d.key, d]));
}""", """function setDevices(list) {
  S.localDevs = list || [];
  S.devices = S.localDevs.concat(S.haDevs || []);
  S.dev = new Map(S.devices.map(d => [d.key, d]));
}
// ---- Home Assistant: alle Entitaeten fuer die Geraeteliste. Das Panel reicht /api/states von HA durch (/api/hass/states);
// es selbst abonniert nur, was als Kachel auf dem Display liegt.
const HA_DOM = {light: 'Licht', switch: 'Schalter', sensor: 'Sensor', binary_sensor: 'Melder', climate: 'Klima', cover: 'Rollladen/Tor',
  lock: 'Schloss', media_player: 'Media Player', scene: 'Szene', script: 'Skript', button: 'Taster', input_button: 'Taster',
  automation: 'Automation', fan: 'Lüfter', humidifier: 'Luftbefeuchter', vacuum: 'Staubsauger', camera: 'Kamera', person: 'Person',
  device_tracker: 'Tracker', weather: 'Wetter', alarm_control_panel: 'Alarmanlage', number: 'Zahl', input_number: 'Zahl',
  select: 'Auswahl', input_select: 'Auswahl', input_boolean: 'Schalter (Helfer)', siren: 'Sirene', sun: 'Sonne', update: 'Update',
  timer: 'Timer', counter: 'Zähler', valve: 'Ventil', water_heater: 'Warmwasser', lawn_mower: 'Mähroboter', input_text: 'Text',
  text: 'Text', input_datetime: 'Datum/Zeit'};
const HA_SKIP = /^(zone|conversation|tts|stt|event|persistent_notification|image|todo|calendar|assist_satellite|wake_word|ai_task|notify|tag|remote|image_processing)\\./;
function haValue(dom, st, a) {
  const G = [0x9A, 0xA5, 0xB1], AM = [0xF3, 0xA4, 0x3B], BL = [0x3C, 0x8D, 0xFF], RD = [0xFF, 0x6A, 0x5C], GR = [0x5B, 0xD3, 0x8A];
  const dc = a.device_class || '', u = a.unit_of_measurement || '';
  const num = (s, unit) => {
    const x = Number(s);
    if (s === '' || s == null || !isFinite(x)) return null;
    const ab = Math.abs(x), dec = Math.min((String(s).split('.')[1] || '').length, ab >= 1000 ? 0 : ab >= 100 ? 1 : 2);
    return x.toFixed(dec).replace('.', ',') + (unit ? '\\u202F' + unit : '');
  };
  const word = s => T(s === 'on' ? 'An' : s === 'off' ? 'Aus' : s === 'unavailable' ? 'nicht erreichbar' : s === 'unknown' || s == null ? '–' : s);
  const r = {value: word(st), sub: '', accent: G, fill: null, icon: 'info'};
  const on = st === 'on';
  const pick = (map, def) => map[dc] || def;
  switch (dom) {
    case 'sensor': case 'number': case 'input_number': case 'counter': {
      r.icon = pick({temperature: 'thermo', humidity: 'drop', moisture: 'drop', battery: 'battery', power: 'lightning', energy: 'lightning',
        current: 'lightning', voltage: 'lightning', illuminance: 'sun', carbon_dioxide: 'wind', pressure: 'wind', atmospheric_pressure: 'wind',
        wind_speed: 'wind', timestamp: 'clock', duration: 'clock', signal_strength: 'wifi', gas: 'flame'}, u === '°C' ? 'thermo' : 'info');
      const n = num(st, u);
      if (n != null) {
        r.value = n; r.accent = dc === 'temperature' ? AM : BL;
        if (dc === 'battery' && u === '%') { r.fill = Math.max(0, Math.min(100, Math.round(Number(st)))); r.accent = r.fill < 15 ? RD : GR; }
      }
      break;
    }
    case 'binary_sensor': {
      const alarm = ['smoke', 'gas', 'carbon_monoxide', 'problem', 'safety', 'tamper', 'moisture', 'battery', 'heat', 'cold'].includes(dc);
      r.icon = pick({door: 'door', window: 'door', opening: 'door', garage_door: 'garage', lock: 'door', motion: 'eye', occupancy: 'eye',
        presence: 'eye', moisture: 'drop', battery: 'battery', connectivity: 'wifi'}, alarm ? 'warning' : 'info');
      if (st === 'on' || st === 'off') r.value = T(['door', 'window', 'opening', 'garage_door'].includes(dc) ? (on ? 'offen' : 'zu')
        : ['motion', 'occupancy', 'presence', 'moving', 'vibration', 'sound'].includes(dc) ? (on ? 'erkannt' : 'ruhig')
        : dc === 'moisture' ? (on ? 'nass' : 'trocken') : dc === 'battery' ? (on ? 'schwach' : 'OK')
        : alarm ? (on ? 'Alarm' : 'OK') : dc === 'connectivity' ? (on ? 'verbunden' : 'getrennt') : (on ? 'An' : 'Aus'));
      r.accent = on ? (alarm ? RD : AM) : G;
      break;
    }
    case 'climate': case 'water_heater': {
      r.icon = 'thermo';
      const tu = a.temperature_unit || '°C';
      if (a.current_temperature != null) r.value = Number(a.current_temperature).toFixed(1).replace('.', ',') + '\\u202F' + tu;
      const modes = {off: 'Aus', heat: 'Heizen', cool: 'Kühlen', heat_cool: 'Heizen/Kühlen', auto: 'Automatik', dry: 'Entfeuchten', fan_only: 'Lüften'};
      r.sub = (a.temperature != null && st !== 'off' ? T('Ziel ') + Number(a.temperature).toFixed(1).replace('.', ',') + '\\u202F' + tu + '  ·  ' : '') + T(modes[st] || st);
      r.accent = a.hvac_action === 'heating' ? AM : a.hvac_action === 'cooling' ? BL : st === 'off' ? G : [0xE9, 0xED, 0xF1];
      break;
    }
    case 'cover': case 'valve':
      r.icon = dc === 'garage' || dc === 'gate' ? 'garage' : dc === 'door' ? 'door' : dom === 'valve' ? 'pipe' : 'list';
      r.value = T({open: 'offen', closed: 'zu', opening: 'öffnet …', closing: 'schließt …'}[st] || r.value);
      if (a.current_position != null) { r.sub = r.value; r.value = a.current_position + '\\u202F%'; }
      r.accent = st !== 'closed' ? BL : G;
      break;
    case 'lock':
      r.icon = 'lock';
      r.value = T({locked: 'verriegelt', unlocked: 'entriegelt', locking: 'verriegelt …', unlocking: 'entriegelt …', jammed: 'klemmt', open: 'offen'}[st] || r.value);
      r.accent = st === 'locked' ? GR : st === 'jammed' ? RD : AM;
      break;
    case 'media_player':
      r.icon = dc === 'tv' ? 'tv' : 'speaker';
      r.value = T({playing: 'spielt', paused: 'Pause', idle: 'bereit', standby: 'Standby', buffering: 'lädt …'}[st] || r.value);
      if (a.media_title) r.sub = a.media_artist ? a.media_artist + ' – ' + a.media_title : a.media_title;
      r.accent = st === 'playing' ? AM : G;
      break;
    case 'scene': case 'script': case 'button': case 'input_button': case 'automation':
      r.icon = dom === 'scene' ? 'sparkle' : dom === 'automation' ? 'gear' : 'wand';
      r.value = ''; r.sub = T(dom === 'automation' && st === 'off' ? 'ausgeschaltet' : 'Tippen zum Starten'); r.accent = BL;
      break;
    case 'fan': case 'humidifier':
      r.icon = dom === 'fan' ? 'fan' : 'drop';
      if (on && a.percentage != null) r.value = a.percentage + '\\u202F%';
      r.accent = on ? AM : G;
      break;
    case 'vacuum': case 'lawn_mower':
      r.icon = 'refresh';
      r.value = T({cleaning: 'arbeitet', mowing: 'arbeitet', docked: 'in der Station', returning: 'fährt zurück', paused: 'Pause', idle: 'bereit', error: 'Fehler'}[st] || r.value);
      r.accent = st === 'error' ? RD : st === 'cleaning' || st === 'mowing' ? AM : G;
      break;
    case 'person': case 'device_tracker':
      r.icon = 'house'; r.value = T(st === 'home' ? 'zu Hause' : st === 'not_home' ? 'unterwegs' : r.value); r.accent = st === 'home' ? GR : G;
      break;
    case 'weather':
      r.icon = 'sun'; r.sub = r.value; r.accent = AM;
      if (a.temperature != null) r.value = Number(a.temperature).toFixed(1).replace('.', ',') + '\\u202F' + (a.temperature_unit || '°C');
      break;
    case 'alarm_control_panel':
      r.icon = st === 'triggered' ? 'siren' : 'lock';
      r.value = T({disarmed: 'unscharf', armed_home: 'scharf (zu Hause)', armed_away: 'scharf (abwesend)', armed_night: 'scharf (Nacht)', triggered: 'ALARM'}[st] || r.value);
      r.accent = st === 'triggered' ? RD : st === 'disarmed' ? G : GR;
      break;
    case 'camera': r.icon = 'eye'; r.value = ''; r.sub = T('Kamera'); break;
    case 'sun': r.icon = st === 'above_horizon' ? 'sun' : 'moon'; r.value = T(st === 'above_horizon' ? 'Tag' : 'Nacht'); r.accent = AM; break;
    case 'select': case 'input_select': r.icon = 'list'; break;
    case 'update': r.icon = 'refresh'; r.value = T(on ? 'Update da' : 'aktuell'); r.accent = on ? AM : G; break;
    case 'timer': case 'input_datetime': r.icon = 'clock'; break;
    default: { const n = num(st, u); if (n != null) r.value = n; if (on) r.accent = AM; }
  }
  return r;
}
function haDevice(e) {
  const id = e.entity_id || '', dom = id.split('.')[0], a = e.attributes || {}, st = e.state;
  // Eigene Geraete des Displays (per MQTT an HA gemeldet, Attribut ha_display) nicht noch einmal anbieten: kein Kreislauf
  if (!id || HA_SKIP.test(id) || a.ha_display) return null;
  const d = {key: 'ha:' + id, ieee: id, name: a.friendly_name || id, vendor: 'Home Assistant', model: T(HA_DOM[dom] || dom), online: st !== 'unavailable', state: {}};
  if (HA_CTL.test(d.key)) {
    const modes = a.supported_color_modes || [];
    d.kind = dom === 'light' ? 'light' : 'switch';
    d.bri = dom === 'light' && modes.some(m => m !== 'onoff');
    if (modes.includes('color_temp')) d.ct = [Math.round(1e6 / (a.max_color_temp_kelvin || 6500)), Math.round(1e6 / (a.min_color_temp_kelvin || 2000))];
    if (modes.some(m => ['hs', 'xy', 'rgb', 'rgbw', 'rgbww'].includes(m))) d.color = 'hs';
    if (st === 'on' || st === 'off') d.state.on = st === 'on';
    if (a.brightness != null) d.state.bri = Math.max(1, Math.round(a.brightness * 100 / 255));
    if (a.color_temp_kelvin) d.state.ct = Math.round(1e6 / a.color_temp_kelvin);
    if (a.hs_color) { d.state.hue = a.hs_color[0]; d.state.sat = a.hs_color[1]; }
    if (a.color_mode === 'color_temp') d.state.mode = 'color_temp'; else if (a.hs_color) d.state.mode = 'hs';
    return d;
  }
  const v = haValue(dom, st, a);
  d.kind = 'satio'; d.sio = 'ha'; d.sat = d.model; d.haicon = v.icon;
  d.state = {value: v.value, sub: v.sub, accent: v.accent, fill: v.fill};
  return d;
}
let haLoading = false;
async function loadHaDevices() {
  if (S.demo || !S.info || !S.info.ha_display || haLoading || document.hidden) return;
  const h = S.info.hass || {};
  if (!h.on || !h.configured) { S.haDevs = []; S.haErr = 'Home Assistant ist nicht eingerichtet'; setDevices(S.localDevs); renderList(); return; }
  haLoading = true;
  try {
    const list = await api('/api/hass/states');
    S.haDevs = (Array.isArray(list) ? list : []).map(haDevice).filter(Boolean);
    S.haErr = '';
  } catch (e) { S.haErr = e.message; }
  haLoading = false;
  if (S.drag || S.newDrag) return;
  setDevices(S.localDevs);
  renderList();
  renderCanvas();
}""")

rep("  setInterval(pollInfo, 10000);\n",
    "  setInterval(pollInfo, 10000);\n  loadHaDevices();\n  setInterval(loadHaDevices, 60000);   // Home Assistant: Liste und Werte der Vorschau jede Minute\n")

rep("""    html = `<div class="empty">${!m.connected
      ? 'Das Panel ist noch nicht mit dem MQTT-Broker verbunden. Prüfe die Einstellungen.'""",
    """    html = `<div class="empty">${S.info && S.info.ha_display
      ? esc(T('Noch keine Geräte. Unter Einstellungen → Home Assistant Adresse und Token eintragen; Zigbee-Geräte unter Einstellungen → Zigbee anlernen.') + (S.haErr ? ' (' + S.haErr + ')' : ''))
      : !m.connected
      ? 'Das Panel ist noch nicht mit dem MQTT-Broker verbunden. Prüfe die Einstellungen.'""")

# ---------------------------------------------------------------- Statuszeile oben
rep("""    st.innerHTML = `<span class="dot ${cls}"></span><span>${esc(txt)}</span><span style="color:var(--faint)">${esc(mode)}-Modus${net.ap_active ? ', Panel-WLAN ' + esc(net.ap_ssid) : ''}</span>`;""",
    """    if (S.info.ha_display) {
      const h = S.info.hass || {};
      st.innerHTML = `<span class="dot ${h.connected ? 'ok' : h.on ? 'bad' : 'warn'}"></span><span>${esc(h.connected ? TF('Home Assistant verbunden, {} Geräte', S.devices.length) : T('Home Assistant') + ': ' + (h.status || T('nicht verbunden')))}</span>${net.ap_active ? `<span style="color:var(--faint)">${esc(T('Einrichtungs-WLAN') + ' ' + net.ap_ssid)}</span>` : ''}`;
    } else
    st.innerHTML = `<span class="dot ${cls}"></span><span>${esc(txt)}</span><span style="color:var(--faint)">${esc(mode)}-Modus${net.ap_active ? ', Panel-WLAN ' + esc(net.ap_ssid) : ''}</span>`;""")

# ---------------------------------------------------------------- Einstellungen: Reiter
rep("  if (!tabs.some(t => t[0] === tab)) tab = 'net';\n",
    "  // HA Display: nur was es dort gibt – Netzwerk, Home Assistant, MQTT (Zigbee/Ton nach HA), Anzeige, Ton, Zigbee, Sicherung, Info\n"
    "  if (info && info.ha_display) tabs.splice(0, tabs.length, ['net', 'Netzwerk', 'wifi'], ['ha', 'Home Assistant', 'house'], ['mqtt', 'MQTT', 'link'],\n"
    "    ['disp', 'Anzeige', 'monitor'], ...(FT.audio ? [['aud', 'Ton', 'speaker']] : []), ...(FT.zbd ? [['zb', 'Zigbee', 'stack']] : []),\n"
    "    ['sd', 'Sicherung', 'save'], ['sys', 'Info', 'info']);\n"
    "  if (!tabs.some(t => t[0] === tab)) tab = 'net';\n")

rep("""  const render = () => {
    const m = draft.net.mode;
    let html = '';
    if (tab === 'net') {
      html = `<div class="modes">${MODE_INFO.map(""",
    """  // Home Assistant (HA Display): Adresse und langlebiges Zugangs-Token, Stand alle 3 s
  let hsData = null, hsForm = null;
  const loadHs = async () => {
    if (!(info && info.ha_display)) return;
    try { hsData = S.demo ? {on: false, url: '', has_token: false, status: 'Demo'} : await api('/api/hass'); } catch (e) { hsData = null; }
    if (tab === 'ha' && body.isConnected && !typing()) render();
  };
  loadHs();
  const hsTimer = setInterval(() => { if (!body.isConnected) clearInterval(hsTimer); else if (tab === 'ha') loadHs(); }, 3000);
  const hsHTML = v => {
    if (!v) return '<p class="hint">Lade …</p>';
    const f = hsForm || (hsForm = {url: v.url || '', token: ''});
    return `<label class="switch"><input type="checkbox" id="hsOn" ${v.on ? 'checked' : ''}>Mit Home Assistant verbinden</label>
      <p class="hint" style="margin-top:0">Das Display holt sich die Geräte direkt aus Home Assistant – ohne Integration. Du brauchst die Adresse von Home Assistant und ein langlebiges Zugangs-Token: in Home Assistant unten links auf deinen Namen → Sicherheit → „Langlebige Zugangs-Token“ → Token erstellen.</p>
      <label class="field"><span>Adresse von Home Assistant</span><input id="hsUrl" value="${esc(f.url)}" maxlength="200" placeholder="http://192.168.1.10:8123" autocomplete="off"></label>
      <label class="field"><span>Zugangs-Token</span><input id="hsTok" type="password" value="${esc(f.token)}" maxlength="1200" placeholder="${v.has_token ? 'gespeichert – leer lassen' : 'Token einfügen'}" autocomplete="off"></label>
      <div class="row" style="margin-top:4px"><button class="btn small primary" id="bHsSave" style="flex:none">Speichern und verbinden</button>
        ${v.has_token ? '<button class="btn small danger" id="bHsForget" style="flex:none">Token löschen</button>' : ''}</div>
      <dl class="kv"><dt>Stand</dt><dd>${esc(v.status || '–')}${v.connected && v.version ? ' · Home Assistant ' + esc(v.version) : ''}</dd>
        <dt>Kacheln</dt><dd>${esc(TF('{} Entitäten abonniert', v.entities || 0))}</dd>
        <dt>MQTT</dt><dd>${esc(v.mqtt_status || '–')}</dd></dl>
      <p class="hint">Die Geräte stehen danach links in der Geräteliste und lassen sich auf das Display ziehen. Abonniert wird nur, was als Kachel auf dem Display liegt.</p>
      <p class="hint">Über MQTT (Reiter „MQTT“, Broker von Home Assistant) meldet das Display seine eigenen Zigbee-Geräte, die Display-Helligkeit und den Ton an Home Assistant. Diese eigenen Geräte blendet die Geräteliste bei den Home-Assistant-Entitäten aus.</p>
      <p class="hint">Kameras (Beta): Kamera-Entität aufs Display ziehen – die Kachel zeigt alle 10 Sekunden ein neues Bild, Antippen öffnet das Vollbild. Bildfolge, kein Video mit Ton.</p>`;
  };
  const hsPost = data => {
    if (S.demo) return;
    post('/api/hass', data).then(r => { hsData = r; hsForm = {url: r.url || '', token: ''}; render(); setTimeout(() => { pollInfo().then(loadHaDevices); }, 3000); })
      .catch(er => toast(er.message, 'error'));
  };
  body.addEventListener('input', e => { if (!hsForm) return; if (e.target.id === 'hsUrl') hsForm.url = e.target.value; if (e.target.id === 'hsTok') hsForm.token = e.target.value; });
  body.addEventListener('change', e => { if (e.target.id === 'hsOn') hsPost({on: e.target.checked}); });
  body.addEventListener('click', e => {
    if (e.target.closest('#bHsSave') && hsForm) { hsPost({on: true, url: hsForm.url.trim(), token: hsForm.token.trim()}); return; }
    if (e.target.closest('#bHsForget'))
      confirmDlg(T('Token löschen?'), T('Das Display trennt die Verbindung zu Home Assistant.'), T('Löschen'), true).then(ok => ok && hsPost({forget: true, on: false}));
  });
  const render = () => {
    const m = draft.net.mode;
    let html = '';
    if (tab === 'net') {
      html = `<div class="modes" style="${info && info.ha_display ? 'display:none' : ''}">${MODE_INFO.map(""")

rep("""        ${m !== 1 ? `<h3 style="font-size:13px;margin:14px 0 8px">Camp-WLAN</h3>""",
    """        ${m !== 1 ? `<h3 style="font-size:13px;margin:14px 0 8px">${info && info.ha_display ? 'WLAN' : 'Camp-WLAN'}</h3>""")
rep("""        <p class="hint">Eine andere Betriebsart oder ein geändertes Panel-WLAN wirkt nach einem Neustart des Panels.</p>`""",
    """        ${info && info.ha_display ? `<p class="hint">Ohne erreichbares WLAN öffnet das Display zum Einrichten ein eigenes WLAN „<span data-notr>${esc(draft.net.ap_ssid)}</span>“ (Passwort <span data-notr>${esc(draft.net.ap_pass)}</span>, Adresse 4.3.2.1) und schließt es wieder, sobald es im Haus-WLAN ist.</p>` : '<p class="hint">Eine andere Betriebsart oder ein geändertes Panel-WLAN wirkt nach einem Neustart des Panels.</p>'}`""")

rep("    } else if (tab === 'mqtt') {\n",
    "    } else if (tab === 'ha') {\n      html = hsHTML(hsData);\n    } else if (tab === 'mqtt') {\n")

# MQTT-Seite: kein Zigbee2MQTT
rep("""${mon ? '' : /*@@FULL{*/'<p class="hint">MQTT ist aus: keine Zigbee-Geräte.""",
    """${mon ? '' : info.ha_display ? '<p class="hint">MQTT ist aus: Home Assistant sieht die Zigbee-Geräte des Displays nicht. Kacheln aus Home Assistant laufen weiter. Zum Übernehmen speichern.</p>' : /*@@FULL{*/'<p class="hint">MQTT ist aus: keine Zigbee-Geräte.""")
rep("""        ${/*@@FULL{*/`<label class="field"><span>Basis-Topic von Zigbee2MQTT</span>""",
    """        ${info.ha_display ? `<label class="field"><span>Basis-Topic des Displays</span><input data-m="base" value="${esc(draft.mqtt.base)}"></label>` : /*@@FULL{*/`<label class="field"><span>Basis-Topic von Zigbee2MQTT</span>""")
rep("""        <p class="hint">${/*@@FULL{*/"Beim SMHUB Nano läuft der Broker""",
    """        <p class="hint">${info.ha_display ? "Der MQTT-Broker von Home Assistant (Add-on „Mosquitto broker“; Benutzer und Passwort wie dort eingerichtet). Darüber meldet das Display seine Zigbee-Geräte, die Display-Helligkeit und den Ton an Home Assistant – sie erscheinen dort von selbst unter Einstellungen → Geräte & Dienste → MQTT. Ohne Zigbee-Modul und ohne Ton brauchst du MQTT nicht." : /*@@FULL{*/"Beim SMHUB Nano läuft der Broker""")
rep("""      if (tab === 'veh') loadHob();
      render();
      return;""", """      if (tab === 'veh') loadHob();
      if (tab === 'ha') loadHs();
      render();
      return;""")

# Zigbee-Seite: Hinweis ohne Zigbee2MQTT-Bezug bleibt richtig; Info-Seite: Projektverweis und Zigbee2MQTT-Zeile
rep("""        ${/*@@FULL{*/`<dt>Zigbee2MQTT</dt><dd>${esc((info.mqtt || {}).status || '–')}</dd>`/*@@FULL}*//*@@ED{`<dt>MQTT</dt><dd>${esc((info.mqtt || {}).status || '–')}</dd>`@@ED}*/}
        <dt>Geräteliste</dt><dd>${esc((info.mqtt || {}).devlist || '–')}</dd>""",
    """        ${info.ha_display ? `<dt>Home Assistant</dt><dd>${esc((info.hass || {}).status || '–')}</dd><dt>MQTT</dt><dd>${esc((info.mqtt || {}).status || '–')}</dd>` : /*@@FULL{*/`<dt>Zigbee2MQTT</dt><dd>${esc((info.mqtt || {}).status || '–')}</dd>`/*@@FULL}*//*@@ED{`<dt>MQTT</dt><dd>${esc((info.mqtt || {}).status || '–')}</dd>`@@ED}*/}
        ${info.ha_display ? '' : `<dt>Geräteliste</dt><dd>${esc((info.mqtt || {}).devlist || '–')}</dd>`}""")
rep("""<label class="field"><span>Datei firmware.bin aus .pio/build/waveshare-7b/</span>""",
    """<label class="field"><span>${info.ha_display ? 'Datei ha-display-p4-update.bin (bzw. firmware.bin aus .pio/build/ha-display-p4/)' : 'Datei firmware.bin aus .pio/build/waveshare-7b/'}</span>""")
rep("""        <button class="btn small" id="bDevReload">${icon('refresh', 16)}Geräteliste neu laden</button>""",
    """        ${info.ha_display ? '' : `<button class="btn small" id="bDevReload">${icon('refresh', 16)}Geräteliste neu laden</button>`}""")


def run(name):
    path = os.path.join(ROOT, "web", name)
    t = io.open(path, encoding="utf-8", newline="").read()
    crlf = "\r\n" in t
    t = t.replace("\r\n", "\n")
    for a, b, expect in EDITS:
        c = t.count(a)
        if c != expect:
            raise SystemExit("%s: erwartet %d, gefunden %d: %s" % (name, expect, c, a[:100]))
    for a, b, expect in EDITS:
        t = t.replace(a, b)
    if crlf:
        t = t.replace("\n", "\r\n")
    io.open(path, "w", encoding="utf-8", newline="").write(t)
    print(name, "–", len(EDITS), "Ersetzungen")


if __name__ == "__main__":
    for n in ("editor.src.html", "editor.html"):
        run(n)
