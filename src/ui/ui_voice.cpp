// Einblendung des Sprachassistenten: erscheint, sobald das Aufweckwort erkannt ist, zeigt "Ich höre …", den
// verstandenen Satz und die Antwort, verschwindet danach von selbst. Antippen bricht ab.
#include "../app_config.h"
#include "ui_internal.h"
#include "theme.h"
#include "../voice.h"
#include <Arduino.h>

#if WITH_VOICE
namespace {
lv_obj_t *s_ov = nullptr, *s_ring = nullptr, *s_icon = nullptr, *s_title = nullptr, *s_heard = nullptr, *s_reply = nullptr;
uint32_t s_seen = 0;

void on_delete(lv_event_t *) { s_ov = s_ring = s_icon = s_title = s_heard = s_reply = nullptr; }
void on_click(lv_event_t *) { voice_cancel(); }

void build() {
  s_ov = lv_obj_create(lv_layer_top());
  ui_plain(s_ov);
  lv_obj_set_size(s_ov, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_bg_color(s_ov, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(s_ov, LV_OPA_70, 0);
  lv_obj_add_flag(s_ov, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(s_ov, on_click, LV_EVENT_CLICKED, nullptr);
  lv_obj_add_event_cb(s_ov, on_delete, LV_EVENT_DELETE, nullptr);

  lv_obj_t *card = lv_obj_create(s_ov);
  ui_plain(card);
  lv_obj_add_flag(card, LV_OBJ_FLAG_EVENT_BUBBLE);
  lv_obj_set_size(card, 760, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_color(card, C_CARD, 0);
  lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(card, 26, 0);
  lv_obj_set_style_border_width(card, 1, 0);
  lv_obj_set_style_border_color(card, C_LINE, 0);
  lv_obj_set_style_pad_all(card, 30, 0);
  lv_obj_set_style_pad_row(card, 14, 0);
  lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(card, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_center(card);

  s_ring = lv_obj_create(card);
  ui_plain(s_ring);
  lv_obj_set_size(s_ring, 96, 96);
  lv_obj_set_style_radius(s_ring, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(s_ring, LV_OPA_COVER, 0);
  lv_obj_set_style_shadow_width(s_ring, 40, 0);
  lv_obj_set_style_shadow_opa(s_ring, LV_OPA_50, 0);
  s_icon = ui_icon(s_ring, ICON_BROADCAST, F_ICON_L, C_INK);
  lv_obj_center(s_icon);

  s_title = ui_label(card, "", F_TITLE, C_TEXT);
  s_heard = ui_label(card, "", F_BODY, C_TEXT2);
  lv_label_set_long_mode(s_heard, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(s_heard, lv_pct(100));
  lv_obj_set_style_text_align(s_heard, LV_TEXT_ALIGN_CENTER, 0);
  s_reply = ui_label(card, "", F_TITLE, C_TEXT);
  lv_label_set_long_mode(s_reply, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(s_reply, lv_pct(100));
  lv_obj_set_style_text_align(s_reply, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_t *hint = ui_label(card, "Antippen zum Abbrechen", F_SMALL, C_TEXT3);
  (void)hint;
}
}  // namespace

void ui_voice_tick() {
  uint32_t v = voice_version();
  if (v == s_seen && !s_ov) return;
  if (v == s_seen) return;
  s_seen = v;
  VoiceInfo i = voice_info();
  bool show = i.state == VOICE_LISTEN || i.state == VOICE_THINK || i.state == VOICE_SPEAK || i.state == VOICE_ERROR;
  if (!show) {
    if (s_ov) lv_obj_del_async(s_ov);
    return;
  }
  if (!s_ov) {
    ui_saver_stop();                // Ruhezustand beenden: der Assistent soll zu sehen sein
    lv_disp_trig_activity(nullptr);
    build();
  }
  lv_color_t col = i.state == VOICE_ERROR ? C_RED : i.state == VOICE_LISTEN ? C_BLUE : i.state == VOICE_SPEAK ? C_GREEN : C_AMBER;
  lv_obj_set_style_bg_color(s_ring, col, 0);
  lv_obj_set_style_shadow_color(s_ring, col, 0);
  lv_label_set_text(s_icon, i.state == VOICE_ERROR ? ICON_WARNING : i.state == VOICE_SPEAK ? ICON_SPEAKER : ICON_BROADCAST);
  lv_label_set_text(s_title, i.state == VOICE_LISTEN ? "Ich höre …" : i.state == VOICE_THINK ? "Einen Moment …"
                             : i.state == VOICE_ERROR ? "Das hat nicht geklappt" : "");
  if (i.state == VOICE_SPEAK) lv_obj_add_flag(s_title, LV_OBJ_FLAG_HIDDEN);
  else lv_obj_clear_flag(s_title, LV_OBJ_FLAG_HIDDEN);
  std::string heard = i.heard.empty() ? std::string() : "„" + i.heard + "“";
  (lv_label_set_text)(s_heard, heard.c_str());
  (lv_label_set_text)(s_reply, i.state == VOICE_ERROR ? i.error.c_str() : i.reply.c_str());
  if (i.state == VOICE_ERROR) lv_obj_set_style_text_font(s_reply, F_BODY, 0);
  else lv_obj_set_style_text_font(s_reply, F_TITLE, 0);
}
#else
void ui_voice_tick() {}
#endif
