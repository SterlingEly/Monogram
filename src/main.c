#include <pebble.h>

// ============================================================
// MONOGRAM — watch side (the whole face is this one file)
//
// What it draws, back to front, on every redraw:
//   1. Background fill.
//   2. Tick ring (copied from Radium 2 in March 2026): minutes on the
//      right half, clockwise from 12; hours on the left half, clockwise
//      from 6. Lit ticks show elapsed time, unlit ticks the rest.
//   3. Optional outer ring: battery on the right half, steps toward the
//      daily goal on the left half, both filling up from 6 o'clock.
//   4. Overlay circle in the center, always visible (Radium 2's
//      shake/art-mode toggle was left out on purpose).
//   5. Time inside the overlay; on rectangular watches also the day
//      above the circle and the date below it. Round watches show no
//      day/date (the digits were meant to fill the circle).
//
// Status: the project is DEFERRED (2026-10-24). The time is drawn with
// a system font as a placeholder. The intended design (40 custom
// monogram digit glyphs, 10 digits x 4 positions, outer digits curved
// to the circle) was never finished; see PROJECT_CONTEXT.md.
//
// Settings arrive from the phone (src/pkjs/config.js) as AppMessage
// keys declared in appinfo.json, and persist as one struct.
// Units: pixels unless noted; angles are degrees clockwise from 12
// o'clock, converted with DEG_TO_TRIGANGLE.
// ============================================================

// Persist key for the MonogramSettings struct. Never change it: a new
// key would make every installed face forget its saved settings.
#define SETTINGS_KEY      1
#define DEFAULT_STEP_GOAL 10000  // steps/day; matches the config slider default
#define RING_GAP          2      // px gap between outer ring and tick radials
#define RING_THICK        6      // outer ring thickness in px

// ============================================================
// SETTINGS
// One struct, saved whole with persist_write_data. The field order and
// sizes are the storage format: adding, removing or reordering fields
// changes what older saved data decodes to.
// Colors are used on color watches only; B&W watches use InvertBW.
// ============================================================
typedef struct {
  // Text (2)
  GColor TimeTextColor;
  GColor DateTextColor;
  // Lit elements (4)
  GColor LitHourColor;
  GColor LitMinuteColor;
  GColor LitBatteryColor;
  GColor LitStepsColor;
  // Unlit elements (4)
  GColor DimHourColor;
  GColor DimMinuteColor;
  GColor DimBatteryColor;
  GColor DimStepsColor;
  // Base (2)
  GColor BackgroundColor;
  GColor OverlayBgColor;
  // Non-color
  int    StepGoal;
  bool   InvertBW;
  bool   ShowRing;
} MonogramSettings;

static MonogramSettings s_settings;

// Factory defaults: white-on-black, minutes a step dimmer than hours on
// color watches so the two halves of the tick ring read apart.
// Note: config.js starts its Date & Day swatch at #aaaaaa while the
// default here is white; see PROJECT_CONTEXT.md "Current state".
static void prv_default_settings(void) {
  s_settings.BackgroundColor = GColorBlack;
  s_settings.OverlayBgColor  = GColorBlack;
#if defined(PBL_COLOR)
  s_settings.TimeTextColor   = GColorWhite;
  s_settings.DateTextColor   = GColorWhite;
  s_settings.LitHourColor    = GColorWhite;
  s_settings.LitMinuteColor  = GColorLightGray;
  s_settings.LitBatteryColor = GColorWhite;
  s_settings.LitStepsColor   = GColorWhite;
  s_settings.DimHourColor    = GColorDarkGray;
  s_settings.DimMinuteColor  = GColorDarkGray;
  s_settings.DimBatteryColor = GColorDarkGray;
  s_settings.DimStepsColor   = GColorDarkGray;
#else
  s_settings.TimeTextColor   = GColorWhite;
  s_settings.DateTextColor   = GColorWhite;
  s_settings.LitHourColor    = GColorWhite;
  s_settings.LitMinuteColor  = GColorWhite;
  s_settings.LitBatteryColor = GColorWhite;
  s_settings.LitStepsColor   = GColorWhite;
  s_settings.DimHourColor    = GColorDarkGray;
  s_settings.DimMinuteColor  = GColorDarkGray;
  s_settings.DimBatteryColor = GColorDarkGray;
  s_settings.DimStepsColor   = GColorDarkGray;
#endif
  s_settings.StepGoal  = DEFAULT_STEP_GOAL;
  s_settings.InvertBW  = false;
  s_settings.ShowRing  = true;
}

