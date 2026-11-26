// Startbildschirm des HA Display (Entwurf "Bootscreen – grosses Panel 1024 x 600" des Nutzers, 2026-11-26):
// Logo-Kachel in zwei Ringen, Schriftzug "open-simple-HA / DISPLAY", Fortschrittsbalken mit Statuszeile, vier
// Schritte (WLAN, Home Assistant, Geraete, Oberflaeche) und die Firmware-Version.
// Der Fortschritt ist echt: Die Schritte werden abgehakt, wenn WLAN bzw. Home Assistant wirklich verbunden sind –
// jeweils mit Zeitgrenze, damit der Bildschirm ohne WLAN/HA nicht haengen bleibt. Liegt auf lv_layer_sys() ueber
// allem, wird danach geloescht (kein Speicher bleibt belegt). Antippen ueberspringt.
#include "ui.h"
#include "../app_config.h"
#include "theme.h"
#include "../ha.h"
#include "../net.h"
#include "../settings.h"
#include <Arduino.h>

#if HA_DISPLAY

namespace {

const lv_color_t BOOT_BG = lv_color_hex(0x07090B);
const uint32_t ACCENT = 0x3C8DFF;

struct Step {
  lv_obj_t *dot = nullptr, *check = nullptr, *label = nullptr;
};
struct Boot {
  lv_obj_t *root = nullptr, *status = nullptr, *pct = nullptr, *fill = nullptr;
  Step steps[4];
  float shown = 0;          // angezeigter Fortschritt 0..100
  int target = 0;           // Ziel laut echtem Stand
  int phase = 0;            // 0 WLAN, 1 Home Assistant, 2 Geraete, 3 Oberflaeche, 4 fertig
  uint32_t phase_ms = 0, done_ms = 0, last_ms = 0;
  bool in_setup = true;     // solange setup() laeuft, kommt der Fortschritt von ui_boot_step()
  bool closing = false;     // Loeschen ist schon angestossen
};
Boot *s_b = nullptr;

const char *BOOT_STATUS[4] = {"WLAN verbinden …", "Mit Home Assistant verbinden …", "Geräte und Entitäten laden …",
                         "Oberfläche starten …"};
const char *BOOT_LABELS[4] = {"WLAN", "Home Assistant", "Geräte", "Oberfläche"};
const int PHASE_END[4] = {20, 50, 85, 100};

lv_obj_t *box(lv_obj_t *parent, int w, int h) {
  lv_obj_t *o = lv_obj_create(parent);
  ui_plain(o);
  lv_obj_set_size(o, w, h);
  return o;
}

lv_obj_t *ring(lv_obj_t *parent, int d, uint32_t color) {
  lv_obj_t *o = box(parent, d, d);
  lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_border_width(o, 1, 0);
  lv_obj_set_style_border_color(o, lv_color_hex(color), 0);
  lv_obj_center(o);
  return o;
}

// Linienzug aus dem SVG des Entwurfs (Koordinaten im 24er-Raster, auf 78 px vergroessert)
lv_obj_t *path(lv_obj_t *parent, const lv_point_t *pts, int n, int width, lv_color_t col) {
  lv_obj_t *l = lv_line_create(parent);
  lv_line_set_points(l, pts, n);
  lv_obj_set_style_line_width(l, width, 0);
  lv_obj_set_style_line_color(l, col, 0);
  lv_obj_set_style_line_rounded(l, true, 0);
  return l;
}

#define P(x, y) {(lv_coord_t)((x)*3.25f + 0.5f), (lv_coord_t)((y)*3.25f + 0.5f)}
const lv_point_t STAND_H[] = {P(8, 21), P(16, 21)};
const lv_point_t STAND_V[] = {P(12, 17), P(12, 21)};
const lv_point_t ROOF[] = {P(7.5, 12.5), P(12, 8.6), P(16.5, 12.5)};
const lv_point_t HOUSE[] = {P(9.2, 11.2), P(9.2, 14.5), P(14.8, 14.5), P(14.8, 11.2)};
#undef P
const lv_point_t BOOT_CHECK[] = {{2, 7}, {5, 10}, {12, 4}};

void set_phase_look() {
  Boot *b = s_b;
  for (int i = 0; i < 4; i++) {
    bool done = i < b->phase, active = i == b->phase;
    if (done) {
      lv_obj_add_flag(b->steps[i].dot, LV_OBJ_FLAG_HIDDEN);
      lv_obj_clear_flag(b->steps[i].check, LV_OBJ_FLAG_HIDDEN);
    } else {
      lv_obj_clear_flag(b->steps[i].dot, LV_OBJ_FLAG_HIDDEN);
      lv_obj_add_flag(b->steps[i].check, LV_OBJ_FLAG_HIDDEN);
      lv_obj_set_style_bg_color(b->steps[i].dot, lv_color_hex(active ? ACCENT : 0x3A444E), 0);
      lv_obj_set_style_shadow_width(b->steps[i].dot, active ? 8 : 0, 0);
    }
    lv_obj_set_style_text_color(b->steps[i].label, done || active ? C_TEXT : C_TEXT2, 0);
  }
  lv_label_set_text(b->status, b->phase >= 4 ? "Bereit" : BOOT_STATUS[b->phase]);
}

void paint() {
  Boot *b = s_b;
  int p = (int)(b->shown + 0.5f);
  char t[12];
  snprintf(t, sizeof(t), "%d\xE2\x80\xAF%%", p);
  (lv_label_set_text)(b->pct, t);
  lv_obj_set_width(b->fill, LV_MAX(0, 480 * p / 100));
  lv_color_t c = p >= 100 ? C_GREEN : lv_color_hex(ACCENT);
  lv_obj_set_style_bg_color(b->fill, c, 0);
  lv_obj_set_style_shadow_color(b->fill, c, 0);
}

void on_delete(lv_event_t *) {
  delete s_b;
  s_b = nullptr;
}
void on_click(lv_event_t *) {   // Antippen: ueberspringen
  if (s_b && !s_b->in_setup && !s_b->closing) {
    s_b->closing = true;
    lv_obj_del_async(s_b->root);
  }
}

}  // namespace

