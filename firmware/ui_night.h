// Orologio tenue di notte (design/notte/SPEC_NOTTE.md §4). Con il mutex LVGL preso.
#pragma once

#include <lvgl.h>

lv_obj_t *night_panel_create(lv_obj_t *scr);
void night_panel_shown();   // appena mostrato: rilegge subito il meteo
void night_panel_update();  // ogni 100 ms mentre è visibile