static void prv_save_settings(void) {
  persist_write_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

// Defaults first, then overwrite with whatever was saved. On first run
// nothing is stored, the read does nothing and the defaults stand.
static void prv_load_settings(void) {
  prv_default_settings();
  persist_read_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

// ============================================================
// STATE
// ============================================================
static Window *s_window;
static Layer  *s_canvas_layer;   // the whole face is drawn in this one layer

// Latest values from the event handlers; draw_layer only reads them.
static int  s_hour    = 0;       // 0-23
static int  s_minute  = 0;       // 0-59
static int  s_battery = 100;     // percent
static int  s_steps   = 0;       // today's step count (0 without health)

// Text buffers, sized for the longest string each can hold:
static char s_time_buffer[8];    // "23:59" + NUL
static char s_day_buffer[12];    // "WEDNESDAY" + NUL
static char s_date_buffer[10];   // "SEP 30" + NUL

// One reusable triangle path for draw_wedge (rect watches only; round
// watches use graphics_fill_radial). Created in window_load.
static GPoint    s_tri_pts[3];
static GPathInfo s_tri_info = { .num_points = 3, .points = s_tri_pts };
static GPath    *s_tri_path = NULL;

// ============================================================
// HELPERS
// ============================================================
static const char *get_day_name(int wday) {
  static const char *days[] = {
    "SUNDAY","MONDAY","TUESDAY","WEDNESDAY","THURSDAY","FRIDAY","SATURDAY"
  };
  return (wday >= 0 && wday < 7) ? days[wday] : "";
}

static const char *get_month_abbr(int mon) {
  static const char *months[] = {
    "JAN","FEB","MAR","APR","MAY","JUN",
    "JUL","AUG","SEP","OCT","NOV","DEC"
  };
  return (mon >= 0 && mon < 12) ? months[mon] : "";
}

// Fill a thin triangle from the screen center out to `radius`, between
// trig angles a1 and a2. On rectangular screens the triangle runs past
// the edges and is clipped there, so a tick reaches the screen edge at
// every angle. This is how Radium 2 draws rect ticks without arcs.
static void draw_wedge(GContext *ctx, int cx, int cy, int radius,
                       int32_t a1, int32_t a2) {
  s_tri_pts[0] = GPoint(cx, cy);
  s_tri_pts[1] = GPoint(cx + radius * sin_lookup(a1) / TRIG_MAX_RATIO,
                        cy - radius * cos_lookup(a1) / TRIG_MAX_RATIO);
  s_tri_pts[2] = GPoint(cx + radius * sin_lookup(a2) / TRIG_MAX_RATIO,
                        cy - radius * cos_lookup(a2) / TRIG_MAX_RATIO);
  gpath_draw_filled(ctx, s_tri_path);
}

// ============================================================
// DRAW
// ============================================================
// The update proc for the single canvas layer: draws the entire face.
// Uses the unobstructed bounds, so the layout moves up when a Timeline
// Quick View covers the bottom of the screen.
static void draw_layer(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_unobstructed_bounds(layer);
  int w  = bounds.size.w;
  int h  = bounds.size.h;
  int cx = w / 2;
  int cy = h / 2;

#if defined(PBL_ROUND)
  const bool is_round = true;
#else
  const bool is_round = false;
#endif

  // ----------------------------------------------------------
  // EFFECTIVE COLORS
  // B&W watches (aplite, diorite, flint) ignore the 12 color settings
  // and use fixed white/gray on black; InvertBW swaps black and white.
  // Color watches (basalt, chalk, emery, gabbro) use the settings.
  // ----------------------------------------------------------
#if defined(PBL_BW)
  GColor bw_lit    = s_settings.InvertBW ? GColorBlack     : GColorWhite;
  GColor bw_dim    = s_settings.InvertBW ? GColorLightGray : GColorDarkGray;
  GColor col_bg    = s_settings.InvertBW ? GColorWhite     : GColorBlack;
  GColor col_fg    = s_settings.InvertBW ? GColorBlack     : GColorWhite;
  GColor col_hour  = bw_lit;
  GColor col_min   = bw_lit;
  GColor col_batt  = bw_lit;
  GColor col_step  = bw_lit;
  GColor col_dhour = bw_dim;
  GColor col_dmin  = bw_dim;
  GColor col_dbatt = bw_dim;
  GColor col_dstep = bw_dim;
  GColor col_obg   = col_bg;
#else
  GColor col_bg    = s_settings.BackgroundColor;
  GColor col_fg    = s_settings.TimeTextColor;
  GColor col_hour  = s_settings.LitHourColor;
  GColor col_min   = s_settings.LitMinuteColor;
  GColor col_batt  = s_settings.LitBatteryColor;
  GColor col_step  = s_settings.LitStepsColor;
  GColor col_dhour = s_settings.DimHourColor;
  GColor col_dmin  = s_settings.DimMinuteColor;
  GColor col_dbatt = s_settings.DimBatteryColor;
  GColor col_dstep = s_settings.DimStepsColor;
  GColor col_obg   = s_settings.OverlayBgColor;
#endif

  // With the outer ring on, the tick ring is inset by ring + gap.
  bool show_ring = s_settings.ShowRing;
  int inset = show_ring ? (RING_THICK + RING_GAP) : 0;
  GRect tick_rect = GRect(inset, inset, w - 2*inset, h - 2*inset);
  int inner_short = (tick_rect.size.w < tick_rect.size.h)
                    ? tick_rect.size.w : tick_rect.size.h;

  // Radial length of the round tick marks (px), as a fraction of the
  // inset circle's diameter, so it scales with the screen. The /164
  // ratios were carried over from Radium 2 unchanged; their tuning
  // history is not recorded in this repo. Only the round branch draws
  // with this value: rect ticks are clipped wedges (see draw_wedge).
#if defined(PBL_ROUND)
  int tick_thick = (h > 180) ? inner_short * 36 / 164   // gabbro (260 px)
                             : inner_short * 18 / 164;  // chalk (180 px)
#else
  int tick_thick = inner_short * 19 / 164;
#endif

  // Rect wedge length: longer than the screen's half-diagonal is all
  // that matters (the wedge is clipped at the edges).
  int radius = ((w > h) ? w : h) - RING_THICK - 1;

  // Inherited from Radium 2. Every shape below is filled, never
  // stroked, so the stroke width and stroke colors set in this
  // function do not change what is drawn.
  graphics_context_set_stroke_width(ctx, 0);

  // ----------------------------------------------------------
  // BACKGROUND
  // ----------------------------------------------------------
  graphics_context_set_fill_color(ctx, col_bg);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  // ----------------------------------------------------------
  // TICK MARKS
  // Copied from Radium 2 in March 2026. Radium 2 has changed since
  // (per-platform ring and gap geometry, November 2026); those changes
  // were not ported here.
  //
  // Angle layout (degrees from 12 o'clock, clockwise):
  //   Minutes, right half: 12 groups of 5, one group per 15 deg,
  //     starting at 3 deg. Each group spans 9 deg; the 6 deg between
  //     groups stay background.
  //   Hours, left half: 12 slots per 15 deg starting at 183 deg (just
  //     past 6 o'clock), each 9 deg wide. In 24h mode each slot is two
  //     hours: two 3 deg halves with a 3 deg gap between them.
  // ----------------------------------------------------------
  if (!is_round) {
    // RECT (aplite, basalt, diorite, emery, flint): clipped wedges.
    // Color watches draw each 9 deg group solid, then cut four 1 deg
    // background gaps into it to make five 1 deg minute ticks.
    int filled_groups = s_minute / 5;
    int partial_min   = s_minute % 5;

    // Minutes — empty
    graphics_context_set_fill_color(ctx, col_dmin);
    graphics_context_set_stroke_color(ctx, col_dmin);
    for (int g = filled_groups + (partial_min > 0 ? 1 : 0); g < 12; g++) {
      int a = 3 + 15*g;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    graphics_context_set_stroke_color(ctx, col_bg);
    for (int g = filled_groups + (partial_min > 0 ? 1 : 0); g < 12; g++) {
      int base = 3 + 15*g;
      for (int i = 0; i < 4; i++) {
        int gap = base + 2*i + 1;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(gap), DEG_TO_TRIGANGLE(gap + 1));
      }
    }
#endif

    // Minutes — filled
    graphics_context_set_fill_color(ctx, col_min);
    graphics_context_set_stroke_color(ctx, col_min);
    for (int g = 0; g < filled_groups; g++) {
      int a = 3 + 15*g;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    graphics_context_set_stroke_color(ctx, col_bg);
    for (int g = 0; g < filled_groups; g++) {
      int base = 3 + 15*g;
      for (int i = 0; i < 4; i++) {
        int gap = base + 2*i + 1;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(gap), DEG_TO_TRIGANGLE(gap + 1));
      }
    }
#endif

    // Minutes — partial group: draw it unlit with its gaps, then light
    // one tick per elapsed minute. B&W watches have no gaps, so each lit
    // tick is drawn 2 deg wide to stay visible as a solid run.
    if (partial_min > 0) {
      int a = 3 + 15*filled_groups;
      graphics_context_set_fill_color(ctx, col_dmin);
      graphics_context_set_stroke_color(ctx, col_dmin);
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
#if defined(PBL_COLOR)
      graphics_context_set_fill_color(ctx, col_bg);
      graphics_context_set_stroke_color(ctx, col_bg);
      for (int i = 0; i < 4; i++) {
        int gap = a + 2*i + 1;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(gap), DEG_TO_TRIGANGLE(gap + 1));
      }
#endif
      graphics_context_set_fill_color(ctx, col_min);
      graphics_context_set_stroke_color(ctx, col_min);
      for (int i = 0; i < partial_min; i++) {
        int ta = a + 2*i;
#if defined(PBL_BW)
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(ta), DEG_TO_TRIGANGLE(ta + 2));
#else
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(ta), DEG_TO_TRIGANGLE(ta + 1));
#endif
      }
    }

    // Hours, lit through the current hour. 12h: one slot per hour, all
    // 12 lit at 12 o'clock (the `?: 12` turns 0 into 12). 24h: one slot
    // per two hours, each half one hour, so 00:xx lights the first half
    // of slot 0 and 23:xx lights everything.
    // Color watches cut a 1 deg gap at each slot's end and, in 24h, the
    // 3 deg gap between halves; B&W watches skip the cuts.
    bool is_24h = clock_is_24h_style();
    int filled_slots = is_24h ? (s_hour / 2) : ((s_hour % 12) ?: 12);
    int filled_half  = s_hour % 2;

    graphics_context_set_fill_color(ctx, col_dhour);
    graphics_context_set_stroke_color(ctx, col_dhour);
    for (int h2 = 0; h2 < 12; h2++) {
      int a = 183 + 15*h2;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    graphics_context_set_stroke_color(ctx, col_bg);
    for (int h2 = 0; h2 < 12; h2++) {
      int a = 183 + 15*h2;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 9), DEG_TO_TRIGANGLE(a + 10));
    }
    if (is_24h) {
      for (int h2 = 0; h2 < 12; h2++) {
        int a = 183 + 15*h2 + 3;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
      }
    }