bool ui_boot_active() { return s_b != nullptr; }

void ui_boot_show() {
  if (s_b) return;
  Boot *b = s_b = new Boot();
  lv_obj_t *r = b->root = box(lv_layer_sys(), LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(r, BOOT_BG, 0);
  lv_obj_set_style_bg_opa(r, LV_OPA_COVER, 0);
  lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);   // faengt Beruehrungen ab, solange der Start laeuft
  lv_obj_add_event_cb(r, on_click, LV_EVENT_CLICKED, nullptr);
  lv_obj_add_event_cb(r, on_delete, LV_EVENT_DELETE, nullptr);

  // Logo: zwei Ringe, Fadenkreuz, Kachel mit Monitor-und-Haus-Symbol
  lv_obj_t *logo = box(r, 280, 280);
  lv_obj_align(logo, LV_ALIGN_TOP_MID, 0, 56);
  ring(logo, 280, 0x161A1F);
  ring(logo, 200, 0x1C2228);
  lv_obj_t *vl = box(logo, 1, 280), *hl = box(logo, 280, 1);
  for (lv_obj_t *l : {vl, hl}) {
    lv_obj_set_style_bg_color(l, lv_color_hex(0x12161A), 0);
    lv_obj_set_style_bg_opa(l, LV_OPA_COVER, 0);
    lv_obj_center(l);
  }
  lv_obj_t *tile = box(logo, 136, 136);
  lv_obj_set_style_radius(tile, 36, 0);
  lv_obj_set_style_bg_color(tile, lv_color_hex(ACCENT), 0);
  lv_obj_set_style_bg_opa(tile, LV_OPA_COVER, 0);
  lv_obj_set_style_shadow_width(tile, 56, 0);
  lv_obj_set_style_shadow_color(tile, lv_color_hex(ACCENT), 0);
  lv_obj_set_style_shadow_opa(tile, 85, 0);   // "55" im Entwurf = 33 %
  lv_obj_center(tile);
  lv_obj_t *ic = box(tile, 78, 78);
  lv_obj_center(ic);
  lv_obj_t *mon = box(ic, 65, 46);   // Monitor: 20 x 14 Einheiten, Ecken 3, Strich 1,8
  lv_obj_set_pos(mon, 7, 10);
  lv_obj_set_style_radius(mon, 10, 0);
  lv_obj_set_style_border_width(mon, 6, 0);
  lv_obj_set_style_border_color(mon, BOOT_BG, 0);
  path(ic, STAND_H, 2, 6, BOOT_BG);
  path(ic, STAND_V, 2, 6, BOOT_BG);
  path(ic, ROOF, 3, 5, BOOT_BG);
  path(ic, HOUSE, 4, 5, BOOT_BG);

  // Schriftzug
  lv_obj_t *title = box(r, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(title, LV_FLEX_FLOW_ROW);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 344);
  lv_obj_t *t1 = lv_label_create(title);
  (lv_label_set_text)(t1, "open-simple-");
  lv_obj_set_style_text_font(t1, F_BIG, 0);
  lv_obj_set_style_text_color(t1, C_TEXT, 0);
  lv_obj_t *t2 = lv_label_create(title);
  (lv_label_set_text)(t2, "HA");
  lv_obj_set_style_text_font(t2, F_BIG, 0);
  lv_obj_set_style_text_color(t2, lv_color_hex(ACCENT), 0);
  lv_obj_t *sub = lv_label_create(r);
  (lv_label_set_text)(sub, "DISPLAY");
  lv_obj_set_style_text_font(sub, F_SMALL, 0);
  lv_obj_set_style_text_color(sub, C_TEXT2, 0);
  lv_obj_set_style_text_letter_space(sub, 4, 0);
  lv_obj_align(sub, LV_ALIGN_TOP_MID, 2, 398);

  // Fortschritt
  lv_obj_t *prog = box(r, 480, 40);
  lv_obj_align(prog, LV_ALIGN_TOP_MID, 0, 452);
  b->status = ui_label(prog, BOOT_STATUS[0], F_SMALL, C_TEXT2);
  lv_obj_align(b->status, LV_ALIGN_TOP_LEFT, 0, 0);
  b->pct = ui_label(prog, "", F_SMALL, C_TEXT);
  lv_obj_align(b->pct, LV_ALIGN_TOP_RIGHT, 0, 0);
  lv_obj_t *track = box(prog, 480, 8);
  lv_obj_align(track, LV_ALIGN_BOTTOM_LEFT, 0, 0);
  lv_obj_set_style_radius(track, 4, 0);
  lv_obj_set_style_bg_color(track, lv_color_hex(0x1C2228), 0);
  lv_obj_set_style_bg_opa(track, LV_OPA_COVER, 0);
  b->fill = box(prog, 0, 8);
  lv_obj_align(b->fill, LV_ALIGN_BOTTOM_LEFT, 0, 0);
  lv_obj_set_style_radius(b->fill, 4, 0);
  lv_obj_set_style_bg_opa(b->fill, LV_OPA_COVER, 0);
  lv_obj_set_style_shadow_width(b->fill, 14, 0);
  lv_obj_set_style_shadow_opa(b->fill, LV_OPA_70, 0);

  // Schritte
  lv_obj_t *row = box(r, LV_SIZE_CONTENT, 22);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(row, 26, 0);
  lv_obj_align(row, LV_ALIGN_TOP_MID, 0, 518);
  for (int i = 0; i < 4; i++) {
    lv_obj_t *it = box(row, LV_SIZE_CONTENT, 22);
    lv_obj_set_flex_flow(it, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(it, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(it, 8, 0);
    lv_obj_t *mark = box(it, 14, 14);
    b->steps[i].dot = box(mark, 8, 8);
    lv_obj_set_style_radius(b->steps[i].dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(b->steps[i].dot, LV_OPA_COVER, 0);
    lv_obj_set_style_shadow_color(b->steps[i].dot, lv_color_hex(ACCENT), 0);
    lv_obj_center(b->steps[i].dot);
    b->steps[i].check = path(mark, BOOT_CHECK, 3, 2, C_GREEN);
    b->steps[i].label = ui_label(it, BOOT_LABELS[i], F_SMALL, C_TEXT2);
  }

  char v[40];
  snprintf(v, sizeof(v), "Firmware %s", FW_VERSION);
  lv_obj_t *fw = ui_label(r, "", F_SMALL, C_TEXT2);
  (lv_label_set_text)(fw, v);
  lv_obj_align(fw, LV_ALIGN_BOTTOM_MID, 0, -20);

  b->phase_ms = b->last_ms = millis();
  set_phase_look();
  paint();
}

// Waehrend setup(): Fortschritt innerhalb des ersten Abschnitts (0..18 %) setzen und sofort zeichnen
void ui_boot_step(int pct) {
  if (!s_b) return;
  s_b->shown = LV_CLAMP(0, pct, 18);
  paint();
  lv_timer_handler();
}

void ui_boot_tick() {
  Boot *b = s_b;
  if (!b || b->closing) return;
  uint32_t now = millis();
  if (b->in_setup) {   // erster Aufruf aus loop(): ab jetzt zaehlt der echte Stand
    b->in_setup = false;
    b->phase_ms = now;
  }
  if (now - b->last_ms < 30) return;
  b->last_ms = now;
  uint32_t age = now - b->phase_ms;
  bool next = false;
  switch (b->phase) {
    case 0:   // WLAN: verbunden, nicht eingerichtet (dann laeuft das Einrichtungs-WLAN) oder nach 12 s weiter
      next = net_connected() || g_settings.wifi_ssid.isEmpty() || age > 12000;
      break;
    case 1: {   // Home Assistant: verbunden, ausgeschaltet/nicht eingerichtet, ohne WLAN oder nach 8 s weiter
      HaInfo hi = ha_info();
      next = hi.connected || !hi.on || !hi.configured || !net_connected() || age > 8000;
      break;
    }
    case 2: {   // Geraete: Zustaende der Kacheln sind da (oder es gibt keine) – spaetestens nach 3 s
      HaInfo hi = ha_info();
      next = age > 500 && (!hi.connected || hi.entities > 0 || age > 3000);
      break;
    }
    case 3:
      next = b->shown >= 99.5f;
      break;
    default:
      break;
  }
  if (b->phase < 4) {
    // Ziel: Ende des Abschnitts, wenn er erledigt ist; sonst langsam darauf zu kriechen (nie ganz erreichen)
    int end = PHASE_END[b->phase], start = b->phase ? PHASE_END[b->phase - 1] : 0;
    float creep = start + (end - start - 1) * (1.0f - 1.0f / (1.0f + age / 2500.0f));
    float goal = next || b->phase == 3 ? end : creep;
    float step = b->phase == 3 ? 1.6f : 2.5f;
    if (b->shown < goal) b->shown = LV_MIN(goal, b->shown + step);
    if (next && b->shown >= end - 0.01f) {
      b->phase++;
      b->phase_ms = now;
      if (b->phase == 4) b->done_ms = now;
      set_phase_look();
    }
    paint();
  } else if (now - b->done_ms > 500) {
    b->closing = true;
    lv_obj_del_async(b->root);   // fertig: "Bereit" kurz zeigen, dann die Oberflaeche freigeben
  }
}

#else
bool ui_boot_active() { return false; }
void ui_boot_show() {}
void ui_boot_step(int) {}
void ui_boot_tick() {}
#endif
