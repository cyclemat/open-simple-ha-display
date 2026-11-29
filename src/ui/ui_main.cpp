// Hauptbildschirm: Statusleiste, Seiten, Kacheln, Einstiegshilfen
#include "ui.h"
#include "../i18n/i18n.h"
#include "ui_internal.h"
#include "theme.h"
#include "color.h"
#include "../app.h"
#include "../app_config.h"
#include "../layout.h"
#include "../net.h"
#include "../settings.h"
#include "../z2m.h"
#include "../power.h"
#include "../board.h"
#include "../zb_direct.h"
#include "../ha.h"
#include "../tailscale.h"
#include "../audio.h"         // WITH_AUDIO
// Victron-Edition: kein Zigbee-Text im Programm (Funktion dort nicht eingebaut)
#if WITH_ZB_DIRECT
#define ZBD_OFFLINE_TXT tr("Zigbee-Modul nicht verbunden")
#else
#define ZBD_OFFLINE_TXT tr("nicht verfügbar")
#endif
#include <Preferences.h>

#include <Arduino.h>
#include <time.h>
#include <math.h>
#include <algorithm>
#include <vector>

struct TileUi {
  std::string key;
  std::string icon_id;
  lv_obj_t *obj = nullptr, *icon = nullptr, *name = nullptr, *sub = nullptr, *track = nullptr, *fill = nullptr;
  int w = 0, h = 0;
  bool small = false, big = false;
  bool ha = false;          // Home-Assistant-Entitaet mit Wert-Kachel (alles ausser Licht/Schalter)
  bool icon_only = false;   // Kachel-Art "nur Symbol": kein Rahmen, kein Text, Symbol so gross wie die Kachel
  int img_idx = -1;         // nur Symbol: Eintrag in s_icon_imgs
  lv_obj_t *pct = nullptr;  // grosser Wert oben rechts (Wert-Kacheln; Pegel nutzt "fill")
  uint32_t sig = 0;
};

static lv_obj_t *s_scr, *s_bg, *s_bar, *s_tabs, *s_clock, *s_ic_wifi, *s_ic_mqtt, *s_content;
static lv_obj_t *s_ic_batt, *s_batt;   // Akkuanzeige in der Leiste
static lv_obj_t *s_status = nullptr;   // rechter Teil der Leiste (Symbole, Uhr)
static lv_obj_t *s_dots = nullptr;     // Seitenpunkte unten (Kopfleiste "nur Einstellungs-Symbol")
static void bar_apply();
static lv_obj_t *s_wifi_banner, *s_wifi_banner_txt;  // Hinweis: Heimnetz nicht erreichbar
static std::vector<TileUi> s_tiles;
static Layout s_lay;
static int s_page = 0;
static uint32_t s_seen_layout = 0, s_seen_devs = 0, s_seen_state = 0;
static uint32_t s_last_gesture = 0;
static int s_onboard_mode = -1;

lv_obj_t *ui_main_screen() { return s_scr; }

// ---------------------------------------------------------------- Kacheln
static const char *auto_icon(const ControlView *v) {
  if (!v) return "bulb";
  return v->kind == CTL_SWITCH ? "plug" : "bulb";
}

static uint32_t state_sig(bool found, const ControlView &v) {
  uint32_t h = found ? 1 : 0;
  auto mix = [&h](int x) { h = h * 31 + (uint32_t)x; };
  mix(v.on); mix(v.online); mix(v.pending); mix(v.known);
  mix(v.bri_pct()); mix(v.ct / 8); mix((int)(v.hue / 4)); mix((int)(v.sat / 4));
  mix((int)(v.cx * 200)); mix((int)(v.cy * 200)); mix(v.cmode.size() ? v.cmode[0] : 0);
  for (char c : v.info) mix(c);   // Messwerte (Steckdose): Leistung/Energie
  return h;
}

static void tile_paint(TileUi &t, bool force) {
  ControlView v;
  bool found = z2m_get(t.key, v);
  uint32_t sig = state_sig(found, v);
  if (!force && sig == t.sig) return;
  t.sig = sig;

  std::string label;
  if (found) label = layout_label(s_lay, v);
  else {
    auto it = s_lay.names.find(t.key);
    label = it != s_lay.names.end() ? it->second : "Unbekanntes Gerät";
  }
  (lv_label_set_text)(t.name, label.c_str());   // Geraetename: nicht uebersetzen
  lv_label_set_text(t.icon, icon_any(t.icon_id.empty() ? auto_icon(found ? &v : nullptr) : t.icon_id.c_str()));

  lv_obj_t *o = t.obj;
  bool on = found && v.online && v.known && v.on;
  lv_color_t fg = C_TEXT, fg2 = C_TEXT2, ic = lv_color_hex(0x9AA5B1);
  if (on) {
    lv_color_t c = light_display_color(v);
    lv_obj_set_style_bg_color(o, c, 0);
    lv_obj_set_style_bg_grad_color(o, lv_color_darken(c, 52), 0);
    lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_color(o, lv_color_lighten(c, 60), 0);
    lv_obj_set_style_border_opa(o, LV_OPA_50, 0);
    bool light_bg = lv_color_brightness(c) > 150;
    fg = light_bg ? C_INK : lv_color_white();
    fg2 = light_bg ? lv_color_hex(0x4A3214) : lv_color_hex(0xDCE6F2);
    ic = fg;
  } else {
    lv_obj_set_style_bg_color(o, C_TILE, 0);
    lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_border_color(o, C_TILE_LINE, 0);
    lv_obj_set_style_border_opa(o, LV_OPA_COVER, 0);
  }
  lv_obj_set_style_text_color(t.name, fg, 0);
  lv_obj_set_style_text_color(t.sub, fg2, 0);
  lv_obj_set_style_text_color(t.icon, ic, 0);
  lv_obj_set_style_opa(o, (!found || !v.online) ? LV_OPA_50 : LV_OPA_COVER, 0);

  // Ausstehender Befehl: feiner Rahmen
  lv_obj_set_style_outline_width(o, (found && v.pending) ? 2 : 0, 0);

  char sub[48];
  if (!found) snprintf(sub, sizeof(sub), "%s", ui_dev_missing_text(t.key));
  else if (!v.online) snprintf(sub, sizeof(sub), "nicht erreichbar");
  else if (!v.known) snprintf(sub, sizeof(sub), "…");
  else if (!v.on) snprintf(sub, sizeof(sub), v.info.empty() ? "%s" : "%s  ·  %s", tr("Aus"), v.info.c_str());
  else if (!v.info.empty()) snprintf(sub, sizeof(sub), "%s  ·  %s", tr("An"), v.info.c_str());   // Steckdose mit Messung
  else if (v.has_bri && v.bri >= 0) {
    if (t.big && v.has_ct && v.ct > 0 && v.cmode == "color_temp")
      snprintf(sub, sizeof(sub), "%d\xE2\x80\xAF%%  ·  %d\xE2\x80\xAFK", v.bri_pct(), (int)(1000000 / v.ct / 50 * 50));
    else
      snprintf(sub, sizeof(sub), "%d\xE2\x80\xAF%%", v.bri_pct());
  } else snprintf(sub, sizeof(sub), "An");
  lv_label_set_text(t.sub, sub);

  if (t.track) {
    bool show = on && v.has_bri && v.bri >= 0;
    if (show) {
      lv_obj_clear_flag(t.track, LV_OBJ_FLAG_HIDDEN);
      lv_obj_set_style_bg_color(t.track, fg, 0);
      lv_obj_set_style_bg_color(t.fill, fg, 0);
      int tw = t.w - 28;
      lv_obj_set_width(t.fill, LV_MAX(4, tw * v.bri_pct() / 100));
    } else {
      lv_obj_add_flag(t.track, LV_OBJ_FLAG_HIDDEN);
    }
  }
}