#endif

    graphics_context_set_fill_color(ctx, col_hour);
    graphics_context_set_stroke_color(ctx, col_hour);
    if (!is_24h) {
      for (int h2 = 0; h2 < filled_slots; h2++) {
        int a = 183 + 15*h2;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
      }
    } else {
      for (int h2 = 0; h2 < filled_slots; h2++) {
        int a = 183 + 15*h2;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a),     DEG_TO_TRIGANGLE(a + 3));
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
      }
      if (filled_slots < 12) {
        int a = 183 + 15*filled_slots;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
        if (filled_half == 1) {
          draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
        }
      }
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    graphics_context_set_stroke_color(ctx, col_bg);
    for (int h2 = 0; h2 <= filled_slots && h2 < 12; h2++) {
      int a = 183 + 15*h2;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 9), DEG_TO_TRIGANGLE(a + 10));
    }
    if (is_24h) {
      for (int h2 = 0; h2 <= filled_slots && h2 < 12; h2++) {
        int a = 183 + 15*h2 + 3;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
      }
    }
#endif

  } else {
    // ROUND (chalk, gabbro): true arcs with graphics_fill_radial. Each
    // minute tick is 1 deg wide, 2 deg apart; every group of five
    // skips 5 deg more, so minute i starts at 3 + 2i + 5*(i/5) deg.
    graphics_context_set_fill_color(ctx, col_dmin);
    for (int i = 0; i < 60; i++) {
      int a = 3 + 2*i + 5*(i/5);
      graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                           DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 1));
    }
    graphics_context_set_fill_color(ctx, col_min);
    for (int i = 0; i < s_minute; i++) {
      int a = 3 + 2*i + 5*(i/5);
      graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                           DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 1));
    }
    {
      bool is_24h = clock_is_24h_style();
      int filled_slots = is_24h ? (s_hour / 2) : ((s_hour % 12) ?: 12);
      int filled_half  = s_hour % 2;

      graphics_context_set_fill_color(ctx, col_dhour);
      for (int h2 = 0; h2 < 12; h2++) {
        int a = 183 + 15*h2;
        graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                             DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
      }
      if (is_24h) {
        graphics_context_set_fill_color(ctx, col_bg);
        for (int h2 = 0; h2 < 12; h2++) {
          int a = 183 + 15*h2 + 3;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
        }
      }
      graphics_context_set_fill_color(ctx, col_hour);
      if (!is_24h) {
        for (int h2 = 0; h2 < filled_slots; h2++) {
          int a = 183 + 15*h2;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
        }
      } else {
        for (int h2 = 0; h2 < filled_slots; h2++) {
          int a = 183 + 15*h2;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
        }
        if (filled_slots < 12) {
          int a = 183 + 15*filled_slots;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
          if (filled_half == 1) {
            graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                                 DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
          }
        }
        graphics_context_set_fill_color(ctx, col_bg);
        for (int h2 = 0; h2 <= filled_slots && h2 < 12; h2++) {
          int a = 183 + 15*h2 + 3;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
        }
      }
    }
  }

  // ----------------------------------------------------------
  // INNER GAP STRIP (rect only) — the wedges run to the screen edge,
  // so paint a background frame where the outer ring and its gap go.
  // ----------------------------------------------------------
