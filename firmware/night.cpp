// Schermo di notte: quando l'orologio tenue va acceso (SPEC_NOTTE §2) e la scelta di Impostazioni (§6).
#include "night.h"

#include <Arduino.h>
#include <Preferences.h>
#include "computer.h"
#include "lvgl_v8_port.h"
#include "spotify.h"
#include "weather.h"

static const uint32_t NIGHT_AFTER_MS = 2 * 60 * 1000;  // come la luce al 15% (DIM_AFTER_MS)
static const int FALLBACK_DUSK = 20 * 60, FALLBACK_DAWN = 7 * 60;  // senza meteo: dalle 20:00 alle 7:00

static volatile bool enabled = true;
static volatile bool clock_on = false;
static bool forced = false;          // NOTTE ORA
static uint32_t forced_touch_ms = 0; // ultimo tocco al momento di NOTTE ORA: un tocco nuovo la chiude

// Condizioni lette dal loop (§2), per night_update() e per il comando NOTTE
static bool cond_night = false, cond_mac_idle = true, cond_no_music = true;
static const char *mac_why = "", *night_why = "";

void night_init()
{
  Preferences p;
  p.begin("notte", true);
  enabled = p.getBool("orologio", true);
  p.end();
}

bool night_clock_enabled() { return enabled; }

void night_set_clock_enabled(bool on)
{
  if (on == enabled) return;
  enabled = on;
  Preferences p;
  p.begin("notte", false);
  p.putBool("orologio", on);
  p.end();
}

bool night_clock_on() { return clock_on; }

bool night_is_night(time_t now)
{
  if (now < 1700000000) {  // ora non ancora arrivata
    night_why = "ora non sincronizzata";
    return false;
  }
  struct tm t;
  localtime_r(&now, &t);
  int m = t.tm_hour * 60 + t.tm_min;
  int dawn = FALLBACK_DAWN, dusk = FALLBACK_DUSK;
  night_why = "senza meteo, dalle 20:00 alle 7:00";
  Weather *w = (Weather *)heap_caps_malloc(sizeof(Weather), MALLOC_CAP_SPIRAM);
  if (w) {
    weather_get(w);
    int di = w->valid ? weather_day_index(*w, now) : -1;
    if (di >= 0 && w->days[di].sunrise >= 0 && w->days[di].sunset > w->days[di].sunrise) {
      dawn = w->days[di].sunrise, dusk = w->days[di].sunset;
      night_why = "alba e tramonto del meteo";
    }
    heap_caps_free(w);
  }
  return m < dawn || m >= dusk;
}

// Mac non in uso: non raggiungibile (anche mai avviato), in stop, oppure coperchio chiuso (luce -1)
static bool mac_idle()
{
  ComputerStatus *c = (ComputerStatus *)heap_caps_malloc(sizeof(ComputerStatus), MALLOC_CAP_SPIRAM);
  if (!c) return true;
  computer_get(c);
  bool idle = true;
  if (!c->ever) mac_why = "mai sentito";
  else if (!computer_reachable(*c)) mac_why = "non raggiungibile";
  else if (c->asleep) mac_why = "in stop";
  else if (c->light < 0) mac_why = "coperchio chiuso";
  else idle = false, mac_why = "in uso";
  heap_caps_free(c);
  return idle;
}

// Niente musica: Spotify non pronto o fermo per il blocco, oppure il lettore non suona
static bool no_music()
{
  SpotifyStatus sp;
  spotify_get_status(&sp);
  if (sp.state != SP_READY || sp.blocked_until) return true;
  PlayerState *p = (PlayerState *)heap_caps_malloc(sizeof(PlayerState), MALLOC_CAP_SPIRAM);
  if (!p) return true;
  spotify_get_player(p);
  bool quiet = !p->has_playback || !p->is_playing;
  heap_caps_free(p);
  return quiet;
}

bool night_update(uint32_t idle_ms)
{
  static uint32_t checked_ms = 0, sun_ms = 0;
  static bool first = true;
  uint32_t now_ms = millis();
  if (first || now_ms - checked_ms >= 1000) {
    cond_mac_idle = mac_idle();
    cond_no_music = no_music();
    checked_ms = now_ms;
  }
  if (first || now_ms - sun_ms >= 60 * 1000) {
    cond_night = night_is_night(time(nullptr));
    sun_ms = now_ms;
  }
  first = false;
  if (forced && lvgl_port_last_touch_ms() != forced_touch_ms) forced = false;  // il tocco chiude la prova
  bool on = forced || (enabled && idle_ms >= NIGHT_AFTER_MS && cond_night && cond_mac_idle && cond_no_music);
  if (on != clock_on) Serial.printf("Schermo di notte: %s\n", on ? "orologio tenue" : "spento");
  clock_on = on;
  return on;
}

void night_serial(const char *args)
{
  while (*args == ' ') args++;
  if (!strcmp(args, "ORA")) {
    forced = true;
    forced_touch_ms = lvgl_port_last_touch_ms();
    Serial.println("NOTTE: orologio tenue acceso fino al primo tocco o a NOTTE FINE");
    return;
  }
  if (!strcmp(args, "FINE")) {
    forced = false;
    Serial.println("NOTTE: prova finita");
    return;
  }
  bool night = night_is_night(time(nullptr));
  Serial.printf("NOTTE: scelta %s, %s; notte %s (%s), Mac %s, musica %s%s\n",
                enabled ? "orologio tenue" : "schermo spento", clock_on ? "orologio acceso" : "orologio spento",
                night ? "s\xC3\xAC" : "no", night_why, mac_why, cond_no_music ? "no" : "s\xC3\xAC",
                forced ? ", prova NOTTE ORA" : "");
}