// ---------------------------------------------------------------- Home Assistant (Wert-Kacheln)
static void ha_paint(TileUi &t, bool force) {
  HaTile m;
  ha_tile(t.key, m);
  auto nm = s_lay.names.find(t.key);
  std::string label = nm != s_lay.names.end() && !nm->second.empty() ? nm->second : m.name;
  const char *icon = t.icon_id.empty() ? m.icon : icon_any(t.icon_id.c_str());
  uint32_t sig = m.found ? 17 : 9;
  auto mix = [&sig](int x) { sig = sig * 31 + (uint32_t)x; };
  for (char c : m.value) mix(c);
  for (char c : m.sub) mix(c);
  for (char c : label) mix(c);
  for (const char *c = icon; *c; c++) mix(*c);
  mix(m.fill); mix(m.dim); mix(m.lit); mix((int)m.accent);
  if (!force && sig == t.sig) return;
  t.sig = sig;
  (lv_label_set_text)(t.name, label.c_str());   // Geraetename: nicht uebersetzen
  (lv_label_set_text)(t.icon, icon);
  (lv_label_set_text)(t.pct, m.value.c_str());
  (lv_label_set_text)(t.sub, m.sub.c_str());
  lv_obj_set_style_text_color(t.icon, lv_color_hex(m.accent), 0);
  lv_obj_set_style_text_color(t.pct, (m.fill >= 0 && m.fill < 15) ? C_RED : C_TEXT, 0);
  lv_obj_set_style_border_color(t.obj, m.lit ? lv_color_hex(m.accent) : C_TILE_LINE, 0);
  lv_obj_set_style_opa(t.obj, m.dim ? LV_OPA_50 : LV_OPA_COVER, 0);
  if (m.fill >= 0) {
    lv_obj_set_style_bg_color(t.fill, lv_color_hex(m.accent), 0);
    lv_obj_set_height(t.fill, t.h * m.fill / 100);
  } else {
    lv_obj_set_height(t.fill, 0);
  }
}

static void ha_click(const std::string &key, bool long_press) {
  if (!long_press) {
    std::string msg;
    if (ha_tile_tap(key, &msg)) {
      if (!msg.empty()) ui_toast(msg.c_str());
      return;
    }
  }
  ui_ha_open(key);
}

static void tile_event(lv_event_t *e);