#if !defined(PBL_ROUND)
  if (show_ring) {
    int strip = RING_THICK + RING_GAP;
    graphics_context_set_fill_color(ctx, col_bg);
    graphics_fill_rect(ctx, GRect(0,         0,         w,     strip), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(0,         h - strip, w,     strip), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(0,         0,         strip, h    ), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(w - strip, 0,         strip, h    ), 0, GCornerNone);
  }
#endif

  // ----------------------------------------------------------
  // OUTER RING: battery (right) + steps (left)
  // Both halves fill upward from 6 o'clock toward 12. Round: two
  // 174 deg arcs (3-177 and 183-357) with 6 deg gaps at 12 and 6.
  // Rect: each half is a path along the screen edge, meant to run
  // bottom (from the center out), side (bottom to top), top (from the
  // corner in). The steps half does this. The battery half's bottom
  // and top runs fill in the opposite direction (bottom from the
  // corner, top from the center); likely a bug, left as found because
  // it changes the look. Listed in PROJECT_CONTEXT.md.
  // Steps show progress toward StepGoal, capped at 100%.
  // ----------------------------------------------------------
  if (show_ring) {
    int step_pct = (s_settings.StepGoal > 0)
      ? (s_steps * 100) / s_settings.StepGoal : 0;
    if (step_pct > 100) step_pct = 100;

    if (is_round) {
      graphics_context_set_fill_color(ctx, col_dbatt);
      graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                           DEG_TO_TRIGANGLE(3),   DEG_TO_TRIGANGLE(177));
      graphics_context_set_fill_color(ctx, col_dstep);
      graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                           DEG_TO_TRIGANGLE(183), DEG_TO_TRIGANGLE(357));
      if (s_battery > 0) {
        graphics_context_set_fill_color(ctx, col_batt);
        graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                             DEG_TO_TRIGANGLE(177 - 174 * s_battery / 100),
                             DEG_TO_TRIGANGLE(177));
      }
      if (step_pct > 0) {
        graphics_context_set_fill_color(ctx, col_step);
        graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                             DEG_TO_TRIGANGLE(183),
                             DEG_TO_TRIGANGLE(183 + 174 * step_pct / 100));
      }
    } else {
      int t      = RING_THICK;
      int gap    = 5;               // px left empty each side of center, top and bottom
      int half_w = cx - gap;        // length of one top/bottom run
      int total  = half_w + h + half_w;  // full path length of one half

      graphics_context_set_fill_color(ctx, col_bg);
      graphics_fill_rect(ctx, GRect(0,   0,   w, t), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(0,   h-t, w, t), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(0,   0,   t, h), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(w-t, 0,   t, h), 0, GCornerNone);

      graphics_context_set_fill_color(ctx, col_dbatt);
      graphics_fill_rect(ctx, GRect(cx+gap, 0,   half_w, t), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(w-t,    0,   t,      h), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(cx+gap, h-t, half_w, t), 0, GCornerNone);
      {
        int filled = total * s_battery / 100;
        graphics_context_set_fill_color(ctx, col_batt);
        if (filled > 0) {
          int seg = (filled < half_w) ? filled : half_w;
          graphics_fill_rect(ctx, GRect(cx+gap+half_w-seg, h-t, seg, t), 0, GCornerNone);
          filled -= seg;
        }
        if (filled > 0) {
          int seg = (filled < h) ? filled : h;
          graphics_fill_rect(ctx, GRect(w-t, h-seg, t, seg), 0, GCornerNone);
          filled -= seg;
        }
        if (filled > 0) {
          int seg = (filled < half_w) ? filled : half_w;
          graphics_fill_rect(ctx, GRect(cx+gap, 0, seg, t), 0, GCornerNone);
        }
      }

      graphics_context_set_fill_color(ctx, col_dstep);
      graphics_fill_rect(ctx, GRect(0,   0,   half_w, t), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(0,   0,   t,      h), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(0,   h-t, half_w, t), 0, GCornerNone);
      if (step_pct > 0) {
        int filled = total * step_pct / 100;
        graphics_context_set_fill_color(ctx, col_step);
        if (filled > 0) {
          int seg = (filled < half_w) ? filled : half_w;
          graphics_fill_rect(ctx, GRect(cx-gap-seg, h-t, seg, t), 0, GCornerNone);
          filled -= seg;
        }
        if (filled > 0) {
          int seg = (filled < h) ? filled : h;
          graphics_fill_rect(ctx, GRect(0, h-seg, t, seg), 0, GCornerNone);
          filled -= seg;
        }
        if (filled > 0) {
          int seg = (filled < half_w) ? filled : half_w;
          graphics_fill_rect(ctx, GRect(0, 0, seg, t), 0, GCornerNone);
        }
      }
    }
  }

  // ----------------------------------------------------------
  // OVERLAY CIRCLE — radius in px (graphics_fill_circle draws 2r+1).
  // Round: 110 on gabbro (260 px), 76 on chalk (180 px).
  // Rect: 64 on emery (200 px wide), 58 on 144 px watches.
  // The 58 in the round branch is a fallback for a smaller round
  // screen; no current platform uses it.
  // ----------------------------------------------------------
  int overlay_r = is_round
    ? ((w >= 260) ? 110 : (w >= 180) ? 76 : 58)
    : ((w >= 200) ? 64 : 58);

  graphics_context_set_fill_color(ctx, col_obg);
  graphics_fill_circle(ctx, GPoint(cx, cy), overlay_r);

  // ----------------------------------------------------------
  // OVERLAY CONTENT
  // Placeholder: the time in a system font (LECO 36). The intended
  // monogram digit glyphs were never made; the project is deferred, so
  // this placeholder is the final state unless it is revived.
  // ----------------------------------------------------------
  int time_h  = 40;   // px, text box height for LECO 36

  graphics_context_set_text_color(ctx, col_fg);
  graphics_draw_text(ctx, s_time_buffer,
    fonts_get_system_font(FONT_KEY_LECO_36_BOLD_NUMBERS),
    GRect(0, cy - time_h / 2 - 2, w, time_h + 4),
    GTextOverflowModeFill, GTextAlignmentCenter, NULL);

  // Rect: day above circle, date below circle. These locals live inside
  // the rect-only block so round builds have no unused variables
  // (CloudPebble builds with -Werror, which turns that warning into an
  // error).
