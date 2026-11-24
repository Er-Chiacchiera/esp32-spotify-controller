// Orologio tenue di notte (design/notte/SPEC_NOTTE.md §4): ora, data e una riga su domani, ambra su nero,
// senza barra laterale. Quando si accende lo decide night.cpp; ui.cpp lo mostra al posto della Home.
#include "ui_night.h"

#include <Arduino.h>
#include <time.h>
#include "ui_common.h"
#include "weather.h"

#define DEG "\xC2\xB0"

static lv_obj_t *panel, *group, *time_label, *date_label, *row;
static lv_obj_t *wx_icon, *wx_label, *rain_box, *rain_label, *sun_spacer, *sun_icon, *sun_label;
static int shown_pos = -1;
static uint32_t row_ms = 0;
static bool row_due = true;

static const uint32_t WEATHER_MAX_AGE_S = 6 * 3600;  // dato più vecchio di 6 ore: niente riga di domani

lv_obj_t *night_panel_create(lv_obj_t *scr)
{
  panel = ui_make_panel(scr);
  lv_obj_set_style_bg_color(panel, COL_RAIL, 0);  // #000000
  lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, 0);

  // Gruppo che si sposta ogni 10 minuti (§4.3)
  group = lv_obj_create(panel);
  lv_obj_remove_style_all(group);
  lv_obj_set_size(group, 800, 480);
  lv_obj_clear_flag(group, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

  // Ora a y 128 alta 120: il carattere ha la riga di 81 px, quindi la label scende di 19 (come la Home)
  time_label = ui_make_label(group, &font_clock_112, COL_NIGHT_1, "");
  lv_obj_set_width(time_label, 800);
  lv_obj_set_style_text_align(time_label, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_pos(time_label, 0, 128 + 19);

  date_label = ui_make_line_label(group, &font_it_20, COL_NIGHT_2, 0, 260, 800);
  lv_obj_set_style_text_align(date_label, LV_TEXT_ALIGN_CENTER, 0);

  // Riga di domani a y 316 alta 28, centrata, 12 px fra gli elementi (§4)
  row = lv_obj_create(group);
  lv_obj_remove_style_all(row);
  lv_obj_set_size(row, LV_SIZE_CONTENT, 28);
  lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(row, 12, 0);
  lv_obj_align(row, LV_ALIGN_TOP_MID, 0, 316);
  wx_icon = ui_make_label(row, &font_ic_28, COL_NIGHT_2, "");
  wx_label = ui_make_label(row, &font_it_20, COL_NIGHT_2, "");
  // Goccia 20 + 4 px + percentuale
  rain_box = lv_obj_create(row);
  lv_obj_remove_style_all(rain_box);
  lv_obj_set_size(rain_box, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_clear_flag(rain_box, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_flex_flow(rain_box, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(rain_box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(rain_box, 4, 0);
  ui_make_label(rain_box, &font_ic_20, COL_NIGHT_2, IC_DROP);
  rain_label = ui_make_label(rain_box, &font_it_20, COL_NIGHT_2, "");
  // 12 px in più prima del sole: un elemento vuoto fra due spazi da 12
  sun_spacer = lv_obj_create(row);
  lv_obj_remove_style_all(sun_spacer);
  lv_obj_set_size(sun_spacer, 0, 1);
  sun_icon = ui_make_label(row, &font_ic_28, COL_NIGHT_2, IC_SUN);
  sun_label = ui_make_label(row, &font_it_20, COL_NIGHT_2, "");
  return panel;
}

// Riga di domani (dopo mezzanotte e fino all'alba: del giorno appena iniziato, "Oggi")
static void update_row(time_t now)
{
  Weather *w = (Weather *)heap_caps_malloc(sizeof(Weather), MALLOC_CAP_SPIRAM);
  if (!w) return;
  weather_get(w);
  bool show = w->valid && !w->no_location && w->updated && now - w->updated < (time_t)WEATHER_MAX_AGE_S;
  int di = show ? weather_day_index(*w, now) : -1;
  if (di < 0) show = false;
  if (show) {
    struct tm t;
    localtime_r(&now, &t);
    int m = t.tm_hour * 60 + t.tm_min;
    bool before_dawn = w->days[di].sunrise >= 0 && m < w->days[di].sunrise;
    int k = before_dawn ? di : di + 1;
    if (k >= WEATHER_DAYS) {
      show = false;
    } else {
      const WeatherDay &d = w->days[k];
      ui_set_text_raw(wx_icon, weather_icon(d.code, true));
      ui_set_text(wx_label, "%s %d" DEG "/%d" DEG, before_dawn ? "Oggi" : "Domani", d.tmin, d.tmax);
      bool wet = d.rain >= 20;
      ui_set_hidden(rain_box, !wet);
      if (wet) ui_set_text(rain_label, "%d%%", d.rain);
      bool sun = d.sunrise >= 0;
      ui_set_hidden(sun_spacer, !sun);
      ui_set_hidden(sun_icon, !sun);
      ui_set_hidden(sun_label, !sun);
      if (sun) ui_set_text(sun_label, "alba %d:%02d", d.sunrise / 60, d.sunrise % 60);
    }
  }
  ui_set_hidden(row, !show);
  heap_caps_free(w);
}

void night_panel_update()
{
  time_t now = time(nullptr);
  if (now < 1700000000) {
    ui_set_text_raw(time_label, "--:--");
    ui_set_text_raw(date_label, "");
    ui_set_hidden(row, true);
    return;
  }
  struct tm t;
  localtime_r(&now, &t);
  // Senza zero davanti all'ora: "2:05" (§4)
  ui_set_text(time_label, "%d:%02d", t.tm_hour, t.tm_min);
  ui_set_text(date_label, "%s %d %s", GIORNI[t.tm_wday], t.tm_mday, MESI[t.tm_mon]);
  // La riga si rilegge ogni 30 s: meteo nuovo, dato invecchiato, passaggio a "Oggi" a mezzanotte
  if (row_due || millis() - row_ms >= 30 * 1000) {
    update_row(now);
    row_due = false;
    row_ms = millis();
  }
  // Ogni 10 minuti una delle 9 posizioni, in ordine: x -12/0/+12, y -8/0/+8 (§4.3)
  int pos = (int)((now / 600) % 9);
  if (pos != shown_pos) {
    shown_pos = pos;
    lv_obj_set_pos(group, (pos % 3 - 1) * 12, (pos / 3 - 1) * 8);
  }
}

void night_panel_shown()
{
  row_due = true;  // riga di domani ricalcolata subito
}