// Wert-Kachel: Icon, grosser Wert oben rechts, Name, Zeile, Pegel als Flaeche von unten
static void create_value_tile(const Tile &t) {
  TileUi tu;
  tu.key = t.key;
  tu.icon_id = t.icon;
  tu.ha = true;
  tu.w = t.w;
  tu.h = t.h;
  tu.small = t.h < 96;
  tu.big = t.h >= 170 && t.w >= 220;
  lv_obj_t *o = lv_obj_create(s_content);
  ui_plain(o);
  tu.obj = o;
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(o, LV_OBJ_FLAG_GESTURE_BUBBLE);
  lv_obj_set_pos(o, t.x, t.y);
  lv_obj_set_size(o, t.w, t.h);
  lv_obj_set_style_radius(o, 18, 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(o, C_TILE, 0);
  lv_obj_set_style_border_width(o, 1, 0);
  lv_obj_set_style_border_color(o, C_TILE_LINE, 0);
  lv_obj_set_style_clip_corner(o, true, 0);
  lv_obj_set_style_outline_color(o, lv_color_white(), 0);
  lv_obj_set_style_outline_pad(o, 2, 0);
  lv_obj_set_style_outline_width(o, 3, LV_STATE_PRESSED);
  lv_obj_set_style_outline_opa(o, LV_OPA_40, LV_STATE_PRESSED);
  // Pegel: farbige Flaeche von unten, so hoch wie der Fuellstand
  tu.fill = lv_obj_create(o);
  ui_plain(tu.fill);
  lv_obj_set_size(tu.fill, t.w, 0);
  lv_obj_align(tu.fill, LV_ALIGN_BOTTOM_LEFT, 0, 0);
  lv_obj_set_style_bg_opa(tu.fill, LV_OPA_30, 0);

  const lv_font_t *ifont = tu.small ? F_ICON_S : (tu.big ? F_ICON_L : F_ICON_M);
  tu.icon = ui_icon(o, ICON_INFO, ifont, C_TEXT2);
  tu.pct = ui_label(o, "", tu.big ? F_BIG : F_TITLE, C_TEXT);
  tu.name = ui_label(o, "", tu.big ? F_TITLE : F_BODY, C_TEXT);
  tu.sub = ui_label(o, "", F_SMALL, C_TEXT2);
  lv_label_set_long_mode(tu.name, LV_LABEL_LONG_DOT);
  if (tu.small) {
    lv_obj_align(tu.icon, LV_ALIGN_LEFT_MID, 14, 0);
    lv_obj_set_width(tu.name, t.w - 64 - 70);
    lv_obj_align(tu.name, LV_ALIGN_TOP_LEFT, 50, t.h / 2 - 24);
    lv_obj_align(tu.sub, LV_ALIGN_TOP_LEFT, 50, t.h / 2 + 2);
    lv_obj_align(tu.pct, LV_ALIGN_RIGHT_MID, -14, 0);
  } else {
    int pad = tu.big ? 18 : 14;
    lv_obj_align(tu.icon, LV_ALIGN_TOP_LEFT, pad, pad - 2);
    lv_obj_align(tu.pct, LV_ALIGN_TOP_RIGHT, -pad, pad - 4);
    lv_obj_set_width(tu.name, t.w - 2 * pad);
    lv_obj_align(tu.sub, LV_ALIGN_BOTTOM_LEFT, pad, -16);
    lv_obj_align(tu.name, LV_ALIGN_BOTTOM_LEFT, pad, -38);
  }
  if (ha_is_energy_key(t.key)) {   // Energiefluss: eigene Zeichnung statt Symbol/Wert/Name
    for (lv_obj_t *x : {tu.icon, tu.pct, tu.name, tu.sub, tu.fill}) lv_obj_add_flag(x, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_outline_width(o, 0, LV_STATE_PRESSED);
    ui_energy_tile(o, t.w, t.h);
  }
  // Kamera: Vorschaubild hinter Name und Symbol; Art "live" = nur das Bild, laufend neu (z. B. als ganze Seite)
  bool cam_live = t.style == "live" && ha_is_camera_key(t.key);
  if (ha_is_camera_key(t.key)) ui_ha_cam_tile(o, t.key, t.w, t.h, cam_live);
  if (cam_live) {
    lv_obj_set_style_radius(o, 0, 0);
    lv_obj_set_style_border_width(o, 0, 0);
    lv_obj_set_style_bg_color(o, lv_color_black(), 0);
    lv_obj_set_style_outline_width(o, 0, LV_STATE_PRESSED);
    for (lv_obj_t *x : {tu.icon, tu.pct, tu.name, tu.sub, tu.fill}) lv_obj_add_flag(x, LV_OBJ_FLAG_HIDDEN);
  }
  lv_label_set_long_mode(tu.sub, LV_LABEL_LONG_DOT);   // Zeilen koennen lang werden
  lv_obj_set_width(tu.sub, tu.small ? t.w - 64 - 70 : t.w - 2 * (tu.big ? 18 : 14));
  size_t idx = s_tiles.size();
  lv_obj_add_event_cb(o, tile_event, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)idx);
  lv_obj_add_event_cb(o, tile_event, LV_EVENT_LONG_PRESSED, (void *)(intptr_t)idx);
  s_tiles.push_back(tu);
}

static void tile_event(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  size_t idx = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (idx >= s_tiles.size()) return;
  std::string key = s_tiles[idx].key;
  if (s_tiles[idx].ha) {
    if (ha_is_energy_key(key)) return;   // nur Anzeige
    if (millis() - s_last_gesture < 500) return;
    if (code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED) ha_click(key, code == LV_EVENT_LONG_PRESSED);
    return;
  }
  if (code == LV_EVENT_SHORT_CLICKED) {
    if (millis() - s_last_gesture < 500) return;
    ControlView v;
    if (!z2m_get(key, v)) {
      ui_toast(ui_dev_gone_text(key));
      return;
    }
    if (ha_is_key(key)) {
      if (!ha_connected()) {
        ui_toast("Home Assistant ist nicht verbunden.");
        return;
      }
    } else if (!zbd_is_key(key) && !z2m_connected()) {
      ui_toast("Keine Verbindung zum MQTT-Broker.");
      return;
    }
    z2m_toggle(key);
  } else if (code == LV_EVENT_LONG_PRESSED) {
    if (millis() - s_last_gesture < 500) return;
    ui_detail_open(key);
  }
}

// ---------------------------------------------------------------- Kachel-Art "nur Symbol"
// Fuer Grundrisse und freie Anordnung: nur das Symbol, vergroessert auf die Kachel. Farbe = Zustand (an: Lichtfarbe bzw.
// Bernstein, aus: grau; Home-Assistant-Werte: ihre Akzentfarbe). Antippen und langes Druecken wie bei der normalen Kachel.
// Das Symbol wird aus der Symbolschrift (44 px) als Deckungsbild geholt und als Bild vergroessert – Bilder kann LVGL
// sauber skalieren, Schrift nicht.
struct IconImg {
  lv_img_dsc_t dsc = {};
  uint8_t *px = nullptr;
  uint32_t letter = 0;
};
static std::vector<IconImg *> s_icon_imgs;

static void icon_imgs_free() {
  for (auto *i : s_icon_imgs) {
    if (i->px) heap_caps_free(i->px);
    delete i;
  }
  s_icon_imgs.clear();
}

// true = Bild neu gebaut (anderes Symbol)
static bool icon_img_build(IconImg &im, const char *utf8) {
  uint32_t pos = 0;
  uint32_t letter = _lv_txt_encoded_next(utf8, &pos);
  if (letter == im.letter && im.px) return false;
  lv_font_glyph_dsc_t g;
  if (!lv_font_get_glyph_dsc(F_ICON_L, &g, letter, 0) || !g.box_w || !g.box_h) return false;
  const lv_font_t *rf = g.resolved_font ? g.resolved_font : F_ICON_L;
  const uint8_t *bmp = lv_font_get_glyph_bitmap(rf, letter);
  if (!bmp) return false;
  // Format "Farbe + Deckung" (3 Byte je Bildpunkt: RGB565 weiss + Alpha): das einzige, das LVGL 8 auch vergroessert
  // zeichnet (reine Deckungsbilder nur unvergroessert). Die Farbe kommt beim Zeichnen ueber img_recolor.
  size_t n = (size_t)g.box_w * g.box_h;
  uint8_t *px = (uint8_t *)heap_caps_malloc(n * 3, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!px) return false;
  const int bpp = g.bpp ? g.bpp : 4, maxv = (1 << bpp) - 1;
  size_t bit = 0;
  for (size_t k = 0; k < n; k++, bit += bpp) {
    int a = g.bpp == 8 ? bmp[k] : ((bmp[bit >> 3] >> (8 - bpp - (bit & 7))) & maxv) * 255 / maxv;
    px[k * 3] = 0xFF;
    px[k * 3 + 1] = 0xFF;
    px[k * 3 + 2] = (uint8_t)a;
  }
  if (im.px) heap_caps_free(im.px);
  im.px = px;
  im.letter = letter;
  im.dsc.header.always_zero = 0;
  im.dsc.header.cf = LV_IMG_CF_TRUE_COLOR_ALPHA;
  im.dsc.header.w = g.box_w;
  im.dsc.header.h = g.box_h;
  im.dsc.data_size = n * 3;
  im.dsc.data = px;
  return true;
}

static void icon_paint(TileUi &t, bool force) {
  const char *icon = ICON_INFO;
  lv_color_t col = lv_color_hex(0x9AA5B1);
  bool dim = false;
  if (t.ha) {
    HaTile m;
    ha_tile(t.key, m);
    icon = t.icon_id.empty() ? m.icon : icon_any(t.icon_id.c_str());
    col = lv_color_hex(m.accent);
    dim = m.dim;
  } else {
    ControlView v;
    bool found = z2m_get(t.key, v);
    icon = icon_any(t.icon_id.empty() ? auto_icon(found ? &v : nullptr) : t.icon_id.c_str());
    if (found && v.online && v.known && v.on) col = v.kind == CTL_LIGHT ? light_display_color(v) : C_AMBER;
    dim = !found || !v.online;
  }
  uint32_t sig = 5;
  for (const char *c = icon; *c; c++) sig = sig * 31 + (uint8_t)*c;
  sig = sig * 31 + lv_color_to32(col);
  sig = sig * 31 + dim;
  if (!force && sig == t.sig) return;
  t.sig = sig;
  if (t.img_idx >= 0 && t.img_idx < (int)s_icon_imgs.size()) {
    IconImg &im = *s_icon_imgs[t.img_idx];
    if (icon_img_build(im, icon)) {
      lv_img_cache_invalidate_src(&im.dsc);
      lv_img_set_src(t.icon, &im.dsc);
      int target = LV_MAX(20, LV_MIN(t.w, t.h) * 8 / 10);   // 80 % der kleineren Seite
      int side = LV_MAX(im.dsc.header.w, im.dsc.header.h);
      lv_img_set_zoom(t.icon, (uint16_t)LV_CLAMP(64, target * 256 / LV_MAX(1, side), 2048));
      lv_obj_center(t.icon);
    }
  }
  lv_obj_set_style_img_recolor(t.icon, col, 0);
  lv_obj_set_style_img_recolor_opa(t.icon, LV_OPA_COVER, 0);
  lv_obj_set_style_opa(t.obj, dim ? LV_OPA_50 : LV_OPA_COVER, 0);
}

static void create_icon_tile(const Tile &t) {
  TileUi tu;
  tu.key = t.key;
  tu.icon_id = t.icon;
  tu.w = t.w;
  tu.h = t.h;
  tu.icon_only = true;
  tu.ha = ha_is_key(t.key) && !ha_is_ctl_key(t.key);
  lv_obj_t *o = lv_obj_create(s_content);
  ui_plain(o);
  tu.obj = o;
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(o, LV_OBJ_FLAG_GESTURE_BUBBLE);
  lv_obj_set_pos(o, t.x, t.y);
  lv_obj_set_size(o, t.w, t.h);
  lv_obj_set_style_radius(o, 18, 0);
  lv_obj_set_style_outline_color(o, lv_color_white(), 0);
  lv_obj_set_style_outline_pad(o, 2, 0);
  lv_obj_set_style_outline_width(o, 3, LV_STATE_PRESSED);
  lv_obj_set_style_outline_opa(o, LV_OPA_40, LV_STATE_PRESSED);
  tu.icon = lv_img_create(o);   // Bild und Groesse setzt icon_paint
  lv_img_set_antialias(tu.icon, true);
  lv_obj_center(tu.icon);
  s_icon_imgs.push_back(new IconImg());
  tu.img_idx = (int)s_icon_imgs.size() - 1;
  size_t idx = s_tiles.size();
  lv_obj_add_event_cb(o, tile_event, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)idx);
  lv_obj_add_event_cb(o, tile_event, LV_EVENT_LONG_PRESSED, (void *)(intptr_t)idx);
  s_tiles.push_back(tu);
}