#if !defined(PBL_ROUND)
  int small_h = 18;   // px, Gothic 18 line height for day and date
  int spacing = 3;    // px between the circle and the day/date lines
#if defined(PBL_BW)
  GColor col_dfg = col_fg;                    // B&W: date matches the time
#else
  GColor col_dfg = s_settings.DateTextColor;
#endif
  int day_y  = cy - overlay_r - small_h - spacing;
  int date_y = cy + overlay_r + spacing;
  graphics_context_set_text_color(ctx, col_dfg);
  graphics_draw_text(ctx, s_day_buffer,
    fonts_get_system_font(FONT_KEY_GOTHIC_18),
    GRect(0, day_y, w, small_h + 2),
    GTextOverflowModeFill, GTextAlignmentCenter, NULL);
  graphics_draw_text(ctx, s_date_buffer,
    fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
    GRect(0, date_y, w, small_h + 2),
    GTextOverflowModeFill, GTextAlignmentCenter, NULL);
#endif
}

// ============================================================
// EVENT HANDLERS
// Each handler stores its value and marks the canvas dirty; all
// drawing happens in draw_layer.
// ============================================================

// Once a minute (and once at startup): store the time and format the
// three text strings. 12h shows 1-12, zero-padded like 24h ("09:05").
static void tick_handler(struct tm *t, TimeUnits units_changed) {
  s_hour   = t->tm_hour;
  s_minute = t->tm_min;
  int disp_hour = clock_is_24h_style() ? t->tm_hour : ((t->tm_hour % 12) ?: 12);
  snprintf(s_time_buffer, sizeof(s_time_buffer), "%02d:%02d", disp_hour, t->tm_min);
  snprintf(s_day_buffer,  sizeof(s_day_buffer),  "%s", get_day_name(t->tm_wday));
  snprintf(s_date_buffer, sizeof(s_date_buffer), "%s %02d",
           get_month_abbr(t->tm_mon), t->tm_mday);
  layer_mark_dirty(s_canvas_layer);
}

