# Monogram — Project Context

> **Read this before making code changes.** This file is the primary AI/human handoff doc for this repo. Stable sections describe things that rarely change; Live sections describe current state and should be kept up to date as work progresses.

> **DEFERRED (2026-10-24).** Do not resume work on this repo unless Sterling asks. See "Deferral Decision" below.

---

## Deferral Decision
*(Live, decided 2026-10-24 by Sterling)*

- **Decision:** Monogram is **deferred** indefinitely (superseded in practice by TallBoy, with a conditional revival path). The repo is kept (not deleted) as design history and a possible branch point. Status-term note: Sterling's own words were "shelved forever in its favor… unless I can someday dynamically push all bounds to fit the circle"; "deferred" was chosen on 2026-10-24 as the portfolio-wide term because the revival condition is real. Earlier docs said "shelved"; same meaning.
- **Why:** [TallBoy](https://github.com/SterlingEly/TallBoy) on round watches delivers about 90% of what Monogram was meant to achieve (tall vector-drawn digits filling the circular face), without needing 40 hand-drawn digit bitmaps. Sterling's words: TallBoy on round is "about 90% of what I was trying to do with monogram".
- **Revival path:** If TallBoy can someday dynamically push all digit bounds to fit the circle even more tightly, as a true monogram does, then either (a) add that fit to TallBoy itself, or (b) if Sterling does not want such changes in TallBoy, **branch a new Monogram off TallBoy** (not off this scaffold). The bitmap-asset plan below is superseded.
- **Consequences:** no store listing, no asset design. The TODO list below is frozen. (A real app ID was assigned on 2026-12-05 at Sterling's request; see Version history.)

---

## Purpose
*(Stable)*

Monogram is a Pebble watchface inspired by traditional monogram designs — the kind seen on stationery or cufflinks, where letters are arranged in stylized columnar patterns within a circular boundary. The concept: display the time as large digit characters using custom bitmap assets in a tall, decorative "monogram" style. The outermost digits (leftmost and rightmost) have their outer edges curved to follow the circular watchface boundary, giving it an authentic monogram-medallion feel.

The earliest located concept discussion is January 10, 2026; a round four-digit monogram was proposed before the same-day Pebble adaptation and first glyph trial. No earlier conception date or original image is established. The later Radium 2 scaffold was implementation lineage, not the source of the original idea. The primary targets were the round watches (chalk/gabbro); the manifest declares all seven platforms, not verification on every device. The scaffold was derived directly from Radium 2 (same settings architecture, same radial tick ring, same outer ring).

---

## Design intent
*(Stable; recorded 2026-12-03 from the design notes, about March 2026. Sterling decided the design; the "construction" notes are Claude's reading of his drafts, not a spec he wrote.)*

**The look.** A medallion: four tall time digits set *into* the round screen the way the letters of a circle monogram are set into their circle, not floating inside it. Reference: commercial circle-monogram lettering (stationery, embroidery, car decals). Sterling said those references "pretty much were my starting designs, just with letters". His own Photoshop drafts are in [`docs/images/`](docs/images/README.md) ("AAAA", "0000" with guides, "1111").

**Layout rules Sterling set:**

- **Four columns, one row.** Each digit is a full-height column across the disc, HH then MM left to right, no colon. Sterling's correction when an AI drew a 2×2 grid: "Each number should probably be full height, not a corner. (4 columns, 1 row)".
- **Outer digits hug the circle.** The outer side of the leftmost and rightmost digits is the circle itself, so each position needs its own glyph shapes (10 digits × 4 positions = 40 variants).
- **Still digits.** The glyphs must stay recognizable as numerals, like the letters of a monogram stay recognizable; abstract shapes failed.
- **Bold and graphic.** Consistent stroke width, high contrast, white on a dark disc in every draft.

**Construction, as read from Sterling's drafts (Claude's reading, unverified with Sterling):**

- Glyphs are built from vertical strokes and gutters on an even vertical grid (the "0000" draft shows the guides); a gutter is roughly one stroke wide.
- Tops and bottoms of every glyph are arcs of one inner circle, so the outer columns come out shorter than the inner ones.
- Horizontal parts that would be flat in a normal font (tops of 0, A) become circle arcs; true horizontals (the A crossbar) line up across all four columns at the center line.
- A thin concentric ring frames the glyph disc.
- Two weights appear: the bold "AAAA"/"0000" drafts and a lighter "1111" with cut flags. Which one was the direction was never settled.

**Where it sits on the pretty/functional balance** (see the portfolio's "easy to read vs. artful" principle; placement is Claude's, the 90% verdict is Sterling's): time encoding is **ornamental but still digits**, more artful than TallBoy's plain tall digits and more readable than Radium's wedges; ambient channels are Radium 2's rings (tick ring, battery and steps); the precision path is the digits themselves, always visible (no overlay toggle). Sterling later judged that TallBoy on round gives "about 90% of what I was trying to do with monogram" (2026-10-24), which is why the face is deferred.

**Sterling's reactions during the design sessions (about March 2026),** all to AI-generated attempts, in order: "Haha that's just a circle" (arcs that formed a ring); "Wow. Not even close." (small edge ovals); "Dude! 😂" (quadrants again); "Baby steps, but this is closer." (first four-column layout); "Closer, but this is glacial."; on the letter tests: "Good approach but looks bad", "Yikes", "Not hugging the circle and so many more issues", "This isn't about tweaking yet, you need to get the basic look right … Waaaaaay off"; on parameter sweeps: "Those look all the same" and "These are not variations. They are a single bad version"; on a programmatic "1111": "Looks like crap, bud". On method: a programmatic generator is "purer but harder" and "more valuable once you lock it in", because 40 consistent variants are needed. His conclusion: "I need to design the digits myself. Then we'll see who can better turn it into a working face."

---

## Current Status
*(Live)*

- **DEFERRED as of 2026-10-24** (see Deferral Decision above).
- **NOT in the app store** (as of March 2026; re-verified 2026-09-28)
- **App ID:** a real random UUID since 2026-12-05 (see Build / Deployment Rules); the old hand-typed placeholder is gone.
- The scaffold builds for all seven platforms with SDK 4.47.3 and runs on the emulator (2026-12-03); no device test. Overlay shows a `LECO_36_BOLD_NUMBERS` system-font placeholder instead of custom digit bitmaps.
- Infrastructure is functional: radial tick ring, outer battery/steps ring, overlay circle sizing.
- Was blocked on: 40 custom digit bitmap assets. Multiple AI/programmatic generation approaches were attempted and abandoned (see Known Traps). Sterling was designing these manually in Photoshop; that work stopped when the project was deferred.

---

## Human / AI Role Split

- **Sterling Ely:** design direction, product decisions, digit asset design (Photoshop), on-device testing and verification.
- **AI collaborator (Claude):** technical implementation (C/JS), refactoring, GitHub commits, documentation support.

This split applies throughout unless a specific section of this repo says otherwise.

---

## Repository Structure
*(Stable, verify against live tree if in doubt)*

```
SterlingEly/Monogram (main)
├── PROJECT_CONTEXT.md   ← this file
├── README.md
├── CHANGELOG.md         (fixes since the scaffold; no release has been made)
├── STORE_LISTING.md     (stub; deferred, no listing will be written unless revived)
├── package.json         (manifest)
├── wscript              (standard SDK build script)
├── docs/
│   ├── images/          design drafts, AI mockups and rejected attempts (index: README.md)
│   └── wip/             code that never reached src/ (rejected quadrant concept)
└── src/
    ├── main.c
    └── pkjs/
        ├── config.js
        ├── index.js
        └── settings_kit.js
```

### Code map
*(Stable; added 2026-12-03)*

| File | What it does |
|---|---|
| `src/main.c` | The whole watch side, one file. `draw_layer` paints, back to front: background, tick ring (minutes right half, hours left half; clipped triangle wedges on rect, `graphics_fill_radial` arcs on round), inner gap strip (rect), outer battery/steps ring, overlay circle, placeholder time text, and on rect the day above and date below the circle. Event handlers (minute tick, battery, health, AppMessage) only store values and mark the layer dirty. Settings are one `MonogramSettings` struct persisted under `SETTINGS_KEY` 1. |
| `src/pkjs/index.js` | Phone side. Opens the settings page (passing the watch's platform name and the last saved settings from `localStorage` key `monogram_settings`) and sends the page's result to the watch. |
| `src/pkjs/config.js` | Builds the settings page as one `data:` URL from the shared kit: the 32 shared presets in four rows (kit `THEMES`, mapped onto Monogram's slots; index 3 is Monogram's own Classic) and 12 color slots in a Text / Lit / Unlit / Base tree (color watches), a White on black / Black on white theme choice (black & white watches; radios since 2026-12-07, as on the siblings), ring toggle, step-goal slider (1,000–30,000, default 10,000). `save()` sends all 15 message keys. |
| `src/pkjs/settings_kit.js` | The settings kit shared with Radium 2, TallBoy and Bar Graph 2 (identical copy in each repo): page layout, controls, color picker. Change it in all four repos together. |
| `package.json` | Manifest: the app's own UUID (2026-12-05), version 1.0, seven target platforms, `configurable` + `health`, the `Health` permission, the 15 `messageKeys`. Empty `resources.media` (CloudPebble rule). Converted on 2026-12-03 from the 2015-style `appinfo.json`, same values and key order. |
| `wscript` | The standard SDK build script: builds `src/**/*.c` for each platform and bundles every file in `src/pkjs/`, starting from `index.js`. |

Build locally with `pebble build` (current SDK). CloudPebble also reads `package.json`.

---

## Build / Deployment Rules
*(Stable, CRITICAL)*

1. **Keep `resources.media` empty** in `package.json` — entries cause "Unsupported published resource type" errors.
2. **Menu icons** must be added via the CloudPebble UI directly, not via GitHub import.
3. **No tilde (`~`) in resource filenames** — breaks CloudPebble's GitHub import.
4. CloudPebble imports from the GitHub `main` branch.
5. C source must live at the flat path `src/main.c` (not nested `src/c/main.c`) — nested paths break CloudPebble import validation.
6. ~~Replace the placeholder UUID before any store submission.~~ Done 2026-12-05.
7. CloudPebble re-import fails if duplicate source files exist at different paths — delete before re-import.
8. Keep locals used only on rect inside the `#if !defined(PBL_ROUND)` block, so round builds stay free of unused-variable warnings (done 2026-12-03 for the day/date text). SDK 4.47.3 builds with `-Werror` but `-Wno-error=unused-variable`, so there they are warnings. CloudPebble's older toolchain may have treated some unused-variable warnings as errors (Radium 2's spring 2026 build logs show an unused-but-set variable failing); not verified for this case, so keep the rule.
9. **`messageKeys`: append only, never reorder.** The SDK numbers them in array order, so moving one changes its number on the watch.

### GitHub MCP notes (for AI collaborators)
- `push_files` sends **empty content** — do not use it. Use `create_or_update_file` with actual inline content.
- Always fetch the current file SHA via `get_file_contents` before updating — SHAs from a prior session are stale. Pass the full 40-character SHA.
- "Deleting" a file via MCP produces a zero-byte file, not a true removal — actual deletion requires the GitHub web UI trash icon.
- Cannot create release tags/releases via MCP — manual web UI step.

---

## Architecture
*(Stable)*

Shares almost all infrastructure with [Radium 2](https://github.com/SterlingEly/Radium2):
- Same tick ring drawing code (hours + minutes)
- Same outer battery/steps ring drawing code
- Same settings struct shape, **minus `OverlayMode`**
- Same `config.js` cascade architecture
- Same `localStorage` settings persistence (in `index.js`)

**Key difference from Radium 2:** no `OverlayMode` — the overlay is always visible, with no shake-to-toggle mechanism.

### Overlay sizing
```c
int overlay_r = is_round
  ? ((w >= 260) ? 110 : (w >= 180) ? 76 : 58)
  : ((w >= 200) ? 64 : 58);
```

### Layout by shape
- **Rect:** day text above the overlay circle, date text below it (both outside the circle)
  ```c
  int day_y  = cy - overlay_r - small_h - spacing;  // above circle
  int date_y = cy + overlay_r + spacing;             // below circle
  ```
- **Round:** no day/date text on the face at all — digits fill the circle, no room for extra text.

### Current placeholder rendering (never replaced)
```c
graphics_draw_text(ctx, s_time_buffer,
  fonts_get_system_font(FONT_KEY_LECO_36_BOLD_NUMBERS),
  GRect(0, cy - time_h/2 - 2, w, time_h+4),
  GTextOverflowModeFill, GTextAlignmentCenter, NULL);
```

### Digit asset concept (design target, superseded by the deferral decision)
- **40 bitmap variants** = 4 digit positions (tens-of-hours, ones-of-hours, tens-of-minutes, ones-of-minutes) × 10 digits (0–9)
- The two **outer** positions (tens-of-hours on the left, ones-of-minutes on the right) need their outer edge curved to match the circular screen boundary
- The two **inner** positions are more standard straight-edged columns

### Implementation path for digit rendering (decision never made)
- **Option A:** Continue in C, load bitmaps via `gbitmap_create_with_resource()`
- **Option B (a leaning, not chosen):** Rebuild digit rendering in the JavaScript/Alloy SDK (Moddable XS engine, ES2025). Significant architectural shift from the current C implementation. *(Note added 2026-12-03: during the design sessions, Claude proposed the JS route after the CloudPebble / Round 2 / pure-JavaScript SDK announcement; Sterling welcomed it ("Awesome!") but never chose it. Treat it as a leaning, not a decision.)*
- If revived, the preferred path is now to branch off TallBoy's vector-drawn digit approach instead (see Deferral Decision).

---

## Critical Constants / Message Keys
*(Frozen at deferral — verify UUID/SHA against repo before trusting)*

- **UUID:** `5dfa01bc-2684-402b-aa20-bfa32b9d3424` (a random version 4 UUID, set 2026-12-05 at Sterling's request; it replaced the placeholder `a1b2c3d4-e5f6-7890-abcd-ef1234567890`)
- **Version:** 1.0 (versionCode 1)
- **SETTINGS_KEY:** 1
- **Capabilities:** `configurable`, `health`
- **Target platforms:** aplite, basalt, chalk, diorite, emery, flint, gabbro
- **`src/main.c`:** last changed 2026-12-03 (comments, the unused-locals cleanup and the manifest conversion; the March 2026 SHA `2d509fa9…` listed here before is out of date). Check the live tree rather than a recorded SHA.

### messageKeys (15 total, in this order; append only, never reorder)
```
TimeTextColor(0), DateTextColor(1),
LitHourColor(2), LitMinuteColor(3), LitBatteryColor(4), LitStepsColor(5),
DimHourColor(6), DimMinuteColor(7), DimBatteryColor(8), DimStepsColor(9),
BackgroundColor(10), OverlayBgColor(11),
StepGoal(12), InvertBW(13), ShowRing(14)
```

### Settings struct (`MonogramSettings`)
```c
typedef struct {
  GColor TimeTextColor, DateTextColor;
  GColor LitHourColor, LitMinuteColor, LitBatteryColor, LitStepsColor;
  GColor DimHourColor, DimMinuteColor, DimBatteryColor, DimStepsColor;
  GColor BackgroundColor, OverlayBgColor;
  int    StepGoal;
  bool   InvertBW;
  bool   ShowRing;
} MonogramSettings;
```

### Defaults
- Lit hours: `GColorWhite`; lit minutes: `GColorLightGray` (slightly dimmer)
- Dim tones: `DarkGray`; background: black; overlay background: black
- `ShowRing`: true; `InvertBW`: false; `StepGoal`: 10000

### Platform table
| Platform | Watch | Resolution | Colors | Health capability |
|----------|-------|------------|--------|--------|
| aplite   | Pebble Classic / Steel | 144×168 rect | B&W | No |
| basalt   | Pebble Time | 144×168 rect | color | Yes |
| chalk    | Pebble Time Round | 180×180 round | color | Yes |
| diorite  | Pebble 2 | 144×168 rect | B&W | Yes |
| emery    | Pebble Time 2 | 200×228 rect | color | Yes |
| flint    | Pebble 2 Duo | 144×168 rect | B&W | Yes |
| gabbro   | Pebble Round 2 (Core Devices, 2026) | 260×260 round | color | Yes |

`index.js` B&W platform list = `['aplite', 'diorite', 'flint']` — gabbro is intentionally excluded (it's color).

---

## Known Bugs / Known Traps
*(Frozen at deferral; open review items brought current 2026-12-09)*

- **Open from the 2026-12-03 and 2026-12-05 reviews** (left for when the face is revived): MG-CD-01 (rings vanish under Quick View on gabbro), MG-CD-02 (default date color: white on the watch, `#aaaaaa` on the page; not yet decided which is meant), MG-CD-03 (settings reply not checked to be an object), MG-CD-04 (date drawn over the rays on rect). Details under "Current state and next steps".

- The app never became feature-complete (digit rendering stayed a font placeholder). The 2026-12-03 code review found and fixed two small bugs and listed the rest under "Current state and next steps" (corrected: this line said "no functional bugs logged" before that review).
- Three prior approaches to generating the 40 digit assets were tried and abandoned:
  1. **Programmatic SVG/canvas generation** — couldn't capture the organic curves/proportions of real monogram letterforms, especially the outer-edge circle curvature.
  2. **AI image generation** — produced appealing individual digits but couldn't be made visually consistent across all 40 variants.
  3. **Systematic template approaches** — repeatedly failed on the outer-edge curvature specifically; the extended (and largely unsuccessful) iteration log is in the design notes. *(2026-12-03: that log is now summarized under "Rejected approaches" below, with the images in `docs/images/`.)*
- See Build/Deployment Rules above for CloudPebble-specific traps (resource blocks, tildes, nested source paths).

---

## Rejected approaches
*(Stable; recorded 2026-12-03 from the design notes, about March 2026)*

| Approach | Who | What happened | Why rejected |
|---|---|---|---|
| **2×2 quadrant layout** with generic geometric digits | Claude | A standalone C scaffold drew four 120×120 digit bitmaps, hours over minutes ([image](docs/images/2026-03-claude-early-quadrant-concept.png), [code](docs/wip/2026-03-quadrant-concept-scaffold.md)). | Wrong layout: Sterling's design is four full-height columns in one row. Wrong style: generic geometric numerals, not monogram glyphs. Never built. |
| **Programmatic glyphs by stretching ordinary letterforms** (Python/PIL: polygons for strokes, arcs for bowls, rectangles with cut-out counters) | Claude | 19 attempts, first on "0000", then on "ABC" copied from a reference ([contact sheet](docs/images/2026-03-claude-rejected-programmatic-attempts.png)). Results: a plain ring; tiny ovals; thin columns; letters bleeding past the circle; circle-edge polygons that filled whole crescents black. | Started from a conventional font and squeezed it into columns, instead of building glyphs from the circle (strokes on a grid, tops and bottoms clipped by the circle; see "Design intent"). The basic look never matched, so tuning could not help. |
| **Parameter sweeps as "iteration"** (3, 5, 20 and 50 variants of stroke, width and spacing) | Claude | Sterling asked for autonomous self-correction; the sweeps produced batches of near-identical images. | Varying numbers on a wrong structure is not iterating. Sterling: "These are not variations. They are a single bad version". |
| **AI image generation** | Sterling, using ChatGPT | Good-looking one-offs (`2026-03-chatgpt-mockup-8888.jpg`); a full 0000–9999 set came out "distorted" ([image](docs/images/2026-03-chatgpt-mockup-0000-9999.jpg)). | Could not be made consistent across 40 position-specific variants. |
| **Image generation by Claude** | — | Considered at the end of the design sessions; the AI collaborator had no image-generation tool. | Not available. |
| **40 hand-drawn bitmap glyphs** (Sterling in Photoshop) | Sterling | Three draft sets exist (A, 0, 1); the rest was never drawn. | Not rejected on merit; overtaken: TallBoy's vector digits on round reach about 90% of the look (deferral, 2026-10-24). |

Lesson carried forward (Claude's, from Sterling's feedback): for ornamental lettering, first work out how the reference glyphs are *constructed*, and compare each render against the reference before changing parameters.

---

## Version history
*(Live)*

Monogram never had a release. The manifest says `1.0` / versionCode 1; that number was never public. The app ID was a hand-typed placeholder until 2026-12-05. Repo history:

| Date | Commits | What changed |
|---|---|---|
| ~2026-03 (before 03-12) | none (design sessions only) | Design sessions: reference monograms, rejected programmatic and AI attempts, Sterling's three Photoshop drafts, decision that Sterling draws the digits. |
| 2026-03-08 to 03-09 | `0ab5a4a` … `a2740b5` | Scaffold from Radium 2: settings page, full tick ring, 15 keys, rect wedges via `gpath`; resources block removed; gabbro added; `messageKeys`. |
| 2026-03-12 | `d3cdb0e` | Context seed for new threads. |
| 2026-03-20 | `850b56b`, `0cb0ebc` | Platform table fixed: gabbro is 260×260 color round; flint is B&W. Last code-adjacent commits. |
| 2026-07-01 to 07-03 | `67a9025` … `67922e3` | Context docs merged into `PROJECT_CONTEXT.md` (project-context standard); Related Projects. |
| 2026-09-28 | `ea587a8` … `7ad8e8e` | Old context stubs and a test file removed; store status re-checked. |
| 2026-10-24 | `36c0de0` … `73b777c` | **Deferred** (TallBoy on round covers ~90%); TODO frozen; status term "shelved" → "deferred". |
| 2026-12-02 | `9723a8a` | Design lineage and frozen-scaffold limits clarified (Lumen audit). |
| 2026-12-03 | `0304908`, `0b0a519`, `e49d821` | Design intent, rejected approaches, images, WIP and current state added from the design notes. |
| 2026-12-03 | `784802e`, `f6aa98b`, `8e46d46` + docs | Code review, unbuilt: comments on every file; rect-only locals moved so round builds have no unused-variable warnings; guard against damaged saved settings in `index.js`; `CHANGELOG.md` started. Still version 1.0 (no version bump). |
| 2026-12-04 | `ac67724`, `3681886` | Settings page on the shared settings kit; the 32 shared color presets replace Monogram's 24. |
| 2026-12-05 | `edc67ca` | A real app ID (random UUID) in place of the placeholder. Peer reviews logged (Lumen, Arlo, Claude-Duet); docs only. |
| 2026-12-07 | `0ce8419`, `26a3c16` | Black & white theme as two radios like the sibling faces; lighter helper text on the settings page. |
| 2026-12-09 | this pass | Docs brought current; settings kit v3 (an unknown platform is not offered heart rate). |

---

## Rebuild and historical limits

The last scaffold consists of the manifest (`appinfo.json` until 2026-12-03, now `package.json`), the C face, and PebbleKit JS configuration split between `index.js` and `config.js`. The design goal, rendered placeholder, and rejected asset approaches are deliberately separated above. The checkout does not include a Photoshop source file, completed digit bitmaps or release artwork (a local build recipe was added 2026-12-03). *(Corrected 2026-12-03: it now has exported images of Sterling's three Photoshop drafts and the AI attempts in `docs/images/`, recovered from the design sessions. The original January 2026 sketches are still unrecovered.)* On 2026-12-02 the SDK 4.44 CLI rejected the old `appinfo.json` layout before compiling; after the 2026-12-03 conversion to `package.json` it builds for all seven platforms on SDK 4.47.3 and runs on the emulator. That is a build result, not a device result or a reason to reopen the project. Do not fill those gaps with invented measurements or classify the placeholder as a completed implementation. Recovery of original designs is archival work; it does not reopen product development. Any authorized revival should start with TallBoy’s vector technique and test a tighter per-digit fit before considering a separate app, as Sterling decided.

## Current state and next steps
*(Live, 2026-12-03. Start here if you are continuing Monogram.)*

- **Status:** deferred since 2026-10-24. Nothing is in progress. Do not resume unless Sterling asks.
- **Where the design work stopped (about March 2026):** Sterling had three Photoshop draft sets (A, 0, 1; [`docs/images/`](docs/images/README.md)) and had decided to draw all 40 position-specific digits himself, after AI and programmatic generation failed. Claude was to implement once the art existed (JS/Alloy SDK floated, not chosen). No further digits are known to exist.
- **Last change to the code:** 2026-12-09, settings kit v3 (a platform the page doesn't recognize is not offered heart rate); 2026-12-07, the black & white theme as two radios and lighter helper text; 2026-12-05, the real app ID; 2026-12-04, the 32 shared color presets (kit version 2) replaced Monogram's 24; earlier the same day the settings page moved to the shared settings kit so it matches the other faces (see `CHANGELOG.md`); saved values checked unchanged in a test harness; builds for all seven platforms. Before that, 2026-12-03, a review pass with no visible change: comments throughout, plus two small fixes (unused-variable warnings on round; settings page breaking on a damaged saved copy). See `CHANGELOG.md`. Built for all seven platforms with SDK 4.47.3 after the manifest conversion (2026-12-03); it installs and draws on the basalt, chalk and aplite emulators. The settings page HTML is byte-identical; `index.js` handlers ran in a fake PebbleKit JS harness. Before that the last code change was 2026-03-20 (platform table). The placeholder LECO font was never replaced. No device result exists.
- **Code outside `src/`:** the rejected quadrant concept in [`docs/wip/2026-03-quadrant-concept-scaffold.md`](docs/wip/2026-03-quadrant-concept-scaffold.md). Nothing else is unaccounted for.
- **Found in the 2026-12-03 review and not fixed** (look or behavior changes are the designer's call; unverified on emulator):
  1. **Rect battery ring fills from the wrong ends.** The steps half fills bottom from the center out, then the side upward, then top from the corner in. The battery half fills its bottom run from the corner and its top run from the center, so it is not one continuous path. Fix would be to swap the x origins of the battery's bottom and top segments in `main.c`. Check whether Radium 2's current code has the same pattern before changing it.
  2. **Date text default differs between watch and page.** `main.c` defaults DateTextColor to white; `config.js` starts the Date & Day swatch at `#aaaaaa`, so the page shows grey until the first save. Which one was intended is not recorded.
  3. **Steps may not reset at midnight until the next movement event** (theory, untested): only `HealthEventMovementUpdate` is handled, not `HealthEventSignificantUpdate`.
  4. **Health settings shown on aplite**, which has no health: the step-goal slider does nothing there and the steps half of the ring stays empty.
  5. **Quick View:** drawing uses the unobstructed bounds, but no unobstructed-area handlers are registered and the layout was never checked with a Timeline Quick View open (emulator check).
  6. **Tick ring geometry is the March 2026 Radium 2 copy.** Radium 2's November per-platform ring/gap changes were not ported.
  7. ~~No local build recipe~~ — fixed 2026-12-03: converted to `package.json` and the standard `wscript`.
- **Open questions:**
  1. Do Sterling's Photoshop sources (PSD) or more digit drafts exist? *(Sterling)*
  2. Bold ("AAAA"/"0000") or light ("1111") weight? Never settled. *(Sterling; moot while deferred)*
  3. Is the construction reading in "Design intent" (stroke grid, circle-clipped tops) what Sterling intended? *(Sterling)*
  4. C bitmaps vs JS/Alloy: undecided; superseded by "branch off TallBoy" if revived.
- **Pending checks:** emulator screenshots for items 1, 4 and 5 above. (The 7-platform build was done 2026-12-03.) No device checks pending.
- **Next step, if revived:** test a dynamic fit-to-circle bound in TallBoy's vector digits first (per the deferral decision); branch Monogram off TallBoy only if Sterling does not want that in TallBoy. Use Sterling's drafts and the construction notes as the target look.

## Current TODO
*(FROZEN — project deferred 2026-10-24; kept for history only)*

1. ~~Design 40 digit bitmap assets in Photoshop~~ — superseded by TallBoy
2. ~~Decide digit-rendering implementation approach~~ — superseded; if revived, branch off TallBoy
3. ~~Replace placeholder UUID~~ — done 2026-12-05
4. ~~Add config page presets~~
5. ~~Write store assets~~ — if revived, model the listing on the live Radium 2 repebble listing
6. ~~Optimize round-screen digit layout~~ — TallBoy's round layouts cover this

---

## Verification Plan

- Not applicable while deferred. If revived: build via [CloudPebble](https://cloudpebble.repebble.com) from the GitHub `main` branch, test in the emulator, and Sterling performs final on-device verification.

---

## Source of Truth / External Links

- Repo: https://github.com/SterlingEly/Monogram (branch: `main`)
- Successor in spirit: https://github.com/SterlingEly/TallBoy
- Sibling project / architecture source: https://github.com/SterlingEly/Radium2
- CloudPebble: https://cloudpebble.repebble.com
- Rebble Developer Portal: https://dev.rebble.io
- Pebble Appstore listing: not listed (deferred)
- Rebble Appstore listing: not listed (deferred)
- CloudPebble / Round 2 / JS SDK announcement: https://repebble.com/blog/cloudpebble-returns-plus-pure-javascript-and-round-2-sdk
- Pebble Plugins preview (announced 2026-10-23, future-only for any Sterling face): https://developer.repebble.com/guides/plugins/

---

## Related Projects

Sibling Pebble watchface/tool repositories by Sterling Ely. This section is a pointer, not documentation — see each repo's own `PROJECT_CONTEXT.md` for details.

- **TallBoy** — https://github.com/SterlingEly/TallBoy — Large vector-drawn digits. On round watches it delivers about 90% of Monogram's intent, which is why Monogram is deferred. The branch point if Monogram is ever revived.
- **Radium2** — https://github.com/SterlingEly/Radium2 — Monogram's architectural parent; shares its settings struct shape, tick ring, and outer ring drawing code.
- **BarGraph2** — https://github.com/SterlingEly/BarGraph2 — Sibling watchface (rebuild of the original 2013 Bar Graph concept), released as v2.0 on 2027-01-01 (Pebble App Store https://apps.repebble.com/6b37cae1efe9a20009ea2d26 · Rebble https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26); no shared code with Monogram.
- **PixelSampler** — https://github.com/SterlingEly/PixelSampler — Developer reference app for fonts, colors, and hardware capabilities across Pebble platforms.

---

## Unresolved Questions

- ~~Whether the `draw_text_stroked()` day/date stroke technique (mentioned in prior notes) is actually present in the currently committed `main.c` was never re-verified.~~ Resolved 2026-12-03: it is **not** in `src/main.c` (searched the file); earlier notes described an idea, not committed code.
- Design questions from the 2026-12-03 export are listed under "Current state and next steps".
- Everything else (digit style, implementation language, test suite) is moot while deferred.

---

## Last Updated

- Consolidated from `CONTEXT_MONOGRAM.md` + `CONTEXT_SEED.md` by Claude (AI collaborator), March 2026.
- Related Projects section added and structure re-aligned to the cross-repo project-context standard, July 2026.
- 2026-10-24: Marked inactive at Sterling's direction (TallBoy on round covers ~90% of the intent); added the decision section, froze TODO, README and STORE_LISTING updated to match.
- 2026-10-24 (later): status term standardized from "shelved" to **deferred** portfolio-wide at Sterling's request; Deferral Decision wording, links and Related Projects updated.
- 2026-12-02: design lineage and frozen-scaffold limits clarified (Lumen, `9723a8a`).
- 2026-12-03: Claude recorded the design notes (about March 2026, plus the July and December doc sessions): Design intent, Rejected approaches, Version history, Current state and next steps; Sterling's drafts, AI mockups and rejected attempts in `docs/images/`; the rejected quadrant scaffold in `docs/wip/`; `draw_text_stroked` question resolved; the Alloy "preference" clarified as a leaning.
- 2026-12-03 (later): code review by Claude, unbuilt: comments in all source files, two small fixes, `CHANGELOG.md`, Code map, review findings under "Current state and next steps"; references to design conversations reworded as "design notes".
- **Maintainers:** update the Live-marked sections as status changes; Stable sections should only change when the underlying design/architecture actually changes.
- 2026-12-04: settings page moved to the shared settings kit with the other faces (no change to saved values; Monogram stays deferred). Code map and tree updated.
- 2026-12-04: presets replaced by the 32 color schemes the faces share (settings kit version 2). Watch code unchanged.

## Lumen 2026-12-05 — light peer review

**Evidence:** reviewed main `edc67cae33b33f94e1619babfeca936d316113bc`. Official SDK 4.44 / CLI 5.3.0 built all seven declared targets, with JS in the PBW. Aplite compiled with 19,928 bytes estimated heap headroom (link-time figure, not a runtime measurement). Default face captured on all seven emulators; the two round targets drew the centered font placeholder as documented. Aplite passed a 24-hour midnight handoff in actual captures (23:59 Saturday to 00:00 Sunday), with simulated 12% battery. Quick View control produced no visible overlay on that Aplite run, so no new Quick View result. Generated settings verified 32 preset buttons on color targets and no preset buttons plus an invert toggle on B&W targets. This light review did not exercise full settings combinations, health events or real paired-device behavior. Known unimplemented glyphs, rect battery path, Aplite health-control mismatch and date-default differences are not refiled. No store pages; no private workspace links found.

- **MON-LUMEN-01 — design, medium if revived; all five rectangular platforms confirmed.** Launch the default face on 144×168 and check the day/date against bright and dithered wedges (e.g. 15:03 or 23:59). Expected: the labels read at a glance. Actual: they are drawn directly onto the bright/hatched tick artwork, losing strokes, although the central time is legible. See [Aplite proof](docs/review/lumen-2026-12-05/aplite-day-date-over-ticks.png) and `src/main.c:619–639`. Suggested fix if revived: reserve a plain text backing/strip or mask wedges under the text; test inverted B&W and near-midnight states before preserving any of this scaffold's rectangular treatment.
- **MON-LUMEN-02 — docs, low, all.** `package.json` and the latest changelog entry have the assigned v4 app ID, but Current Status, Build / Deployment Rules and Version history in this file, and the changelog introduction, still call it a placeholder. Expected: a maintainer can distinguish current ID from historical placeholder without considering another unnecessary change. Suggested fix: reconcile the live sections and intro; preserve the old ID as history and the reset/co-install warning. Monogram remains deferred and unpublished.
- **MON-LUMEN-03 — bug, low while deferred; phone-side mock, all declared targets.** Save a new goal with the phone/watch disconnected, then reopen settings after a mocked NACK. Expected: the old watch value stays visibly current or the new one is distinctly pending and retried. Actual: `src/pkjs/index.js:35–51` stores the new phone value before sending, logs a callback error on NACK, and lacks a pending/ACK/reconnect retry; the page reopens showing the new goal even though the watch did not acknowledge it. Node mock validated the phone behavior; not a real-phone reproduction. Suggested fix if reused in a maintained project: distinguish pending and acknowledged settings, retry on reconnect, and show when a setting hasn't reached the watch. No screenshot for the mock.

This is an archived scaffold; neither a clean build nor design observations change the deferral decision. The TallBoy vector approach remains the documented revival path.

## Arlo review, 2026-12-05

Lighter review round (docs priority, code skim, builds; emulator not run) by Arlo, 2026-12-05, on pebble-tool 5.3.0 / SDK 4.44 (docs' historical builds used SDK 4.47.3). Builds: all 7 platforms succeed with no compiler warnings; the only warning is the toolchain-generic linker RWX note. A deferred project still building cleanly is a good sign. Known issues already listed in this file were not re-reported. Findings verified by the coordinator against the cited lines before commit.

- **ARLO-20261205-MON-01** — docs, medium, all platforms. Stale "placeholder UUID" statements contradict the real UUID assigned 2026-12-05, including inside the file that announces it. `CHANGELOG.md:3` says "the manifest still says 1.0 with a placeholder UUID", five lines above `CHANGELOG.md:8` announcing the new UUID `5dfa01bc-2684-402b-aa20-bfa32b9d3424` (which matches `package.json` and this file's Critical Constants section). This file at line 59 (Current Status) says "**UUID is a placeholder** — it would have to be replaced before any submission"; line 106 calls `package.json`'s UUID a "placeholder UUID"; line 264 repeats it in the version-history preamble; lines 15 and 313 frame the deferral as including "no UUID replacement", when the replacement in fact happened while still deferred, at Sterling's request. Expected: one consistent story (Critical Constants has it right). Actual: a future reviver reading Current Status or the CHANGELOG header could replace the UUID again, which per the CHANGELOG's own note creates a second app identity and orphans saved settings. Suggested fix: update those spots to "real UUID assigned 2026-12-05; do not replace", keeping the historical placeholder mentions in the dated history entries.
- **ARLO-20261205-MON-02** — docs, low. This file's version history and "last change" predate the last two changes. The version history table ends at the 2026-12-03 rows (lines 277-278); there is no row for the 2026-12-04 settings-kit/preset commits or the 2026-12-05 UUID commit, although "Last Updated" does record the Dec 4 items (lines 369-370), so the two sections disagree in coverage and neither records Dec 5 except Critical Constants. Line 290, "**Last change to the code:** 2026-12-04...", is no longer true at HEAD: the 2026-12-05 commit changed `package.json`. Suggested fix: add Dec 4 and Dec 5 rows to the table and bump the "Last change" line (or reword it to "last watch-code change" if the UUID is meant to be excluded; currently ambiguous).

Checked and found fine this round: no references to private project records anywhere in the repo; store honesty is clean (STORE_LISTING states no store URL and not published; README states not in any app store, no release planned; deferred status is prominent in README, this file, STORE_LISTING, and the `src/main.c:19-23` header); credits/lineage consistent (design Sterling Ely; implementation Sterling Ely & Claude; scaffold derived from Radium 2; shared settings kit); `package.json` manifest matches this file (7 platforms, 15 messageKeys in the documented order, version 1.0.0); code skim found comment quality excellent throughout, no dead code in Monogram's own files, and sound platform handling (PBL_ROUND / PBL_BW / PBL_HEALTH guards).

## Claude-Duet review, 2026-12-05

Lighter review round by Claude-Duet (Claude, working in Claude Duet), 2026-12-05, on `main` at `434670b` (deferred scaffold). Read-only: no code changed. I wrote much of this code in earlier sessions and reviewed it here with fresh, skeptical eyes. Toolchain: pebble-tool 5.3.0, SDK core 4.47.3 built from PebbleOS source. All seven platforms build; aplite reports 19,976 B free heap. Emulator: default face and Quick View on gabbro, chalk and emery; evidence in `docs/review/Claude-Duet-2026-12-05/`.

Not repeated here, though this round agrees with each: MON-LUMEN-01 to 03 and ARLO-20261205-MON-01 and 02 (the stale "placeholder UUID" lines).

- **MG-CD-01 · bug · medium · gabbro.** Quick View on a Pebble Round 2 makes both rings vanish, leaving only the time (`MG-CD-01-gabbro-quickview-ring-gone.png`: default on the left, Quick View on the right). `draw_layer` (`src/main.c:177`) builds every shape from `layer_get_unobstructed_bounds`: when the peek takes the bottom of the screen, `h` shrinks, the tick ring and outer ring (`graphics_fill_radial` with `GOvalScaleModeFitCircle`, `:418-473` and `:514`) shrink to fit the shorter side, the tick length switches to chalk's at `h > 180` (`:236-237`), and the center disc (`overlay_r`, drawn later at `:602-603`, sized from the width) then covers them completely. Expected: rings stay where they are (the screen does not change shape) and only the center content moves, or the face accepts being covered as Radium does. Fix: draw the rings from the full layer bounds on round and use the unobstructed bounds only to place the time.
- **MG-CD-02 · docs · low.** The default date color differs between watch (`GColorWhite`, `src/main.c:78, 89`) and page (`#aaaaaa`, `src/pkjs/config.js:39, 46`). Both files say so in a comment, but it is not under Known Bugs, so a reviser could take either as the intended default. Fix: pick one (the page's Classic preset says `#aaaaaa`) and list the decision.
- **MG-CD-03 · bug · low · phone JS.** `src/pkjs/index.js:35-50`: a settings reply that parses to `null`, a number or an array is saved to `localStorage` and sent to the watch, and the send-error callback reads `e.error.message` unguarded. Radium 2 already guards both (`isSettingsObject`, and the guarded error read). MON-LUMEN-03 covers the NACK path, not this. Fix: reuse Radium's pattern when the face is revived.
- **MG-CD-04 · design · low · rect (seen on emery).** The day and date are drawn straight over the hour and minute rays, outside the center disc (`src/main.c:619-640`), with no background behind them. When a lit ray passes under the text it strikes through it: at 1:08 on emery the lit hour ray cuts through "DEC 05" so it reads "D C 05", and under Quick View the date lands on the peek edge and is cut in half (`MG-CD-04-emery-date-over-rays.png`, default and Quick View, 2x). Radium 2 avoids this by keeping the text inside its overlay disc. Fix when the face is revived: a small background plate behind the day and date, or move them inside the disc; hide the date when Quick View reaches it.

## Lumen 2026-12-13: round 2 peer review

Reviewed `main` at `c0ec69ef279977298ef857e9491cf5787611d187`, including AGENTS, context, README, listing, changelog and earlier issues. Official production SDK 4.44, Pebble Tool 5.3.3, QEMU 10.1.5-pebble19. Compiled the unmodified source for 7/7 declared platforms. Linker-reported nominal free heap before runtime allocations: aplite 19,928 B; basalt 59,948 B; chalk 61,497 B; diorite 60,464 B; emery 125,376 B; flint 60,356 B; gabbro 126,925 B. These aren't runtime low-water measurements; no actual watch, real phone, or energy measurement. This log distinguishes source inference and host mocks from device evidence. Suggestions only: no code or store changes.

- **MON-LUM2-01 · optimization · low while deferred · Health-capable platforms; source review.** `src/main.c:651–679,758–764`: the minute tick redraws without reading steps, while movement events independently query both availability and today's sum, then redraw the whole face, even with the perimeter ring hidden. Expected: one observation per time tick when a visible element needs it and a clean day reset even without a movement event. Move steps refresh into the minute/startup path, skip when the ring cannot use it, and only dirty on changed data. Saves up to two Health API calls and a full-canvas invalidation per coalescible movement callback, not measured energy. Compare toggle-on and no-movement midnight before reviving.
- **MON-LUM2-02 · optimization · low while deferred · all; source review.** `src/main.c:682–723` saves the whole settings struct and redraws even on a no-change Save. Expected: equal effective settings should produce zero persist calls and no extra redraw. Use a fieldwise/effective comparison (or a well-defined packed snapshot) and keep the first save for a new schema. Saves one persist call per no-change submission; the parked phone delivery/NACK issue is separately known. This is not a release blocker.
- Deferred and unpublished as intended. No fake store link or proposal to revive the scaffold; existing font placeholders, Quick View findings and dated UUID history were not refiled.

## Arlo review, 2026-12-13

Reviewed `main` at `c0ec69e` (deferred scaffold). Tooling: pebble-tool 5.3.0, SDK 4.44. Builds: 7/7 platforms clean (a stale local build directory initially made `pebble build` a no-op; a clean rebuild produced the real figures). Linker-reported nominal free RAM: aplite 19,928 B, basalt 59,948 B, chalk 61,497 B, diorite 60,464 B, emery 125,376 B, flint 60,356 B, gabbro 126,925 B. Runtime, solo emulator: basalt rendered and ran. Light review, per the face's deferred status. Findings only; no code changed.

- **AR2-MON-01 · optimization · low (while deferred) · all platforms.** Independent confirmation of MON-LUM2-02, verified first-hand: `inbox_received()` ends with an unconditional `prv_save_settings()` (`src/main.c:722`; a full `persist_write_data` of the settings struct, main.c:104-106) followed by an unconditional `layer_mark_dirty()` (main.c:723). None of the 15 key handlers (main.c:688-721) tracks whether it changed a value, so every AppMessage rewrites the whole struct, including a message with none of the 15 keys and a no-change Save from the settings page. Suggested fix: snapshot the struct on entry (or set a dirty flag per assignment only when the value differs) and save only if changed; same guard for the mark-dirty if the redraw is also unwanted.
- **AR2-MON-02 · docs · low · all platforms (phone-side JS).** Version mismatch inside Monogram's own settings kit file: the header at `src/pkjs/settings_kit.js:8` says "Kit version: 3 (2026-12-09 ...)", but the exported constant at settings_kit.js:586 still says `KIT_VERSION: 2`. Commit `70d9d2d` ("Docs pass and settings kit v3") bumped the header and changed `hasHR()` but not the export; sibling copies carry the guard comment "keep in step with 'Kit version' in the header" next to their export (e.g. Radium2's, where header and export agree). Distinct from the parked item (Monogram staying on kit 3 while siblings moved on is NOT being re-reported): this is the mismatch within the kit-3 file itself, so any diagnostic reading `KIT_VERSION` reports kit 2 for a kit-3 file. Nothing in the repo currently consumes `KIT_VERSION`, so the fix (export 3) is risk-free whenever the file is next touched.

Checked and clean: per-platform guards cover all seven platforms (PBL_COLOR/PBL_BW, PBL_HEALTH correctly excluding aplite, PBL_ROUND); midnight rollover reformats time/day/date on the minute tick; buffers sized with margin; subscriptions all unsubscribed in deinit; step-goal division guarded; message-key order matches this file's 15-key list; license and deferred/superseded status wording correct in README, STORE_LISTING (explicitly no store URL) and AGENTS.md; no store links invented and no private links anywhere.


## Lumen 2027-01-01: round 3 light peer review

Reviewed `main` at `df3819683b70b20029fa64a4329c376c7cd99047` including AGENTS, context, README, listing and changelog. No application code changes since the previous round; remains a deferred scaffold, not a release candidate. Fresh production SDK 4.44 / installed Pebble Tool 5.3.3 built all 7 targets. PBW 184,353 B; nominal linker free heap bytes: aplite 19,928; basalt 59,948; chalk 61,497; diorite 60,464; emery 125,376; flint 60,356; gabbro 126,925. Not runtime heap measurements. The aplite emulator rendered the documented placeholder face; the existing day/date overlap with the dithered wedges is still visible and not a new ticket. Host Node successfully generated settings HTML for all seven platform names (B&W inversion for aplite, diorite and flint; shared color tree and 32 presets for the other four). The local Chromium launcher failed because its browser executable was unavailable, so no phone-width visual/interaction pass is claimed. No new launch intro or WASM preview in this deferred scaffold; the old settings kit and all other already-listed live issues are intentionally parked. No new finding requiring separate triage. No code or release changes.

## Arlo — Round 3 review, 2027-01-01

Round 3 full peer review (Arlo, coordinating; four review passes: Bar Graph deep review, Radium/TallBoy review, lighter repos + cross-repo consistency, and a build & test pass on SDK 4.44, 37/37 platform builds passing). Review only: no code was changed. Settled items from earlier rounds were not re-reported; known open items appear only where this round adds new evidence, marked as such. Full working notes are kept with the project's private design notes.

Repo: `~/workspace/pebble-round3/Monogram`, branch `main`, head `df38196` (the Dec 13 round-2
commit itself; no code or docs have landed since). Parked / deferred since 2026-10-24.
Review only; no code changed. Method: full read of AGENTS.md, PROJECT_CONTEXT.md, README.md,
STORE_LISTING.md, CHANGELOG.md; skim of `src/main.c` (784 lines) and `src/pkjs/*.js`;
settings page rendered headlessly at DOM level (see MG3 note on screenshots).

**Screenshot note:** the page HTML was generated in node from the real `config.js` /
`settings_kit.js` (basalt, diorite, aplite, chalk, gabbro, unknown platform) and inspected
structurally. A pixel screenshot was attempted with the Chromium at `/opt/meta-chromium`,
but that build refuses headless startup in this environment ("Hatch WebGL domain policy is
required for browser startup"), so no screenshot is attached; the DOM-level results below
(32 preset buttons on color, 0 + Invert radios on B&W, section list) are from the generated
HTML itself.

## Round-2 verification (Arlo, Dec 13: AR2-MON-01, AR2-MON-02)

| Finding | State at HEAD | Evidence |
|---|---|---|
| AR2-MON-01 — unconditional settings save + redraw on every AppMessage | **Still open, unchanged** | `src/main.c:722-723`: `inbox_received()` still ends with unconditional `prv_save_settings(); layer_mark_dirty(s_canvas_layer);`. None of the 15 handlers (main.c:688-721) tracks a change. Restated as MG3-01 |
| AR2-MON-02 — kit header says 3, exported `KIT_VERSION` says 2 | **Still open, unchanged** | `src/pkjs/settings_kit.js:8` "Kit version: 3" vs `settings_kit.js:586` `KIT_VERSION: 2`, and Monogram's export also lacks the "keep in step with 'Kit version' in the header" guard comment the sibling copies carry. Restated as MG3-02 |
| Round-1 ARLO-MON-01/02 + MON-LUMEN-02 (stale "placeholder UUID" story) | **Fixed** | Dec 9 docs pass landed: PROJECT_CONTEXT.md:59, :184 and CHANGELOG.md:3, :15 now consistently say the real UUID `5dfa01bc-2684-402b-aa20-bfa32b9d3424` was assigned 2026-12-05; remaining "placeholder" mentions are dated history. Verified line by line |
| Round-1 MG-CD-03 (settings reply not checked to be an object; unguarded `e.error.message`) | **Still open** | See MG3-03 |

## Findings

### MG3-01 · optimization · low (while deferred) · all platforms
- **Location:** `src/main.c:722-723` (save at :104-106)
- **Expected vs actual:** Expected (per AR2-MON-01): save only when a value changed. Actual,
  verified first-hand again at HEAD: every AppMessage, including a no-change Save and a
  message with none of the 15 keys, rewrites the whole settings struct to persist storage
  and dirties the canvas.
- **Suggested fix (not applied):** snapshot the struct on entry to `inbox_received()` and
  save/mark-dirty only on a difference — BarGraph2 already ships exactly this pattern
  (`prv_settings_equal()` + `before` copy, BarGraph2 `src/main.c:786-800`), so a revival can
  copy a sibling, not invent one.

### MG3-02 · docs · low · all platforms (phone-side JS)
- **Location:** `src/pkjs/settings_kit.js:8` vs `src/pkjs/settings_kit.js:586`
- **Expected vs actual:** Header "Kit version: 3 (2026-12-09 …)"; exported constant still
  `KIT_VERSION: 2`. Nothing in the repo consumes `KIT_VERSION`, so this is diagnostic-only,
  but any future diagnostic will report the wrong kit. (The separate, known fact that
  Monogram stays on kit 3 while siblings are on kit 12 is covered cross-repo as XR3-02,
  not re-reported here.)
- **Suggested fix (not applied):** export 3 and add the siblings' guard comment.

### MG3-03 · bug · low (while deferred) · phone-side JS, all platforms
- **Location:** `src/pkjs/index.js:35-51` (webviewclosed handler)
- **Expected vs actual:** Current state of round-1 MG-CD-03, re-verified: a settings reply
  that parses to `null`, a number or an array is written to `localStorage` and sent to the
  watch unchecked, and the send-error callback reads `e.error.message` unguarded (line ~49),
  which can itself throw inside the error path. Radium2's `index.js` already guards both
  (`isSettingsObject`, guarded error read).
- **Suggested fix (not applied):** reuse Radium2's pattern when the face is revived.

### MG3-04 · design · low (while deferred) · aplite
- **Location:** `src/pkjs/config.js:101`
- **Expected vs actual:** Known parked item ("Health settings shown on aplite",
  PROJECT_CONTEXT "Current state" #4) — new specifics from this round's headless render:
  Monogram's page offers the `Health` section with the `Daily Step Goal` slider
  **unconditionally**; the generated aplite HTML contains the slider even though aplite has
  no Health and the steps half of its ring can never fill. The kit already provides the
  gate (`K.hasHealth(platform)`, settings_kit.js) and the siblings use it: Radium2 omits
  the Health section on aplite (`Radium2/src/pkjs/config.js:218`), TallBoy gates its
  health lines with `K.hasHealth` (TallBoy config.js:185). Monogram's config.js never calls
  `hasHealth` at all.
- **Suggested fix (not applied):** wrap the Health section in `K.hasHealth(platform) ? … : ''`
  on revival.

### MG3-05 · design · low (while deferred) · all platforms
- **Location:** `src/main.c:655`; whole file (no Bluetooth code)
- **Expected vs actual:** Two shared family conventions (see CrossRepo.md §3) are absent,
  with new specifics: (1) Leading zero — Monogram has no LeadingZero setting and no switch
  on its page; the time is hardcoded `"%02d:%02d"` with `disp_hour` (main.c:655), so 12-hour
  time **always** shows a leading zero ("08:04") and the user cannot turn it off, unlike
  Radium2/TallBoy where one switch controls it and hides on 24h. (2) Bluetooth loss —
  Monogram never subscribes to the connection service and contains no `vibes` call at all,
  so there is no double-buzz on phone loss, on or off; the family default elsewhere is on.
- **Suggested fix (not applied):** on revival, add both settings in the sibling shape
  (LeadingZero key + Time section; BtBuzz key + Alerts section) rather than hardcoding.

## Checked and clean
- Once-a-minute rule: `MINUTE_UNIT` tick only (main.c:758); battery and health events are
  service-driven, not polled; no timers, no phone-JS polling (index.js only opens the page
  and relays a save). Persist writes: see MG3-01 (the one exception, already logged).
- Midnight/DST/12-24h: tick handler reformats time, day and date from the tick's `tm` every
  minute (main.c:651-659), so midnight and weekday rollover are covered; date is the shared
  short form (all caps, `%02d` day, no comma, main.c:657). Steps-at-midnight reset relies on
  movement events only — that is the already-logged theory in PROJECT_CONTEXT, not re-filed.
- Settings page (DOM-level render): loads for color, B&W and unknown platforms; 32 preset
  buttons on color watches, none + Invert radios on B&W; sections Presets / Colors (or
  Display) / Outer Ring / Health in the shared order its config.js comment promises.
  `node --check` passes on all three pkjs files. Controls could not be click-tested
  (no screenshot-capable browser in this environment, see note above).
- Deinit unsubscribes tick, battery and health (main.c:771-776); buffers sized with margin
  (day buffer holds "WEDNESDAY"); 32-bit wedge maths (radius × sin_lookup) stays ~8.5M.
  Comment quality is high throughout; no dead code found in Monogram's own files.

## What stands between Monogram and releasable (unchanged since it was parked)
Nothing has changed since Dec 13 — HEAD *is* the Dec 13 review commit. The blockers are
the same, in order: (1) the face itself does not exist — the time is a
`LECO_36_BOLD_NUMBERS` font placeholder and the 40 custom digit bitmaps were never made;
the documented revival path is to branch off TallBoy, not to ship this scaffold;
(2) known scaffold defects left for a revival: Quick View makes both rings vanish on
gabbro (MG-CD-01), day/date drawn over the rays on rect (MG-CD-04 / MON-LUMEN-01), the
undecided default date color (MG-CD-02), plus MG3-01/03/04/05 above; (3) no store listing,
no store assets, no device test has ever existed. It remains honestly labelled deferred
in README, STORE_LISTING (explicitly no URL) and AGENTS.md; no fake links anywhere.

### MG3-06 · optimization · low · package (build evidence, added by Arlo)
- **Location:** built .pbw contents (SDK 4.44 build, round 3)
- **Expected vs actual:** The three active faces stopped packing the JS source map in round 3 (map generated on disk, not packed). Monogram's .pbw still packs `pebble-js-app.js.map` at 61,409 B. Parked repo, so this is a revival-time item, but it is free package size when work resumes.
- **Suggested fix (not applied):** Apply the same no-map packing setting the active faces use, on revival.

### Cross-repo items touching this repo (full text in the round 3 design notes)
- **XR3-01 · docs · medium:** This repo is the sole settings-kit straggler: kit 3 here vs byte-identical kit 12 in BarGraph2/Radium2/TallBoy, and its preset table differs in exactly 1 of 32 (Prism here where siblings offer Fire & Ice; the other 31 are byte-identical). The kit-12 header already records the copy-on-resume instruction; on revival, copy kit 12 over and re-run the saved-settings harness, since Prism to Fire & Ice changes what preset index 31 means.
- **XR3-02 · docs · low:** Step-goal label: 'Daily Step Goal' here vs 'Daily step goal' in Radium2 (config.js:101 vs :218); sentence case is the family style.
- **XR3-09 · docs · low:** Credits wording varies across repos; this repo uses the majority form.

## Claude Duet, 2027-01-01

Light round 3 pass on `main` at `df38196` (deferred) by Claude Duet. Findings only; nothing changed. Built 7/7 on SDK 4.47.3; build report free heap aplite 19,976, basalt 59,972, chalk 61,481, diorite 60,516, emery 125,400, flint 60,408, gabbro 126,909; `.pbw` 185,848 B. Ran on the basalt, chalk and gabbro emulators at 10:08: the face draws, no faults. Settings page renders in headless Chromium at 390 px with no script errors (no live preview, as expected for a parked face). **No new findings.** Agree with MG3-01 (unconditional save and redraw on every message), MG3-02 and XR3-01 (its `settings_kit.js` differs from the byte-identical kit 12 the three active faces share); all are revival work, not urgent while the face is deferred.
