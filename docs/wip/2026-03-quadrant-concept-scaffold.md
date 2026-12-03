# WIP (rejected): first quadrant-layout concept scaffold, about March 2026

**Status: rejected design, never in `src/`. Kept only as history.** Do not build on it.

## What it was

A throwaway Pebble C project that an AI collaborator (Claude) wrote during the design sessions, before Sterling explained the intended layout. It drew the four time digits as 120×120 bitmaps in a **2×2 grid** (hours on top, minutes below, no colon), using ten generic geometric digit images (one set, not position-specific). Preview: [`../images/2026-03-claude-early-quadrant-concept.png`](../images/2026-03-claude-early-quadrant-concept.png).

Sterling rejected the layout in the same session: the digits should be **four full-height columns in one row**, not corners ("Each number should probably be full height, not a corner. (4 columns, 1 row)"). The digit art was also far from the monogram style (see `PROJECT_CONTEXT.md`, "Rejected approaches").

## Provenance

- Written about March 2026, in parallel with or just before the repo's own scaffold (`d36f108`, 2026-03-09, derived from Radium 2). It is **not based on any commit in this repo** and shares no code with `src/main.c`.
- Recovered on 2026-12-03 from the design sessions' saved outputs (`monogram-face/`). The Python generators its README mentions (`generate_digits.py`, `create_preview.py`, `create_digit_grid.py`) were not in that folder and are lost. The ten digit PNGs survive only as the preview sheet linked above.
- **Never built or tested** (no SDK build, emulator or device run is recorded).

## How it differs from main

- Standalone `package.json` project, chalk only; main used `appinfo.json` (`package.json` since 2026-12-03) and all seven platforms.
- It has a `resources.media` block, which the repo's CloudPebble rule forbids.
- Its README calls chalk 260×260. That is wrong: chalk is 180×180; gabbro (Pebble Round 2) is 260×260.
- No settings, rings, overlay or phone JS; main has the Radium-derived tick ring, outer ring and 15 message keys.
- Same placeholder UUID as main (`a1b2c3d4-…`); never a real app identity.

## Code

`src/monogram-face.c`:

```c
#include <pebble.h>

static Window *s_main_window;
static BitmapLayer *s_digit_layers[4];  // 4 digits: HH:MM
static GBitmap *s_digit_bitmaps[10];    // Bitmaps for digits 0-9
static int s_current_digits[4] = {0, 0, 0, 0};  // Current time digits

// Resource IDs for digit images
static const uint32_t DIGIT_RESOURCE_IDS[] = {
  RESOURCE_ID_DIGIT_0,
  RESOURCE_ID_DIGIT_1,
  RESOURCE_ID_DIGIT_2,
  RESOURCE_ID_DIGIT_3,
  RESOURCE_ID_DIGIT_4,
  RESOURCE_ID_DIGIT_5,
  RESOURCE_ID_DIGIT_6,
  RESOURCE_ID_DIGIT_7,
  RESOURCE_ID_DIGIT_8,
  RESOURCE_ID_DIGIT_9,
};

// Load all digit bitmaps
static void load_digit_bitmaps() {
  for (int i = 0; i < 10; i++) {
    s_digit_bitmaps[i] = gbitmap_create_with_resource(DIGIT_RESOURCE_IDS[i]);
  }
}

// Unload all digit bitmaps
static void unload_digit_bitmaps() {
  for (int i = 0; i < 10; i++) {
    gbitmap_destroy(s_digit_bitmaps[i]);
  }
}

// Update the display with current time
static void update_time() {
  // Get time
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);
  
  // Extract digits
  int hour = tick_time->tm_hour;
  int minute = tick_time->tm_min;
  
  // Use 12-hour format if not in 24h mode
  if (!clock_is_24h_style()) {
    hour = hour % 12;
    if (hour == 0) hour = 12;
  }
  
  // Convert to individual digits
  int new_digits[4];
  new_digits[0] = hour / 10;      // Hour tens
  new_digits[1] = hour % 10;      // Hour ones
  new_digits[2] = minute / 10;    // Minute tens
  new_digits[3] = minute % 10;    // Minute ones
  
  // Update only changed digits
  for (int i = 0; i < 4; i++) {
    if (new_digits[i] != s_current_digits[i]) {
      s_current_digits[i] = new_digits[i];
      bitmap_layer_set_bitmap(s_digit_layers[i], s_digit_bitmaps[new_digits[i]]);
    }
  }
}

// Tick handler - called every minute
static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

// Main window load
static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  
  // For Pebble Round (260x260), create 4 quadrants
  // Top-left: digit 0 (hour tens)
  // Top-right: digit 1 (hour ones)
  // Bottom-left: digit 2 (minute tens)
  // Bottom-right: digit 3 (minute ones)
  
  int center_x = bounds.size.w / 2;
  int center_y = bounds.size.h / 2;
  int digit_size = 120;
  int offset = 60;  // Half of digit_size for centering
  
  // Quadrant positions
  GRect positions[4] = {
    GRect(center_x - digit_size - 5, center_y - digit_size - 5, digit_size, digit_size),  // Top-left
    GRect(center_x + 5, center_y - digit_size - 5, digit_size, digit_size),               // Top-right
    GRect(center_x - digit_size - 5, center_y + 5, digit_size, digit_size),               // Bottom-left
    GRect(center_x + 5, center_y + 5, digit_size, digit_size),                            // Bottom-right
  };
  
  // Create bitmap layers for each digit
  for (int i = 0; i < 4; i++) {
    s_digit_layers[i] = bitmap_layer_create(positions[i]);
    bitmap_layer_set_compositing_mode(s_digit_layers[i], GCompOpSet);
    layer_add_child(window_layer, bitmap_layer_get_layer(s_digit_layers[i]));
  }
  
  // Load digit bitmaps
  load_digit_bitmaps();
  
  // Set initial time
  update_time();
}

// Main window unload
static void main_window_unload(Window *window) {
  // Destroy bitmap layers
  for (int i = 0; i < 4; i++) {
    bitmap_layer_destroy(s_digit_layers[i]);
  }
  
  // Unload bitmaps
  unload_digit_bitmaps();
}

// Initialize
static void init() {
  // Create main window
  s_main_window = window_create();
  window_set_background_color(s_main_window, GColorBlack);
  
  // Set up window handlers
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload,
  });
  
  // Show the window
  window_stack_push(s_main_window, true);
  
  // Subscribe to time updates (every minute)
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
}

// Deinitialize
static void deinit() {
  window_destroy(s_main_window);
}

// Main
int main(void) {
  init();
  app_event_loop();
  deinit();
}
```

`package.json` (abridged: the `resources.media` list repeats one `bitmap` entry per digit, `DIGIT_0` … `DIGIT_9`, file `images/digit_N.png`):

```json
{
  "pebble": {
    "sdkVersion": "3",
    "enableMultiJS": true,
    "targetPlatforms": ["chalk"],
    "watchface": { "watchface": true },
    "messageKeys": [],
    "resources": {
      "media": [
        { "type": "bitmap", "name": "DIGIT_0", "file": "images/digit_0.png" }
      ]
    }
  },
  "name": "monogram-face",
  "version": "1.0.0",
  "pebble-app": {
    "displayName": "Monogram Face",
    "uuid": "a1b2c3d4-e5f6-7890-abcd-ef1234567890",
    "versionLabel": "1.0",
    "watchface": true,
    "targetPlatforms": ["chalk"]
  }
}
```