static void battery_handler(BatteryChargeState state) {
  s_battery = state.charge_percent;
  layer_mark_dirty(s_canvas_layer);
}

// Steps: only on watches with health (every platform except aplite and
// flint). Unavailable data counts as 0, so the steps half stays unlit.
#if defined(PBL_HEALTH)
static void update_steps(void) {
  HealthServiceAccessibilityMask mask = health_service_metric_accessible(
    HealthMetricStepCount, time_start_of_today(), time(NULL));
  s_steps = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum_today(HealthMetricStepCount) : 0;
  layer_mark_dirty(s_canvas_layer);
}
static void health_handler(HealthEventType event, void *context) {
  if (event == HealthEventMovementUpdate) update_steps();
}
#endif

// Settings from the phone. The config page sends all 15 keys at once;
// colors arrive as 0xRRGGBB integers, toggles as 0/1. Missing keys keep
// their current value. The whole struct is saved after every message.
static void inbox_received(DictionaryIterator *iter, void *context) {
  Tuple *t;
  // Text
  t = dict_find(iter, MESSAGE_KEY_TimeTextColor);
  if (t) s_settings.TimeTextColor   = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_DateTextColor);
  if (t) s_settings.DateTextColor   = GColorFromHEX(t->value->int32);
  // Lit
  t = dict_find(iter, MESSAGE_KEY_LitHourColor);
  if (t) s_settings.LitHourColor    = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_LitMinuteColor);
  if (t) s_settings.LitMinuteColor  = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_LitBatteryColor);
  if (t) s_settings.LitBatteryColor = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_LitStepsColor);
  if (t) s_settings.LitStepsColor   = GColorFromHEX(t->value->int32);
  // Unlit
  t = dict_find(iter, MESSAGE_KEY_DimHourColor);
  if (t) s_settings.DimHourColor    = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_DimMinuteColor);
  if (t) s_settings.DimMinuteColor  = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_DimBatteryColor);
  if (t) s_settings.DimBatteryColor = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_DimStepsColor);
  if (t) s_settings.DimStepsColor   = GColorFromHEX(t->value->int32);
  // Base
  t = dict_find(iter, MESSAGE_KEY_BackgroundColor);
  if (t) s_settings.BackgroundColor = GColorFromHEX(t->value->int32);
  t = dict_find(iter, MESSAGE_KEY_OverlayBgColor);
  if (t) s_settings.OverlayBgColor  = GColorFromHEX(t->value->int32);
  // Non-color
  t = dict_find(iter, MESSAGE_KEY_StepGoal);
  if (t) s_settings.StepGoal        = (int)t->value->int32;
  t = dict_find(iter, MESSAGE_KEY_InvertBW);
  if (t) s_settings.InvertBW        = (t->value->int32 == 1);
  t = dict_find(iter, MESSAGE_KEY_ShowRing);
  if (t) s_settings.ShowRing        = (t->value->int32 == 1);
  prv_save_settings();
  layer_mark_dirty(s_canvas_layer);
}

