// Home Assistant auf dem Panel: Bedienfenster fuer alle Geraetearten (aus HaSpec gebaut) und Kamerabilder
// (Vorschau in der Kachel, Vollbild beim Antippen).
#include "../app_config.h"
#include "ui_internal.h"
#include "theme.h"
#include "../ha.h"
#include "../ha_cam.h"
#include "../i18n/i18n.h"
#include <Arduino.h>
#include <math.h>
#include <vector>
#include <algorithm>
#include "ui.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

// ---------------------------------------------------------------- Bedienfenster
namespace {

struct HaWin {
  std::string key;
  HaSpec spec;
  lv_obj_t *overlay = nullptr, *card = nullptr, *hdr_bg = nullptr, *hdr_icon = nullptr, *title = nullptr, *line = nullptr,
           *body = nullptr;
  std::vector<lv_obj_t *> sliders, slider_vals;
  uint32_t sig = 0, seen = 0, t_touch = 0;
};
HaWin *s_w = nullptr;

const int CARD_W = 660;

uint32_t spec_sig(const HaSpec &s) {
  uint32_t h = s.found ? 3 : 1;
  auto mix = [&h](uint32_t x) { h = h * 31 + x; };
  auto str = [&](const std::string &t) {
    for (char c : t) mix((uint8_t)c);
    mix(0x55);
  };
  for (auto &b : s.buttons) { str(b.label); mix(b.active); }
  for (auto &o : s.options) { str(o.label); mix(o.active); }
  for (auto &sl : s.sliders) { str(sl.label); mix((uint32_t)lroundf(sl.value * 10)); mix((uint32_t)lroundf(sl.min)); mix((uint32_t)lroundf(sl.max)); }
  for (auto &r : s.rows) { str(r.first); str(r.second); }
  str(s.opt_title);
  return h;
}

std::string slider_text(const HaSlider &s, float v) {
  char b[32];
  int dec = s.step < 1 ? (s.step < 0.1f ? 2 : 1) : 0;
  snprintf(b, sizeof(b), "%.*f", dec, v);
#if UI_DECIMAL_COMMA
  for (char *q = b; *q; q++)
    if (*q == '.') *q = ',';
#endif
  std::string r = b;
  if (!s.unit.empty()) r += "\xE2\x80\xAF" + s.unit;
  return r;
}
float slider_value(const HaSlider &s, lv_obj_t *o) { return s.min + lv_slider_get_value(o) * s.step; }

void call(const HaBtn &b) {
  if (!s_w) return;
  if (!ha_call(b.domain.c_str(), b.service.c_str(), ha_entity_of(s_w->key), b.data))
    ui_toast("Home Assistant ist nicht verbunden.");
}

void btn_cb(lv_event_t *e) {
  if (!s_w) return;
  int idx = (int)(intptr_t)lv_event_get_user_data(e);
  const std::vector<HaBtn> &list = idx >= 1000 ? s_w->spec.options : s_w->spec.buttons;
  size_t i = idx >= 1000 ? idx - 1000 : idx;
  if (i >= list.size()) return;
  HaBtn b = list[i];
  s_w->t_touch = 0;
  if (b.confirm) {
    std::string key = s_w->key, name = s_w->spec.name;
    ui_confirm(b.label.c_str(), name.c_str(), "Ausführen", true, [b, key]() {
      if (!ha_call(b.domain.c_str(), b.service.c_str(), ha_entity_of(key), b.data)) ui_toast("Home Assistant ist nicht verbunden.");
    });
    return;
  }
  call(b);
}

void slider_cb(lv_event_t *e) {
  if (!s_w) return;
  size_t i = (size_t)(intptr_t)lv_event_get_user_data(e);
  if (i >= s_w->spec.sliders.size() || i >= s_w->sliders.size()) return;
  const HaSlider &s = s_w->spec.sliders[i];
  float v = slider_value(s, s_w->sliders[i]);
  s_w->t_touch = millis();
  (lv_label_set_text)(s_w->slider_vals[i], slider_text(s, v).c_str());
  if (lv_event_get_code(e) != LV_EVENT_RELEASED) return;
  char data[96];
  snprintf(data, sizeof(data), "{\"%s\":%g}", s.field.c_str(), (double)(v * s.scale));
  if (!ha_call(s.domain.c_str(), s.service.c_str(), ha_entity_of(s_w->key), data)) ui_toast("Home Assistant ist nicht verbunden.");
}

lv_obj_t *wrap_row(lv_obj_t *parent) {
  lv_obj_t *r = lv_obj_create(parent);
  ui_plain(r);
  lv_obj_set_size(r, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(r, LV_FLEX_FLOW_ROW_WRAP);
  lv_obj_set_style_pad_column(r, 10, 0);
  lv_obj_set_style_pad_row(r, 10, 0);
  return r;
}

void build_body() {
  HaWin *w = s_w;
  lv_obj_clean(w->body);
  w->sliders.clear();
  w->slider_vals.clear();
  const HaSpec &sp = w->spec;
  if (!sp.found) {
    lv_obj_t *l = ui_label(w->body, sp.line.c_str(), F_BODY, C_TEXT2);
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(l, lv_pct(100));
    return;
  }
  if (!sp.buttons.empty()) {
    lv_obj_t *r = wrap_row(w->body);
    for (size_t i = 0; i < sp.buttons.size(); i++)
      ui_button(r, sp.buttons[i].icon, sp.buttons[i].label.c_str(), sp.buttons[i].active, btn_cb, (void *)(intptr_t)i);
  }
  for (size_t i = 0; i < sp.sliders.size(); i++) {
    const HaSlider &s = sp.sliders[i];
    lv_obj_t *box = lv_obj_create(w->body);
    ui_plain(box);
    lv_obj_set_size(box, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(box, 14, 0);
    lv_obj_set_style_pad_bottom(box, 6, 0);
    lv_obj_t *row = lv_obj_create(box);
    ui_plain(row);
    lv_obj_set_size(row, lv_pct(100), 28);
    lv_obj_t *t = ui_label(row, s.label.c_str(), F_BODY, C_TEXT);
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *val = ui_label(row, "", F_BODY, C_TEXT2);
    (lv_label_set_text)(val, slider_text(s, s.value).c_str());
    lv_obj_align(val, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_t *sl = lv_slider_create(box);
    lv_obj_set_width(sl, lv_pct(100));
    ui_style_slider(sl, C_AMBER);
    lv_obj_set_height(sl, 18);
    int steps = (int)lroundf((s.max - s.min) / s.step);
    if (steps < 1) steps = 1;
    lv_slider_set_range(sl, 0, steps);
    lv_slider_set_value(sl, (int)lroundf((s.value - s.min) / s.step), LV_ANIM_OFF);
    lv_obj_add_event_cb(sl, slider_cb, LV_EVENT_VALUE_CHANGED, (void *)(intptr_t)i);
    lv_obj_add_event_cb(sl, slider_cb, LV_EVENT_RELEASED, (void *)(intptr_t)i);
    w->sliders.push_back(sl);
    w->slider_vals.push_back(val);
  }
  if (!sp.options.empty()) {
    if (!sp.opt_title.empty()) ui_label(w->body, sp.opt_title.c_str(), F_SMALL, C_TEXT2);
    lv_obj_t *r = wrap_row(w->body);
    for (size_t i = 0; i < sp.options.size(); i++)
      ui_button(r, nullptr, sp.options[i].label.c_str(), sp.options[i].active, btn_cb, (void *)(intptr_t)(1000 + i));
  }
  for (auto &r : sp.rows) {
    lv_obj_t *row = lv_obj_create(w->body);
    ui_plain(row);
    lv_obj_set_size(row, lv_pct(100), 30);
    lv_obj_t *a = ui_label(row, r.first.c_str(), F_SMALL, C_TEXT2);
    lv_obj_align(a, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *b = ui_label(row, "", F_SMALL, C_TEXT);
    (lv_label_set_text)(b, r.second.c_str());
    lv_label_set_long_mode(b, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_align(b, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_width(b, CARD_W - 56 - 170);
    lv_obj_align(b, LV_ALIGN_RIGHT_MID, 0, 0);
  }
}

void refresh(bool force) {
  HaWin *w = s_w;
  if (!w) return;
  if (!force && ha_version() == w->seen) return;
  w->seen = ha_version();
  HaSpec sp = ha_spec(w->key);
  (lv_label_set_text)(w->title, sp.name.c_str());
  (lv_label_set_text)(w->line, sp.line.c_str());
  (lv_label_set_text)(w->hdr_icon, sp.icon && *sp.icon ? sp.icon : ICON_INFO);
  lv_obj_set_style_text_color(w->hdr_icon, lv_color_hex(sp.accent), 0);
  uint32_t sig = spec_sig(sp);
  bool busy = millis() - w->t_touch < 1500;
  if (force || (sig != w->sig && !busy)) {
    w->spec = sp;
    w->sig = sig;
    build_body();
  } else if (sig != w->sig) {
    w->seen = 0;   // spaeter noch einmal (Finger ist gerade am Regler)
  }
}

void on_delete(lv_event_t *e) {
  HaWin *w = (HaWin *)lv_event_get_user_data(e);
  if (w == s_w) s_w = nullptr;
  delete w;
}
void close_cb(lv_event_t *) { ui_ha_close(); }
void overlay_click(lv_event_t *e) {
  if (lv_event_get_target(e) == lv_event_get_current_target(e)) ui_ha_close();
}

// ---------------------------------------------------------------- Kamera
struct CamView {
  std::string key;
  lv_obj_t *img = nullptr, *msg = nullptr;
  int w = 0, h = 0, slot = 0;
  uint32_t last = 0;
  bool asked = false;
  bool live = false;   // Kachel-Art "live": so schnell wie moeglich statt alle 10 s
  HaCamFrame frame;
  lv_img_dsc_t dsc = {};
};
std::vector<CamView *> s_cam_tiles;
uint32_t s_cam_frames = 0, s_cam_ms = 0;   // Diagnose: gezeigte Bilder, Dauer des letzten Abholens
CamView *s_full = nullptr;        // Vollbild (Slot 0)
lv_obj_t *s_full_overlay = nullptr;

void cam_show(CamView *c, HaCamFrame &f) {
  if (!f.px) {
    if (c->msg && !c->frame.px) (lv_label_set_text)(c->msg, f.error.empty() ? tr("Kein Bild") : f.error.c_str());
    return;
  }
  HaCamFrame old = c->frame;
  c->frame = f;
  c->dsc.header.always_zero = 0;
  c->dsc.header.cf = LV_IMG_CF_TRUE_COLOR;
  c->dsc.header.w = f.w;
  c->dsc.header.h = f.h;
  c->dsc.data_size = (uint32_t)f.w * f.h * 2;
  c->dsc.data = f.px;
  lv_img_cache_invalidate_src(&c->dsc);
  lv_img_set_src(c->img, &c->dsc);
  // Kleiner als der Rahmen (Kamera liefert z. B. nur 640 x 360): vergroessern. Live-Kachel fuellt den Rahmen ganz
  // (Rand wird abgeschnitten), Vollbild und normale Kachel zeigen das ganze Bild.
  float zx = (float)c->w / f.w, zy = (float)c->h / f.h;
  float z = c->live ? std::max(zx, zy) : std::min(zx, zy);
  if (!c->live && c->slot != 0) z = 1.0f;   // normale Kachel: wie bisher
  if (z < 1.02f) z = 1.0f;
  if (z > 4.0f) z = 4.0f;
  lv_img_set_zoom(c->img, (uint16_t)(z * 256.0f + 0.5f));
  lv_obj_center(c->img);
  s_cam_frames++;
  if (c->msg) (lv_label_set_text)(c->msg, "");
  ha_cam_free(old);
}

void cam_drop(CamView *c) {
  ha_cam_cancel(c->slot);
  HaCamFrame f;
  if (ha_cam_take(c->slot, f)) ha_cam_free(f);
  ha_cam_free(c->frame);
  delete c;
}

// interval_ms: Abstand zwischen zwei Bildern (Kachel: 10 s, Vollbild: so schnell wie moeglich)
void cam_tick(CamView *c, uint32_t interval_ms) {
  HaCamFrame f;
  if (c->asked && ha_cam_take(c->slot, f)) {
    c->asked = false;
    s_cam_ms = millis() - c->last;
    cam_show(c, f);
  }
  // Live-Kachel auf einer anderen Seite: nur das erste Bild holen, sonst nichts (kein Dauerverkehr im Hintergrund)
  if (c->live && c->last && !lv_obj_is_visible(c->img)) return;
  if (!c->asked && ha_connected() && (!c->last || millis() - c->last >= interval_ms)) {
    if (ha_cam_request(c->slot, ha_entity_of(c->key), c->w, c->h)) {
      c->asked = true;
      c->last = millis();
    }
  }
}

uint32_t s_alert_until = 0;       // Hinweis: schliesst sich von selbst (0 = kein Hinweis offen)
void full_delete(lv_event_t *) {
  if (s_full) cam_drop(s_full);
  s_full = nullptr;
  s_full_overlay = nullptr;
  s_alert_until = 0;
}
void full_click(lv_event_t *) {
  if (s_full_overlay) lv_obj_del_async(s_full_overlay);
}

void cam_open(const std::string &key) {
  if (s_full_overlay) return;
  HaTile t;
  ha_tile(key, t);
  lv_obj_t *o = s_full_overlay = lv_obj_create(lv_layer_top());
  ui_plain(o);
  lv_obj_set_size(o, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(o, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(o, full_click, LV_EVENT_CLICKED, nullptr);
  lv_obj_add_event_cb(o, full_delete, LV_EVENT_DELETE, nullptr);
  CamView *c = s_full = new CamView();
  c->key = key;
  c->slot = 0;
  c->w = LV_HOR_RES;
  c->h = LV_VER_RES;
  c->img = lv_img_create(o);
  lv_obj_center(c->img);
  c->msg = ui_label(o, "Bild wird geholt …", F_BODY, C_TEXT2);
  lv_obj_center(c->msg);
  lv_obj_t *name = ui_label(o, "", F_BODY, lv_color_white());
  (lv_label_set_text)(name, t.name.c_str());
  lv_obj_set_style_bg_color(name, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(name, LV_OPA_50, 0);
  lv_obj_set_style_pad_hor(name, 12, 0);
  lv_obj_set_style_pad_ver(name, 6, 0);
  lv_obj_set_style_radius(name, 10, 0);
  lv_obj_align(name, LV_ALIGN_TOP_LEFT, 14, 12);
  lv_obj_t *hint = ui_label(o, "Tippen zum Schließen", F_SMALL, C_TEXT2);
  lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -10);
}

// Hinweis aus Home Assistant: Titel und Text, dahinter wahlweise das Bild einer Kamera (laufend neu)
struct Alert {
  std::string title, text, camera;
  int seconds = 0;
  bool pending = false;
};
Alert s_alert;
SemaphoreHandle_t alert_mx() {
  static SemaphoreHandle_t mx = xSemaphoreCreateMutex();
  return mx;
}

void alert_open(const Alert &a) {
  if (s_full_overlay) lv_obj_del(s_full_overlay);   // offene Kamera / alter Hinweis: sofort weg (raeumt selbst auf)
  ui_saver_stop();
  lv_disp_trig_activity(nullptr);
  lv_obj_t *o = s_full_overlay = lv_obj_create(lv_layer_top());
  ui_plain(o);
  lv_obj_set_size(o, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(o, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(o, a.camera.empty() ? LV_OPA_90 : LV_OPA_COVER, 0);
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(o, full_click, LV_EVENT_CLICKED, nullptr);
  lv_obj_add_event_cb(o, full_delete, LV_EVENT_DELETE, nullptr);
  if (!a.camera.empty()) {
    CamView *c = s_full = new CamView();
    c->key = std::string(HA_KEY_PREFIX) + a.camera;
    c->slot = 0;
    c->w = LV_HOR_RES;
    c->h = LV_VER_RES;
    c->img = lv_img_create(o);
    lv_obj_center(c->img);
    c->msg = ui_label(o, "Bild wird geholt …", F_BODY, C_TEXT2);
    lv_obj_center(c->msg);
  }
  // Textfeld: mit Bild unten als Band, ohne Bild in der Mitte
  lv_obj_t *box = lv_obj_create(o);
  ui_plain(box);
  lv_obj_clear_flag(box, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_width(box, LV_HOR_RES - 80);
  lv_obj_set_height(box, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_color(box, a.camera.empty() ? C_CARD : lv_color_black(), 0);
  lv_obj_set_style_bg_opa(box, a.camera.empty() ? LV_OPA_COVER : LV_OPA_60, 0);
  lv_obj_set_style_radius(box, 18, 0);
  lv_obj_set_style_border_width(box, 2, 0);
  lv_obj_set_style_border_color(box, C_AMBER, 0);
  lv_obj_set_style_pad_all(box, a.camera.empty() ? 28 : 16, 0);
  lv_obj_set_style_pad_row(box, 8, 0);
  lv_obj_set_flex_flow(box, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  if (!a.title.empty()) {
    lv_obj_t *t = ui_label(box, "", a.camera.empty() ? F_BIG : F_TITLE, C_AMBER);
    lv_label_set_long_mode(t, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);
    (lv_label_set_text)(t, a.title.c_str());
  }
  if (!a.text.empty()) {
    lv_obj_t *t = ui_label(box, "", a.camera.empty() ? F_TITLE : F_BODY, C_TEXT);
    lv_label_set_long_mode(t, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);
    (lv_label_set_text)(t, a.text.c_str());
  }
  if (a.camera.empty()) lv_obj_center(box);
  else lv_obj_align(box, LV_ALIGN_BOTTOM_MID, 0, -40);
  lv_obj_t *hint = ui_label(o, "Tippen zum Schließen", F_SMALL, C_TEXT2);
  lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -10);
  int sec = a.seconds > 0 ? std::min(a.seconds, 600) : 30;
  s_alert_until = millis() + (uint32_t)sec * 1000;
  if (!s_alert_until) s_alert_until = 1;
}

}  // namespace

bool ui_ha_is_open() { return s_w != nullptr || s_full_overlay != nullptr; }

void ui_ha_close() {
  if (s_w && s_w->overlay) lv_obj_del_async(s_w->overlay);
  if (s_full_overlay) lv_obj_del_async(s_full_overlay);
}

void ui_ha_open(const std::string &key) {
  if (ha_is_camera_key(key)) {
    cam_open(key);
    return;
  }
  if (s_w) lv_obj_del(s_w->overlay);
  HaWin *w = new HaWin();
  s_w = w;
  w->key = key;
  w->overlay = lv_obj_create(lv_layer_top());
  ui_plain(w->overlay);
  lv_obj_set_size(w->overlay, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(w->overlay, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(w->overlay, LV_OPA_60, 0);
  lv_obj_add_flag(w->overlay, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(w->overlay, overlay_click, LV_EVENT_CLICKED, nullptr);
  lv_obj_add_event_cb(w->overlay, on_delete, LV_EVENT_DELETE, w);

  lv_obj_t *card = w->card = lv_obj_create(w->overlay);
  ui_plain(card);
  lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_size(card, CARD_W, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(card, C_CARD, 0);
  lv_obj_set_style_radius(card, 26, 0);
  lv_obj_set_style_border_width(card, 1, 0);
  lv_obj_set_style_border_color(card, C_LINE, 0);
  lv_obj_set_style_pad_all(card, 28, 0);
  lv_obj_set_style_pad_row(card, 20, 0);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_center(card);

  lv_obj_t *hdr = lv_obj_create(card);
  ui_plain(hdr);
  lv_obj_set_size(hdr, lv_pct(100), 64);
  w->hdr_bg = lv_obj_create(hdr);
  ui_plain(w->hdr_bg);
  lv_obj_set_size(w->hdr_bg, 64, 64);
  lv_obj_set_style_radius(w->hdr_bg, 20, 0);
  lv_obj_set_style_bg_opa(w->hdr_bg, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(w->hdr_bg, C_FIELD, 0);
  w->hdr_icon = ui_icon(w->hdr_bg, ICON_INFO, F_ICON_M, C_TEXT2);
  lv_obj_center(w->hdr_icon);
  w->title = ui_label(hdr, "", F_TITLE, C_TEXT);
  lv_label_set_long_mode(w->title, LV_LABEL_LONG_DOT);
  lv_obj_set_width(w->title, CARD_W - 56 - 64 - 20 - 70);
  lv_obj_align(w->title, LV_ALIGN_TOP_LEFT, 84, 2);
  w->line = ui_label(hdr, "", F_SMALL, C_TEXT2);
  lv_label_set_long_mode(w->line, LV_LABEL_LONG_DOT);
  lv_obj_set_width(w->line, CARD_W - 56 - 64 - 20 - 70);
  lv_obj_align(w->line, LV_ALIGN_TOP_LEFT, 84, 38);
  lv_obj_t *xb = ui_icon_button(hdr, ICON_CLOSE, close_cb, nullptr, 56);
  lv_obj_align(xb, LV_ALIGN_RIGHT_MID, 0, 0);

  w->body = lv_obj_create(card);
  ui_plain(w->body);
  lv_obj_set_size(w->body, lv_pct(100), LV_SIZE_CONTENT);
  lv_obj_set_style_max_height(w->body, LV_VER_RES - 200, 0);
  lv_obj_set_flex_flow(w->body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_row(w->body, 16, 0);
  lv_obj_add_flag(w->body, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(w->body, LV_DIR_VER);
  refresh(true);
}

void ui_alert(const std::string &title, const std::string &text, const std::string &camera, int seconds) {
  xSemaphoreTake(alert_mx(), portMAX_DELAY);
  s_alert.title = title;
  s_alert.text = text;
  s_alert.camera = camera;
  s_alert.seconds = seconds;
  s_alert.pending = true;
  xSemaphoreGive(alert_mx());
}

void ui_ha_update() {
  if (s_alert.pending) {   // aus einem anderen Task gemeldet: hier (Anzeige-Task) zeigen
    Alert a;
    xSemaphoreTake(alert_mx(), portMAX_DELAY);
    a = s_alert;
    s_alert = Alert();
    xSemaphoreGive(alert_mx());
    if (!a.title.empty() || !a.text.empty() || !a.camera.empty()) alert_open(a);
    else if (s_alert_until && s_full_overlay) lv_obj_del_async(s_full_overlay);   // leerer Hinweis = schliessen
  }
  if (s_alert_until && s_full_overlay && (int32_t)(millis() - s_alert_until) > 0) {
    s_alert_until = 0;
    lv_obj_del_async(s_full_overlay);
  }
  if (s_w) refresh(false);
  if (s_full) cam_tick(s_full, 200);
  else if (!ui_saver_active() && !ui_settings_is_open())
    for (auto *c : s_cam_tiles) cam_tick(c, c->live ? 250 : 10000);
}

void ui_ha_cam_diag(char *out, size_t n) {
  snprintf(out, n, "Kamera: Vollbild %s, Bilder gezeigt %u, letztes Bild nach %u ms", s_full ? "offen" : "zu",
           (unsigned)s_cam_frames, (unsigned)s_cam_ms);
}

void ui_ha_cam_tiles_reset() {
  for (auto *c : s_cam_tiles) cam_drop(c);
  s_cam_tiles.clear();
}

void ui_ha_cam_tile(lv_obj_t *tile, const std::string &key, int w, int h, bool live) {
  CamView *c = new CamView();
  c->key = key;
  c->live = live;
  c->slot = (int)s_cam_tiles.size() + 1;
  c->w = w;
  c->h = h;
  c->img = lv_img_create(tile);
  lv_obj_center(c->img);
  lv_obj_move_background(c->img);   // hinter Name und Symbol
  s_cam_tiles.push_back(c);
}