static void create_tile(const Tile &t) {
  if (t.style == "icon" && !ha_is_camera_key(t.key)) {
    create_icon_tile(t);
    return;
  }
  if (ha_is_key(t.key) && !ha_is_ctl_key(t.key)) {   // Home Assistant: alles ausser Licht/Schalter
    create_value_tile(t);
    return;
  }
  TileUi tu;
  tu.key = t.key;
  tu.icon_id = t.icon;
  tu.w = t.w;
  tu.h = t.h;
  tu.small = t.h < 96;
  tu.big = t.h >= 170 && t.w >= 220;

  lv_obj_t *o = lv_obj_create(s_content);
  ui_plain(o);
  tu.obj = o;
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(o, LV_OBJ_FLAG_GESTURE_BUBBLE);
  lv_obj_set_pos(o, t.x, t.y);
  lv_obj_set_size(o, t.w, t.h);
  lv_obj_set_style_radius(o, 18, 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(o, 1, 0);
  lv_obj_set_style_outline_color(o, lv_color_white(), 0);
  lv_obj_set_style_outline_opa(o, LV_OPA_60, 0);
  lv_obj_set_style_outline_pad(o, 2, 0);
  lv_obj_set_style_outline_width(o, 3, LV_STATE_PRESSED);
  lv_obj_set_style_outline_opa(o, LV_OPA_40, LV_STATE_PRESSED);

  const lv_font_t *ifont = tu.small ? F_ICON_S : (tu.big ? F_ICON_L : F_ICON_M);
  tu.icon = ui_icon(o, ICON_BULB, ifont, C_TEXT2);
  tu.name = ui_label(o, "", tu.big ? F_TITLE : F_BODY, C_TEXT);
  tu.sub = ui_label(o, "", F_SMALL, C_TEXT2);
  lv_label_set_long_mode(tu.name, LV_LABEL_LONG_DOT);

  if (tu.small) {
    // Kompakt: Icon links, Name und Zustand rechts daneben
    lv_obj_align(tu.icon, LV_ALIGN_LEFT_MID, 14, 0);
    lv_obj_set_width(tu.name, t.w - 64);
    lv_obj_align(tu.name, LV_ALIGN_TOP_LEFT, 50, t.h / 2 - 24);
    lv_obj_align(tu.sub, LV_ALIGN_TOP_LEFT, 50, t.h / 2 + 2);
  } else {
    int pad = tu.big ? 18 : 14;
    lv_obj_align(tu.icon, LV_ALIGN_TOP_LEFT, pad, pad - 2);
    lv_obj_set_width(tu.name, t.w - 2 * pad);
    lv_obj_align(tu.sub, LV_ALIGN_BOTTOM_LEFT, pad, -16);
    lv_obj_align(tu.name, LV_ALIGN_BOTTOM_LEFT, pad, -38);
    if (t.h >= 100) {
      tu.track = lv_obj_create(o);
      ui_plain(tu.track);
      lv_obj_set_size(tu.track, t.w - 28, 4);
      lv_obj_set_pos(tu.track, 14, t.h - 9);
      lv_obj_set_style_radius(tu.track, 2, 0);
      lv_obj_set_style_bg_opa(tu.track, LV_OPA_20, 0);
      tu.fill = lv_obj_create(tu.track);
      ui_plain(tu.fill);
      lv_obj_set_size(tu.fill, 4, 4);
      lv_obj_set_style_radius(tu.fill, 2, 0);
      lv_obj_set_style_bg_opa(tu.fill, LV_OPA_80, 0);
      lv_obj_add_flag(tu.track, LV_OBJ_FLAG_HIDDEN);
    }
  }
  size_t idx = s_tiles.size();
  lv_obj_add_event_cb(o, tile_event, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)idx);
  lv_obj_add_event_cb(o, tile_event, LV_EVENT_LONG_PRESSED, (void *)(intptr_t)idx);
  s_tiles.push_back(tu);
}

static void tiles_update(bool force) {
  for (auto &t : s_tiles) {
    if (t.icon_only) icon_paint(t, force);
    else if (t.ha) ha_paint(t, force);
    else tile_paint(t, force);
  }
}

// ---------------------------------------------------------------- Einstiegshilfen
enum OnboardMode { OB_NONE = 0, OB_WIFI, OB_MQTT, OB_ROUTER_WAIT, OB_EMPTY_ALL, OB_EMPTY_PAGE, OB_HA };

static int onboard_mode() {
  if (net_mode() != NET_AP && net_mode() != NET_OFF && g_settings.wifi_ssid.isEmpty()) return OB_WIFI;
  if (!SOC_VICTRON_EDITION && !HA_DISPLAY && g_settings.mqtt_on && !settings_mqtt_configured()) return OB_MQTT;
  size_t total = 0;
  for (auto &p : s_lay.pages) total += p.tiles.size();
  if (HA_DISPLAY && total == 0 && !ha_info().configured) return OB_HA;   // noch nicht mit Home Assistant verbunden
  if (!SOC_VICTRON_EDITION && !HA_DISPLAY && total == 0 && settings_mqtt_auto_active() && !z2m_connected()) return OB_ROUTER_WAIT;
  if (total == 0) return OB_EMPTY_ALL;
  if (s_page < (int)s_lay.pages.size() && s_lay.pages[s_page].tiles.empty()) return OB_EMPTY_PAGE;
  return OB_NONE;
}

static void ob_settings_cb(lv_event_t *e) { ui_settings_open((int)(intptr_t)lv_event_get_user_data(e)); }

static void ob_arrange_cb(lv_event_t *) {
  auto all = z2m_all();
  if (all.empty()) {
    ui_toast(z2m_connected() ? z2m_diag_text() : "Noch keine Verbindung zum MQTT-Broker.");
    return;
  }
  layout_auto_arrange(all, true);
  ui_toast("Geräte wurden verteilt. Feinschliff im Browser-Editor.");
}