// ============================================================
// WINDOW / APP LIFECYCLE
// Everything created in window_load is destroyed in window_unload;
// every service subscribed in init is unsubscribed in deinit.
// ============================================================
static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas_layer = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas_layer, draw_layer);
  layer_add_child(root, s_canvas_layer);
  s_tri_path = gpath_create(&s_tri_info);
}

static void window_unload(Window *window) {
  gpath_destroy(s_tri_path);
  s_tri_path = NULL;
  layer_destroy(s_canvas_layer);
}

static void init(void) {
  prv_load_settings();
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load   = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);  // runs window_load before returning

  // Fill the buffers now so the first frame shows the real time.
  time_t now = time(NULL);
  tick_handler(localtime(&now), MINUTE_UNIT);

  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  battery_state_service_subscribe(battery_handler);
  battery_handler(battery_state_service_peek());
#if defined(PBL_HEALTH)
  health_service_events_subscribe(health_handler, NULL);
  update_steps();
#endif
  app_message_register_inbox_received(inbox_received);
  // Inbox 512 bytes: enough for the 15 settings keys in one message.
  // Outbox 64: the watch never sends anything.
  app_message_open(512, 64);
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  battery_state_service_unsubscribe();
#if defined(PBL_HEALTH)
  health_service_events_unsubscribe();
#endif
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
