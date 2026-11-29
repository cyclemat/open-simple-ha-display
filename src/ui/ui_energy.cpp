// Energiefluss-Kachel: zeigt wie die Ansicht "Energie > Jetzt" von Home Assistant, woher der Strom gerade kommt und
// wohin er geht – Solar (oben), Netz (links), Haus (rechts), Batterie (unten), dazwischen Linien mit laufenden Punkten.
//
// Die Leistungssensoren stehen in den Energie-Einstellungen von Home Assistant (ha.cpp holt sie mit energy/get_prefs);
// am Display ist nichts zuzuordnen. Kachel-Schluessel: "ha:energy". Ohne Solar bzw. Batterie entfallen die Knoten.
// Es gibt hoechstens eine solche Kachel je Seite (die Oberflaeche baut nur die sichtbare Seite auf).
#include <Arduino.h>
#include <lvgl.h>
#include <string>

#include "../app_config.h"
#include "ui_internal.h"
#include "theme.h"
#include "../ha.h"
#include "../i18n/i18n.h"
#include <math.h>

namespace {

enum { N_SOLAR = 0, N_GRID, N_HOME, N_BATT, N_COUNT };
enum { F_SOLAR_HOME = 0, F_SOLAR_GRID, F_SOLAR_BATT, F_GRID_HOME, F_BATT_HOME, F_GRID_BATT, F_COUNT };
const uint8_t FLOW_ENDS[F_COUNT][2] = {{N_SOLAR, N_HOME}, {N_SOLAR, N_GRID}, {N_SOLAR, N_BATT},
                                       {N_GRID, N_HOME},  {N_BATT, N_HOME},  {N_GRID, N_BATT}};

struct Node {
  lv_obj_t *ring = nullptr, *icon = nullptr, *val = nullptr;
  int cx = 0, cy = 0;
  bool on = false;
};
struct Flow {
  lv_obj_t *line = nullptr, *dot = nullptr;
  lv_point_t pts[2] = {};
  int dir = 0;          // 0 = nichts, 1 = von a nach b, -1 = umgekehrt
  uint16_t dur = 0;     // Dauer eines Durchlaufs in ms (je mehr Leistung, desto schneller)
  bool on = false;
};
struct View {
  lv_obj_t *root = nullptr, *msg = nullptr;
  int w = 0, h = 0, r = 0;
  Node n[N_COUNT];
  Flow f[F_COUNT];
  bool solar = false, batt = false;   // so aufgebaut
  uint32_t ver = 0, last = 0;
};
View *s_v = nullptr;

lv_color_t node_color(int i) {
  return i == N_SOLAR ? C_AMBER : i == N_GRID ? C_BLUE : i == N_BATT ? C_GREEN : C_TEXT;
}

void dot_anim(void *var, int32_t t) {   // t: 0..1000 entlang der Linie
  Flow *f = (Flow *)var;
  if (!f->dot) return;
  int32_t k = f->dir < 0 ? 1000 - t : t;
  lv_obj_set_pos(f->dot, f->pts[0].x + (f->pts[1].x - f->pts[0].x) * k / 1000 - 5,
                 f->pts[0].y + (f->pts[1].y - f->pts[0].y) * k / 1000 - 5);
}

void flow_set(Flow &f, float watt, int dir, lv_color_t col) {
  if (!f.on) return;
  if (watt < 5) dir = 0;
  // 4 s bei wenigen Watt, 0,9 s ab etwa 4 kW
  uint16_t dur = dir ? (uint16_t)constrain(4000 - (int)(watt * 0.78f), 900, 4000) : 0;
  dur = (dur / 300) * 300;   // in Stufen, damit die Bewegung nicht bei jeder kleinen Aenderung neu startet
  lv_obj_set_style_line_color(f.line, dir ? col : C_TILE_LINE, 0);
  lv_obj_set_style_line_opa(f.line, dir ? LV_OPA_70 : LV_OPA_COVER, 0);
  if (dir == f.dir && dur == f.dur) return;
  f.dir = dir;
  f.dur = dur;
  lv_anim_del(&f, dot_anim);
  if (!dir) {
    lv_obj_add_flag(f.dot, LV_OBJ_FLAG_HIDDEN);
    return;
  }
  lv_obj_set_style_bg_color(f.dot, col, 0);
  lv_obj_clear_flag(f.dot, LV_OBJ_FLAG_HIDDEN);
  lv_anim_t a;
  lv_anim_init(&a);
  lv_anim_set_var(&a, &f);
  lv_anim_set_exec_cb(&a, dot_anim);
  lv_anim_set_values(&a, 0, 1000);
  lv_anim_set_time(&a, dur);
  lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
  lv_anim_start(&a);
}

void node_make(View *v, int i, const char *icon, int cx, int cy) {
  Node &n = v->n[i];
  n.on = true;
  n.cx = cx;
  n.cy = cy;
  int d = v->r * 2;
  n.ring = lv_obj_create(v->root);
  ui_plain(n.ring);
  lv_obj_set_size(n.ring, d, d);
  lv_obj_set_pos(n.ring, cx - v->r, cy - v->r);
  lv_obj_set_style_radius(n.ring, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(n.ring, C_CARD, 0);
  lv_obj_set_style_bg_opa(n.ring, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(n.ring, 3, 0);
  lv_obj_set_style_border_color(n.ring, node_color(i), 0);
  lv_obj_clear_flag(n.ring, LV_OBJ_FLAG_CLICKABLE);
  n.icon = ui_icon(n.ring, icon, v->r >= 40 ? F_ICON_M : F_ICON_S, node_color(i));
  lv_obj_center(n.icon);
  n.val = ui_label(v->root, "", v->r >= 40 ? F_BODY : F_SMALL, C_TEXT);
  lv_obj_set_width(n.val, d + 60);
  lv_obj_set_style_text_align(n.val, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_pos(n.val, cx - v->r - 30, cy + v->r + 2);
}

void flow_make(View *v, int i) {
  Flow &f = v->f[i];
  const Node &a = v->n[FLOW_ENDS[i][0]], &b = v->n[FLOW_ENDS[i][1]];
  if (!a.on || !b.on) return;
  f.on = true;
  // Linie von Kreisrand zu Kreisrand
  float dx = b.cx - a.cx, dy = b.cy - a.cy, len = sqrtf(dx * dx + dy * dy);
  if (len < 1) len = 1;
  float off = v->r + 5;
  f.pts[0].x = (lv_coord_t)(a.cx + dx / len * off);
  f.pts[0].y = (lv_coord_t)(a.cy + dy / len * off);
  f.pts[1].x = (lv_coord_t)(b.cx - dx / len * off);
  f.pts[1].y = (lv_coord_t)(b.cy - dy / len * off);
  f.line = lv_line_create(v->root);
  lv_line_set_points(f.line, f.pts, 2);
  lv_obj_set_style_line_width(f.line, 3, 0);
  lv_obj_set_style_line_rounded(f.line, true, 0);
  lv_obj_set_style_line_color(f.line, C_TILE_LINE, 0);
  lv_obj_move_background(f.line);
  f.dot = lv_obj_create(v->root);
  ui_plain(f.dot);
  lv_obj_set_size(f.dot, 10, 10);
  lv_obj_set_style_radius(f.dot, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(f.dot, LV_OPA_COVER, 0);
  lv_obj_clear_flag(f.dot, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(f.dot, LV_OBJ_FLAG_HIDDEN);
}

void clear_nodes(View *v) {
  for (auto &f : v->f) {
    lv_anim_del(&f, dot_anim);
    if (f.line) lv_obj_del(f.line);
    if (f.dot) lv_obj_del(f.dot);
    f = Flow();
  }
  for (auto &n : v->n) {
    if (n.ring) lv_obj_del(n.ring);
    if (n.val) lv_obj_del(n.val);
    n = Node();
  }
}

// Knoten und Linien passend zu dem, was Home Assistant kennt (Solar/Batterie koennen fehlen)
void layout(View *v, bool solar, bool batt) {
  clear_nodes(v);
  v->solar = solar;
  v->batt = batt;
  int rows = 1 + (solar ? 1 : 0) + (batt ? 1 : 0);
  const int label = 26;   // Platz fuer den Wert unter jedem Kreis
  int r = (v->h - 16 - rows * label) / (rows * 2);
  r = constrain(r, 18, 56);
  r = min(r, (v->w - 40) / 6);
  if (r < 18) r = 18;
  v->r = r;
  int block = 2 * r + label;
  int top = (v->h - rows * block) / 2;
  if (top < 4) top = 4;
  int y = top + r;
  int mid = v->w / 2, left = max(r + 34, v->w / 6), right = v->w - left;
  if (solar) {
    node_make(v, N_SOLAR, ICON_SUN, mid, y);
    y += block;
  }
  node_make(v, N_GRID, ICON_LIGHTNING, left, y);
  node_make(v, N_HOME, ICON_HOUSE, right, y);
  y += block;
  if (batt) node_make(v, N_BATT, ICON_BATTERY, mid, y);
  for (int i = 0; i < F_COUNT; i++) flow_make(v, i);
}

void refresh(View *v) {
  HaEnergy e;
  bool ok = ha_energy(e);
  if (!ok || !e.ready) {
    clear_nodes(v);
    v->solar = v->batt = false;
    (lv_label_set_text)(v->msg, e.note.empty() ? tr("Energiefluss wird geladen …") : e.note.c_str());
    lv_obj_clear_flag(v->msg, LV_OBJ_FLAG_HIDDEN);
    return;
  }
  lv_obj_add_flag(v->msg, LV_OBJ_FLAG_HIDDEN);
  if (!v->n[N_HOME].on || v->solar != e.has_solar || v->batt != e.has_batt) layout(v, e.has_solar, e.has_batt);

  // Aufteilung der Fluesse genau wie in Home Assistant (inferConsumption in data/energy.ts, Apache-2.0):
  // Netz, das das Haus nicht braucht, laedt die Batterie; dann Solar -> Batterie, Solar -> Netz, Batterie -> Netz,
  // Netz -> Batterie; den Verbrauch decken der Reihe nach Solar, Batterie, Netz.
  float solar = e.solar, imp = e.grid_in, exp = e.grid_out, dis = e.batt_out, chg = e.batt_in;
  float used = e.has_home ? e.home : imp + solar + dis - exp - chg;
  float home = max(0.0f, used);
  float sol_r = solar, imp_r = imp, exp_r = exp, dis_r = dis, chg_r = chg, home_r = home;
  float g_b = max(0.0f, min(chg_r, imp_r - home_r));
  chg_r -= g_b;
  imp_r -= g_b;
  float s_b = min(sol_r, chg_r);
  chg_r -= s_b;
  sol_r -= s_b;
  float s_g = min(sol_r, exp_r);
  exp_r -= s_g;
  sol_r -= s_g;
  float b_g = min(dis_r, exp_r);
  dis_r -= b_g;
  float g_b2 = min(imp_r, chg_r);
  g_b += g_b2;
  imp_r -= g_b2;
  float s_h = min(home_r, sol_r);
  home_r -= s_h;
  float b_h = min(dis_r, home_r);
  home_r -= b_h;
  float g_h = min(home_r, imp_r);

  flow_set(v->f[F_SOLAR_HOME], s_h, 1, C_AMBER);
  flow_set(v->f[F_SOLAR_GRID], s_g, 1, C_AMBER);
  flow_set(v->f[F_SOLAR_BATT], s_b, 1, C_AMBER);
  flow_set(v->f[F_GRID_HOME], g_h, 1, C_BLUE);
  flow_set(v->f[F_BATT_HOME], b_h, 1, C_GREEN);
  if (g_b >= b_g) flow_set(v->f[F_GRID_BATT], g_b, 1, C_BLUE);
  else flow_set(v->f[F_GRID_BATT], b_g, -1, C_GREEN);

  if (v->n[N_SOLAR].on) (lv_label_set_text)(v->n[N_SOLAR].val, ha_power_text(solar).c_str());
  if (v->n[N_GRID].on) {
    // Bezug ohne Vorzeichen, Einspeisung mit Pfeil nach links
    std::string t = exp > 5 ? std::string("\xE2\x86\x90 ") + ha_power_text(exp) : ha_power_text(imp);
    (lv_label_set_text)(v->n[N_GRID].val, t.c_str());
    lv_obj_set_style_border_color(v->n[N_GRID].ring, exp > 5 ? C_AMBER : C_BLUE, 0);
    lv_obj_set_style_text_color(v->n[N_GRID].icon, exp > 5 ? C_AMBER : C_BLUE, 0);
  }
  if (v->n[N_HOME].on) (lv_label_set_text)(v->n[N_HOME].val, ha_power_text(home).c_str());
  if (v->n[N_BATT].on) {
    std::string t = ha_power_text(dis > chg ? dis : chg);
    if (e.soc >= 0) t = std::to_string(e.soc) + "\xE2\x80\xAF% \xC2\xB7 " + t;
    (lv_label_set_text)(v->n[N_BATT].val, t.c_str());
    lv_obj_set_style_border_color(v->n[N_BATT].ring, e.soc >= 0 && e.soc < 15 ? C_RED : C_GREEN, 0);
  }
}

}  // namespace

void ui_energy_reset() {
  if (!s_v) return;
  for (auto &f : s_v->f) lv_anim_del(&f, dot_anim);
  delete s_v;
  s_v = nullptr;
}

void ui_energy_tile(lv_obj_t *tile, int w, int h) {
  ui_energy_reset();   // je Seite nur eine
  View *v = s_v = new View();
  v->root = tile;
  v->w = w;
  v->h = h;
  v->msg = ui_label(tile, "Energiefluss wird geladen …", F_SMALL, C_TEXT2);
  lv_label_set_long_mode(v->msg, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(v->msg, w - 32);
  lv_obj_set_style_text_align(v->msg, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_center(v->msg);
  refresh(v);
  v->ver = ha_version();
  v->last = millis();
}

void ui_energy_update() {
  if (!s_v) return;
  uint32_t ver = ha_version();
  if (ver == s_v->ver && millis() - s_v->last < 3000) return;
  if (millis() - s_v->last < 500) return;   // hoechstens zweimal je Sekunde neu rechnen
  s_v->ver = ver;
  s_v->last = millis();
  refresh(s_v);
}