static void build_onboarding(int mode) {
  lv_obj_t *card = lv_obj_create(s_content);
  ui_plain(card);
  lv_obj_set_size(card, 680, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(card, C_CARD, 0);
  lv_obj_set_style_radius(card, 24, 0);
  lv_obj_set_style_border_width(card, 1, 0);
  lv_obj_set_style_border_color(card, C_LINE, 0);
  lv_obj_set_style_pad_all(card, 36, 0);
  lv_obj_set_style_pad_row(card, 14, 0);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_center(card);

  const char *icon = ICON_WIFI, *title = "", *text = "";
  String ip = net_editor_ip();
  char buf[320];
  switch (mode) {
    case OB_WIFI:
      icon = ICON_WIFI;
      title = "Willkommen";
      snprintf(buf, sizeof(buf),
               tr("Verbinde das Display hier mit deinem WLAN – oder wähle am Handy das WLAN „%s“ (Passwort %s): dort öffnet "
                  "sich die Einrichtung von selbst, sonst http://4.3.2.1/ aufrufen."),
               g_settings.ap_ssid.c_str(), g_settings.ap_pass.c_str());
      text = buf;
      break;
    case OB_HA:
      icon = ICON_HOUSE;
      title = "Home Assistant einrichten";
      snprintf(buf, sizeof(buf),
               tr("Öffne im Browser http://%s/ und trage unter Einstellungen → Home Assistant die Adresse und ein "
                  "langlebiges Zugangs-Token ein (in Home Assistant: Profil → Sicherheit)."),
               ip.length() ? ip.c_str() : (g_settings.hostname + ".local").c_str());
      text = buf;
      break;
    case OB_MQTT:
      icon = ICON_LINK;
      title = "Kein MQTT-Broker eingerichtet";
      text = "MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse "
             "eintragen oder MQTT ausschalten, wenn du es nicht brauchst.";
      break;
    case OB_ROUTER_WAIT:
      icon = ICON_WIFI;
      title = "Panel-WLAN ist bereit";
      snprintf(buf, sizeof(buf),
               tr("Verbinde den SMHUB Nano im WLAN-Menü mit „%s“, Passwort %s. Das Panel findet den MQTT-Broker "
                  "darauf von selbst. Stand: %s"),
               g_settings.ap_ssid.c_str(), g_settings.ap_pass.c_str(), z2m_status_text());
      text = buf;
      break;
    case OB_EMPTY_ALL:
      icon = ICON_GRID;
      title = "Noch keine Geräte auf dem Panel";
      snprintf(buf, sizeof(buf), tr("Ordne sie im Browser an: http://%s/ – oder lass alle Lampen und Schalter automatisch verteilen."),
               ip.length() ? ip.c_str() : (g_settings.hostname + ".local").c_str());
      text = buf;
      break;
    default:
      icon = ICON_GRID;
      title = "Diese Seite ist leer";
      snprintf(buf, sizeof(buf), tr("Zieh im Editor unter http://%s/ Geräte auf diese Seite."),
               ip.length() ? ip.c_str() : (g_settings.hostname + ".local").c_str());
      text = buf;
      break;
  }
  ui_icon(card, icon, F_ICON_L, C_AMBER);
  ui_label(card, title, F_TITLE, C_TEXT);
  lv_obj_t *t = ui_label(card, text, F_BODY, C_TEXT2);
  lv_label_set_long_mode(t, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(t, lv_pct(100));
  lv_obj_t *row = lv_obj_create(card);
  ui_plain(row);
  lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_style_pad_top(row, 10, 0);
  lv_obj_set_style_pad_column(row, 12, 0);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  if (mode == OB_WIFI) ui_button(row, ICON_WIFI, "Netzwerk einrichten", true, ob_settings_cb, (void *)(intptr_t)SEC_WIFI);
  else if (mode == OB_ROUTER_WAIT) ui_button(row, ICON_INFO, "Status", false, ob_settings_cb, (void *)(intptr_t)SEC_INFO);
  else if (mode == OB_MQTT) ui_button(row, ICON_LINK, "MQTT einrichten", true, ob_settings_cb, (void *)(intptr_t)SEC_MQTT);
  else if (mode == OB_HA) ui_button(row, ICON_INFO, "Adresse anzeigen", false, ob_settings_cb, (void *)(intptr_t)SEC_INFO);
  else if (mode == OB_EMPTY_ALL) {
    ui_button(row, ICON_WAND, "Automatisch anordnen", true, ob_arrange_cb, nullptr);
    ui_button(row, ICON_INFO, "Adresse anzeigen", false, ob_settings_cb, (void *)(intptr_t)SEC_INFO);
  }
}

// ---------------------------------------------------------------- Seiten & Statusleiste
static void set_page(int p);

static void tab_cb(lv_event_t *e) { set_page((int)(intptr_t)lv_event_get_user_data(e)); }

static void build_tabs() {
  lv_obj_clean(s_tabs);
  int n = s_lay.pages.size();
  for (int i = 0; i < n; i++) {
    lv_obj_t *b = lv_obj_create(s_tabs);
    ui_plain(b);
    lv_obj_set_size(b, LV_SIZE_CONTENT, UI_TOPBAR_H);
    lv_obj_set_style_pad_hor(b, 14, 0);
    bool act = i == s_page;
    lv_obj_t *l = ui_label(b, s_lay.pages[i].name.c_str(), n > 1 ? F_BODY : F_TITLE, act ? C_TEXT : C_TEXT2);
    lv_obj_center(l);
    if (n > 1) {
      lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
      lv_obj_add_event_cb(b, tab_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
      if (act) {
        lv_obj_set_style_border_side(b, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_width(b, 3, 0);
        lv_obj_set_style_border_color(b, C_AMBER, 0);
      }
    }
  }
}

// Alle Werte eines Geraets als Zeilen (wie das Detailfenster der grossen Panels): Datenseiten des runden Panels
// und Detail-Fenster der Live-Ansicht (/api/live?key=…). Nur im UI-Task.
typedef std::vector<std::pair<std::string, std::string>> RoundRows;
static std::string round_onoff(bool on) { return tr(on ? "an" : "aus"); }

RoundRows ui_tile_rows(const std::string &key, std::string *name) {
  RoundRows r;
  std::string nm;
  ControlView c;
  if (z2m_get(key, c)) {
    if (name) *name = layout_label(s_lay, c);
    r.push_back({tr("Zustand"), !c.online ? std::string(tr("nicht erreichbar")) : round_onoff(c.on)});
    if (c.has_bri && c.bri_pct() >= 0) r.push_back({tr("Helligkeit"), std::to_string(c.bri_pct()) + "\xE2\x80\xAF%"});
    if (c.has_ct && c.ct > 0) r.push_back({tr("Farbtemperatur"), std::to_string(1000000 / c.ct) + "\xE2\x80\xAFK"});
    if (!c.model.empty()) r.push_back({tr("Modell"), c.vendor.empty() ? c.model : c.vendor + " " + c.model});
  }
  return r;
}

void ui_main_rebuild() {
  s_lay = layout_get();
  if (s_page >= (int)s_lay.pages.size()) s_page = 0;
  build_tabs();
  ui_energy_reset();   // vor dem Loeschen: die Punkte der Energiefluss-Kachel laufen als Animation
  lv_obj_clean(s_content);
  s_tiles.clear();
  icon_imgs_free();
  ui_ha_cam_tiles_reset();
  {   // Home Assistant: nur die Entitaeten abonnieren, die als Kachel auf dem Panel liegen (alle Seiten)
    std::vector<std::string> want;
    for (auto &p : s_lay.pages)
      for (auto &tl : p.tiles)
        if (ha_is_key(tl.key)) want.push_back(ha_entity_of(tl.key));
    ha_want(want);
  }

  const Page &pg = s_lay.pages[s_page];
  const lv_img_dsc_t *dsc = pg.bg ? bg_get(pg.id) : nullptr;
  if (dsc) {
    lv_img_set_src(s_bg, dsc);
    lv_obj_clear_flag(s_bg, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_bg_opa(s_bar, LV_OPA_70, 0);
  } else {
    lv_obj_add_flag(s_bg, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_bg_opa(s_bar, LV_OPA_COVER, 0);
  }
  bar_apply();

  s_onboard_mode = onboard_mode();
  if (s_onboard_mode != OB_NONE && s_onboard_mode != OB_EMPTY_PAGE) {
    build_onboarding(s_onboard_mode);
    return;
  }
  if (s_onboard_mode == OB_EMPTY_PAGE) build_onboarding(OB_EMPTY_PAGE);
  for (auto &t : pg.tiles) create_tile(t);
  tiles_update(true);
}

static void set_page(int p) {
  int n = s_lay.pages.size();
  if (n == 0) return;
  p = (p % n + n) % n;
  if (p == s_page) return;
  s_page = p;
  ui_main_rebuild();
}

static void gesture_cb(lv_event_t *) {
  lv_dir_t d = lv_indev_get_gesture_dir(lv_indev_get_act());
  if (d == LV_DIR_LEFT || d == LV_DIR_RIGHT) {
    s_last_gesture = millis();
    lv_indev_wait_release(lv_indev_get_act());
    if (s_lay.pages.size() > 1) set_page(s_page + (d == LV_DIR_LEFT ? 1 : -1));
  }
}

static void gear_cb(lv_event_t *) { ui_settings_open(SEC_WIFI); }
static void wifi_banner_cb(lv_event_t *) { ui_settings_open(SEC_WIFI); }

// Gespeichertes Heimnetz laenger nicht erreichbar: unten einen antippbaren Hinweis zeigen
static void wifi_banner_update() {
  bool show = net_mode() == NET_STA && !g_settings.wifi_ssid.isEmpty() && net_offline_ms() > 30000;
  if (!show) {
    lv_obj_add_flag(s_wifi_banner, LV_OBJ_FLAG_HIDDEN);
    return;
  }
  char b[160];
  snprintf(b, sizeof(b), tr("Kein WLAN: %s  –  antippen, um ein Netz zu wählen"), net_status_text());
  lv_label_set_text(s_wifi_banner_txt, b);
  lv_obj_clear_flag(s_wifi_banner, LV_OBJ_FLAG_HIDDEN);
}
static void status_cb(lv_event_t *) { ui_settings_open(SEC_INFO); }

static void status_update() {
  struct tm tm;
  if (net_time_valid() && getLocalTime(&tm, 0)) {
    char b[8];
    strftime(b, sizeof(b), "%H:%M", &tm);
    lv_label_set_text(s_clock, b);
  } else {
    lv_label_set_text(s_clock, "");
  }
  bool w = net_mode() == NET_AP ? net_ap_clients() > 0 : net_connected();
  lv_label_set_text(s_ic_wifi, w || net_mode() == NET_AP ? ICON_WIFI : ICON_WIFI_OFF);
  lv_obj_set_style_text_color(s_ic_wifi, w ? C_TEXT2 : (net_mode() == NET_AP || net_mode() == NET_OFF ? C_TEXT3 : C_RED), 0);
  HaInfo hi = ha_info();
  bool m = hi.connected;
  lv_label_set_text(s_ic_mqtt, m ? ICON_LINK : ICON_LINK_OFF);
  lv_obj_set_style_text_color(s_ic_mqtt, m ? C_TEXT2 : (hi.on && hi.configured ? C_RED : C_TEXT3), 0);
  // Akku: Symbol zeigt die geschaetzte Quelle (Akku / laedt / USB voll), daneben der Ladestand
  power_tick();
  PowerInfo p = power_get();
  if (p.has_battery) {
    lv_obj_clear_flag(s_ic_batt, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(s_batt, LV_OBJ_FLAG_HIDDEN);
    const char *ic = p.src == PWR_CHARGING ? ICON_LIGHTNING : p.src == PWR_USB_FULL ? ICON_PLUG : ICON_BATTERY;
    lv_label_set_text(s_ic_batt, ic);
    lv_color_t col = p.src == PWR_CHARGING ? C_AMBER : p.percent < 15 ? C_RED : p.percent < 30 ? C_AMBER : C_TEXT2;
    lv_obj_set_style_text_color(s_ic_batt, col, 0);
    char b[12];
    snprintf(b, sizeof(b), "%d\xE2\x80\xAF%%", p.percent);
    lv_label_set_text(s_batt, b);
    lv_obj_set_style_text_color(s_batt, p.percent < 15 && p.src == PWR_BATTERY ? C_RED : C_TEXT2, 0);
  } else {
    lv_obj_add_flag(s_ic_batt, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_batt, LV_OBJ_FLAG_HIDDEN);
  }
  wifi_banner_update();
}

// ---------------------------------------------------------------- Kachel-Daten fuer Zusatzdisplays (ui_remote.cpp)
// Gleiche Texte wie die Kacheln hier, nur ohne LVGL-Objekte: Name, Icon, Wert, Zeile, Farbe, an/aus.
static uint32_t rgb_of(lv_color_t c) { return lv_color_to32(c) & 0xFFFFFF; }

std::vector<std::string> ui_tile_keys() {
  std::vector<std::string> r;
  for (auto &p : s_lay.pages)
    for (auto &t : p.tiles)
      if (std::find(r.begin(), r.end(), t.key) == r.end()) r.push_back(t.key);
  return r;
}

bool ui_tile_model(const std::string &key, TileModel &m) {
  m = TileModel();
  auto nm = s_lay.names.find(key);
  std::string own = nm != s_lay.names.end() ? nm->second : std::string();
  if (ha_is_key(key) && !ha_is_ctl_key(key)) {   // Home Assistant: Wert-Kachel
    HaTile t;
    ha_tile(key, t);
    m.name = !own.empty() ? own : t.name;
    m.icon = t.icon;
    m.value = t.value;
    m.sub = t.sub;
    m.accent = t.accent;
    m.fill = t.fill;
    m.dim = t.dim;
    m.act = t.tap;
    return true;
  }
  // Zigbee (Licht, Steckdose)
  ControlView v;
  bool found = z2m_get(key, v);
  m.name = found ? layout_label(s_lay, v) : (!own.empty() ? own : std::string("Unbekanntes Gerät"));
  std::string icon_id;
  for (auto &p : s_lay.pages)
    for (auto &t : p.tiles)
      if (t.key == key && !t.icon.empty()) icon_id = t.icon;
  // Eigene Symbole (my:…) kennen Zusatzdisplays nicht -> dort das automatische Symbol
  m.icon = icon_utf8(icon_id.empty() || icon_is_user(icon_id.c_str()) ? auto_icon(found ? &v : nullptr) : icon_id.c_str());
  if (!found) {
    m.value = "–";
    m.sub = ui_dev_missing_text(key);
    m.dim = true;
    return true;
  }
  m.act = 1;
  m.dim = !v.online;
  m.lit = v.online && v.known && v.on;
  if (v.has_bri) m.bri = v.on ? std::max(0, v.bri_pct()) : 0;
  m.color = v.color != COLOR_NONE;
  if (v.hue >= 0) m.hue = (int)lroundf(v.hue);
  if (v.sat >= 0) m.sat = (int)lroundf(v.sat);
  if (v.has_ct) {
    m.ct = v.ct > 0 ? v.ct : (v.ct_min + v.ct_max) / 2;
    m.ct_min = v.ct_min;
    m.ct_max = v.ct_max;
  }
  if (m.lit) m.lit_color = rgb_of(light_display_color(v));
  if (!v.online) m.value = tr("nicht erreichbar");
  else if (!v.known) m.value = "…";
  else if (!v.on) m.value = tr("Aus");
  else if (v.has_bri && v.bri >= 0) m.value = std::to_string(v.bri_pct()) + "\xE2\x80\xAF%";
  else m.value = tr("An");
  return true;
}

bool ui_tile_set(const std::string &key, char what, int value) {
  ControlView v;
  if (!z2m_get(key, v) || (!zbd_is_key(key) && !ha_is_key(key) && !z2m_connected())) return false;
  switch (what) {
    case 'b':
      if (!v.has_bri) return false;
      if (value <= 0) z2m_set_on(key, false);
      else z2m_set_brightness_pct(key, std::min(100, value));
      return true;
    case 'h':
      if (v.color == COLOR_NONE) return false;
      z2m_set_color_hs(key, (float)((value / 1000) % 360), (float)std::min(100, value % 1000));
      return true;
    case 'c':
      if (!v.has_ct) return false;
      z2m_set_ct(key, std::max(v.ct_min, std::min(v.ct_max, value)));
      return true;
  }
  return false;
}

bool ui_tile_action(const std::string &key, std::string *err) {
  if (ha_is_key(key) && !ha_is_ctl_key(key)) {
    std::string msg;
    if (ha_tile_tap(key, &msg)) return true;
    if (err) *err = tr("Nur am Display bedienbar.");
    return false;
  }
  ControlView v;
  if (!z2m_get(key, v)) {
    if (err) *err = tr("Gerät nicht gefunden.");
    return false;
  }
  if (!zbd_is_key(key) && !ha_is_key(key) && !z2m_connected()) {   // Zigbee direkt und Home Assistant brauchen kein MQTT
    if (err) *err = tr("Keine Verbindung zum MQTT-Broker.");
    return false;
  }
  z2m_toggle(key);
  return true;
}

bool ui_tile_switch(const std::string &key, bool on, std::string *err) {
  if (ha_is_key(key) && !ha_is_ctl_key(key)) {
    if (err) *err = tr("Kein Schalter.");
    return false;
  }
  ControlView v;
  if (!z2m_get(key, v)) {
    if (err) *err = tr("Gerät nicht gefunden.");
    return false;
  }
  if (!zbd_is_key(key) && !ha_is_key(key) && !z2m_connected()) {   // Zigbee direkt und Home Assistant brauchen kein MQTT
    if (err) *err = tr("Keine Verbindung zum MQTT-Broker.");
    return false;
  }
  z2m_set_on(key, on);   // Zigbee2MQTT, Shelly, WLED: fester Befehl ON/OFF
  return true;
}

void ui_init() {
  theme_init();
  s_scr = lv_scr_act();
  lv_obj_clear_flag(s_scr, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(s_scr, C_BG, 0);
  lv_obj_set_style_bg_opa(s_scr, LV_OPA_COVER, 0);

  s_bg = lv_img_create(s_scr);
  lv_obj_set_pos(s_bg, 0, 0);
  lv_obj_add_flag(s_bg, LV_OBJ_FLAG_HIDDEN);

  s_bar = lv_obj_create(s_scr);
  ui_plain(s_bar);
  lv_obj_set_size(s_bar, LCD_H_RES, UI_TOPBAR_H);
  lv_obj_set_style_bg_color(s_bar, C_BAR, 0);
  lv_obj_set_style_bg_opa(s_bar, LV_OPA_COVER, 0);
  lv_obj_set_style_border_side(s_bar, LV_BORDER_SIDE_BOTTOM, 0);
  lv_obj_set_style_border_width(s_bar, 1, 0);
  lv_obj_set_style_border_color(s_bar, C_LINE, 0);

  s_tabs = lv_obj_create(s_bar);
  ui_plain(s_tabs);
  lv_obj_set_size(s_tabs, 700, UI_TOPBAR_H);
  lv_obj_set_pos(s_tabs, 8, 0);
  lv_obj_set_flex_flow(s_tabs, LV_FLEX_FLOW_ROW);
  lv_obj_add_flag(s_tabs, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(s_tabs, LV_DIR_HOR);
  lv_obj_set_scrollbar_mode(s_tabs, LV_SCROLLBAR_MODE_OFF);

  lv_obj_t *gear = ui_icon_button(s_bar, ICON_GEAR, gear_cb, nullptr, 48);
  lv_obj_align(gear, LV_ALIGN_RIGHT_MID, -8, 0);

  lv_obj_t *status = s_status = lv_obj_create(s_bar);
  ui_plain(status);
  lv_obj_set_size(status, LV_SIZE_CONTENT, UI_TOPBAR_H);
  lv_obj_set_flex_flow(status, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(status, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(status, 14, 0);
  lv_obj_set_style_pad_hor(status, 8, 0);
  lv_obj_add_flag(status, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(status, status_cb, LV_EVENT_CLICKED, nullptr);
  lv_obj_align(status, LV_ALIGN_RIGHT_MID, -60, 0);
  s_ic_batt = ui_icon(status, ICON_BATTERY, F_ICON_S, C_TEXT2);
  s_batt = ui_label(status, "", F_SMALL, C_TEXT2);
  lv_obj_add_flag(s_ic_batt, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_flag(s_batt, LV_OBJ_FLAG_HIDDEN);
  s_ic_mqtt = ui_icon(status, ICON_LINK_OFF, F_ICON_S, C_RED);
  s_ic_wifi = ui_icon(status, ICON_WIFI_OFF, F_ICON_S, C_RED);
  s_clock = ui_label(status, "", F_TITLE, C_TEXT);

  s_content = lv_obj_create(s_scr);
  ui_plain(s_content);
  lv_obj_set_pos(s_content, 0, UI_TOPBAR_H);
  lv_obj_set_size(s_content, LCD_H_RES, UI_CONTENT_H);
  lv_obj_add_flag(s_content, LV_OBJ_FLAG_CLICKABLE);
  // LVGL setzt GESTURE_BUBBLE fuer jedes Objekt mit Elternteil – ohne das Loeschen hier wandert die Wischgeste am
  // Kachelbereich vorbei bis zum Bildschirm, und Blaettern durch Wischen ginge nie (2026-11-27)
  lv_obj_clear_flag(s_content, LV_OBJ_FLAG_GESTURE_BUBBLE);
  lv_obj_add_event_cb(s_content, gesture_cb, LV_EVENT_GESTURE, nullptr);

  s_wifi_banner = lv_obj_create(s_scr);
  ui_plain(s_wifi_banner);
  lv_obj_add_flag(s_wifi_banner, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_size(s_wifi_banner, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_opa(s_wifi_banner, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(s_wifi_banner, lv_color_hex(0x3A1F1C), 0);
  lv_obj_set_style_bg_color(s_wifi_banner, lv_color_hex(0x52302B), LV_STATE_PRESSED);
  lv_obj_set_style_border_width(s_wifi_banner, 1, 0);
  lv_obj_set_style_border_color(s_wifi_banner, C_RED, 0);
  lv_obj_set_style_radius(s_wifi_banner, 24, 0);
  lv_obj_set_style_pad_hor(s_wifi_banner, 20, 0);
  lv_obj_set_style_pad_ver(s_wifi_banner, 12, 0);
  lv_obj_set_style_pad_column(s_wifi_banner, 12, 0);
  lv_obj_set_flex_flow(s_wifi_banner, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(s_wifi_banner, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  ui_icon(s_wifi_banner, ICON_WIFI_OFF, F_ICON_S, C_RED);
  s_wifi_banner_txt = ui_label(s_wifi_banner, "", F_BODY, C_TEXT);
  lv_obj_set_style_max_width(s_wifi_banner_txt, 860, 0);
  lv_label_set_long_mode(s_wifi_banner_txt, LV_LABEL_LONG_DOT);
  lv_obj_align(s_wifi_banner, LV_ALIGN_BOTTOM_MID, 0, -20);
  lv_obj_add_event_cb(s_wifi_banner, wifi_banner_cb, LV_EVENT_CLICKED, nullptr);
  lv_obj_add_flag(s_wifi_banner, LV_OBJ_FLAG_HIDDEN);

  // Seitenpunkte fuer die schmale Kopfleiste (nur sichtbar, wenn sie eingeschaltet ist und es mehrere Seiten gibt)
  s_dots = lv_obj_create(s_scr);
  ui_plain(s_dots);
  lv_obj_set_size(s_dots, LV_SIZE_CONTENT, 10);
  lv_obj_set_flex_flow(s_dots, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_column(s_dots, 8, 0);
  lv_obj_align(s_dots, LV_ALIGN_BOTTOM_MID, 0, -8);
  lv_obj_add_flag(s_dots, LV_OBJ_FLAG_HIDDEN);

  s_seen_layout = layout_version();
  s_seen_devs = z2m_devices_version();
  s_seen_state = z2m_state_version();
  ui_main_rebuild();
  status_update();
}

// Kopfleiste nach der Einstellung "bar_min": voll (Reiter, Symbole, Uhr) oder nur das Einstellungs-Symbol auf
// durchsichtigem Grund – die Seiten wechselt man dann durch Wischen nach links/rechts, unten zeigen Punkte die Seite.
static void bar_apply() {
  if (!s_bar || !s_tabs || !s_status || UI_ROUND) return;
  bool min = g_settings.bar_min;
  if (min) {
    lv_obj_add_flag(s_tabs, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_status, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_bg_opa(s_bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(s_bar, 0, 0);
    // Kacheln duerfen bis ganz nach oben: Inhalt ueber den ganzen Bildschirm, das Einstellungs-Symbol liegt darueber
    lv_obj_set_pos(s_content, 0, 0);
    lv_obj_set_size(s_content, LCD_H_RES, LCD_V_RES);
    lv_obj_move_foreground(s_bar);
  } else {
    lv_obj_set_pos(s_content, 0, UI_TOPBAR_H);
    lv_obj_set_size(s_content, LCD_H_RES, UI_CONTENT_H);
    lv_obj_clear_flag(s_tabs, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(s_status, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_border_width(s_bar, 1, 0);
    // Deckkraft der Leiste setzt ui_main_rebuild (mit Hintergrundbild halb durchsichtig)
  }
  if (!s_dots) return;
  lv_obj_clean(s_dots);
  int n = s_lay.pages.size();
  if (!min || n < 2) {
    lv_obj_add_flag(s_dots, LV_OBJ_FLAG_HIDDEN);
    return;
  }
  lv_obj_clear_flag(s_dots, LV_OBJ_FLAG_HIDDEN);
  for (int i = 0; i < n; i++) {
    lv_obj_t *d = lv_obj_create(s_dots);
    ui_plain(d);
    lv_obj_set_size(d, i == s_page ? 22 : 8, 8);
    lv_obj_set_style_radius(d, 4, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(d, i == s_page ? C_TEXT : C_TEXT3, 0);
  }
  lv_obj_align(s_dots, LV_ALIGN_BOTTOM_MID, 0, -8);
}

void ui_bg_changed(const char *page) {
  lv_obj_add_flag(s_bg, LV_OBJ_FLAG_HIDDEN);
  bg_forget(page ? page : "");
  ui_main_rebuild();
}

void ui_settings_changed() {
  ui_settings_refresh();
  ui_main_rebuild();   // z. B. Kopfleiste umgeschaltet
}

void ui_icons_changed() {
#if WITH_USER_ICONS
  user_icons_reload();   // im UI-Task: niemand zeichnet gerade mit den alten Masken
  ui_main_rebuild();
#endif
}


#if WITH_ZB_DIRECT
// Zigbee direkt: neu angelernte Lampen/Steckdosen/Schalter bekommen sofort eine Kachel. Jeder Kanal nur einmal
// (NVS "zbtiles") – entfernt der Nutzer die Kachel, bleibt sie weg.
static void zb_auto_tiles() {
  static uint32_t last = 0, ver = 0;
  if (millis() - last < 3000) return;
  last = millis();
  uint32_t v = zbd_devices_version();
  if (v == ver) return;
  ver = v;
  std::vector<ControlView> all, add;
  zbd_all(all);
  if (all.empty()) return;
  Preferences p;
  if (!p.begin("zbtiles", false)) return;
  for (auto &c : all) {
    uint32_t h = 2166136261u;
    for (char ch : c.key) h = (h ^ (uint8_t)ch) * 16777619u;
    char nk[12];
    snprintf(nk, sizeof(nk), "%08x", (unsigned)h);
    if (p.isKey(nk)) continue;
    p.putBool(nk, true);
    bool placed = false;
    for (auto &pg : s_lay.pages)
      for (auto &t : pg.tiles) placed |= t.key == c.key;
    if (!placed) add.push_back(c);
  }
  p.end();
  if (add.empty()) return;
  layout_auto_arrange(add, true);
  ui_toast(add.size() == 1 ? "Neues Zigbee-Gerät – Kachel angelegt." : "Neue Zigbee-Geräte – Kacheln angelegt.");
}
#endif

void ui_loop() {
  ui_live_tick();   // Schaltbefehle der Live-Ansicht (Browser/App)
  ui_ha_update();   // Home Assistant: Bedienfenster, Kamerabilder
  ui_energy_update();   // Energiefluss-Kachel
  ui_voice_tick();  // Sprachassistent: Einblendung
#if WITH_ZB_DIRECT
  zb_auto_tiles();
#endif
  static uint32_t t_fast = 0, t_slow = 0;
  uint32_t now = millis();
  ui_saver_tick();   // Bildschirmschoner ist fuer 1024x600 gebaut
  if (now - t_fast >= 100) {
    t_fast = now;
    if (layout_version() != s_seen_layout || z2m_devices_version() != s_seen_devs) {
      s_seen_layout = layout_version();
      s_seen_devs = z2m_devices_version();
      ui_main_rebuild();
    }
    if (z2m_state_version() != s_seen_state) {
      s_seen_state = z2m_state_version();
      tiles_update(false);
      ui_detail_update();
    }
    char msg[96];
    if (app_pop_toast(msg, sizeof(msg))) ui_toast(msg);
  }
  if (now - t_slow >= 1000) {
    t_slow = now;
    status_update();
    static std::string last_status;
    bool router_wait_changed = s_onboard_mode == OB_ROUTER_WAIT && last_status != z2m_status_text();
    last_status = z2m_status_text();
    if (onboard_mode() != s_onboard_mode || router_wait_changed) ui_main_rebuild();
    if (s_onboard_mode == OB_NONE) tiles_update(false);
    ui_settings_tick();
  }
}

// ---------------------------------------------------------------- fehlende Geraete
// Nur Geraete, die wirklich aus Zigbee2MQTT kommen, heissen "nicht in Zigbee2MQTT". Eingebautes Zigbee (H2-Modul),
// Shelly (MQTT), Shelly per Bluetooth und WLED bekommen eigene Texte.
static bool from_z2m(const std::string &key) {
  return !zbd_is_key(key);
}

const char *ui_dev_missing_text(const std::string &key) {
  if (ha_is_key(key))
    return ha_is_own(ha_entity_of(key)) ? tr("eigenes Zigbee-Gerät") : ha_connected() ? tr("nicht in Home Assistant")
                                                                                      : tr("Home Assistant nicht verbunden");
  if (zbd_is_key(key)) return zbd_info().present ? tr("nicht verfügbar") : ZBD_OFFLINE_TXT;
  if (from_z2m(key)) return z2m_count() ? TXT_DEV_MISSING : "…";
  return tr("nicht verfügbar");
}

const char *ui_dev_gone_text(const std::string &key) {
  if (ha_is_key(key))
    return ha_is_own(ha_entity_of(key)) ? tr("Das ist ein Zigbee-Gerät dieses Displays – bitte seine Zigbee-Kachel verwenden.")
           : ha_connected() ? tr("Diese Entität gibt es in Home Assistant nicht (mehr).") : tr("Home Assistant ist nicht verbunden.");
  if (from_z2m(key)) return TXT_DEV_GONE;
  if (zbd_is_key(key) && !zbd_info().present) return ZBD_OFFLINE_TXT;
  return tr("Dieses Gerät ist gerade nicht verfügbar.");
}
