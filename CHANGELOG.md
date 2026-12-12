# Changelog

Monogram has never been released (the project is deferred; the manifest says 1.0, and the app ID has been its own since 2026-12-05). This file records code changes since the original March 2026 scaffold. History before it is in `PROJECT_CONTEXT.md`, "Version history".

## Unreleased

### AGENTS.md for coding agents (2026-12-12; docs only)
- New `AGENTS.md`: a short entry point for AI coding agents, following the open AGENTS.md convention. It points to `PROJECT_CONTEXT.md`, the build and test commands and the store listings, and states the working rules. No code change.

### Docs pass, settings kit v3 (2026-12-09)
- **Docs brought current:** the stale "placeholder UUID" lines, the version history and the last change in `PROJECT_CONTEXT.md`, and the open review items listed under Known Bugs.
- **Settings kit v3** (shared with Radium 2, TallBoy and Bar Graph 2): a platform the page doesn't recognize is no longer offered heart rate; it is still offered color and Health.

### A real app ID (2026-12-05)
- The UUID is now `5dfa01bc-2684-402b-aa20-bfa32b9d3424`, a random (version 4) UUID, at Sterling's request. The old one, `a1b2c3d4-e5f6-7890-abcd-ef1234567890`, was a hand-typed placeholder.
- On a watch this is a new app: a build with the new ID installs beside any copy with the old one (remove the old Monogram by hand), and settings start from the defaults, on the watch and on the phone, because both are stored per app ID.

### Colors: the shared presets (2026-12-04)
- The 24 Monogram-only presets are replaced by the 32 color schemes every face now shares (settings kit version 2), in four rows of eight in spectrum order: Dark, Light, Color and Special. Index 3 is Monogram's own Classic, its default look (white hours, gray minutes on black). Each scheme maps onto Monogram's 12 color slots; the date takes the scheme's info-line shade where it reads at 3:1 on the background, else white or black.
- Watch code and saved settings are unchanged. Built for all seven platforms (SDK 4.47.3); every preset sent to the basalt emulator. Not tried on a phone or a watch.

### Changed (2026-12-04)
- Settings page rebuilt on the shared settings kit (`src/pkjs/settings_kit.js`), the same layout, controls and color picker as Radium 2, TallBoy and Bar Graph 2. Same 24 presets, same color tree (Text, Lit, Unlit, Base), Invert on black & white, ring toggle and step-goal slider. Monogram's own theme: a white, heavy, spaced-out title.
- `index.js` now passes the watch's platform name to the page (or nothing, when the phone can't say), and the page decides from it whether to show colors. Before, it passed "bw" or "color".
- The presets are now hidden on black & white watches, like the color tree; they only set colors, which those watches don't draw.
- What the page saves is unchanged: checked in a test harness against the old page, 40 cases (every platform, empty, partial and full saved settings), all 15 values identical.

### License (2026-12-03)
- Added `LICENSE`: the code is GPL-3.0-or-later. Images and written material are CC BY-SA 4.0. Details in the README's "License" section. This replaces the README's earlier one-word "MIT" line, which had no license file behind it.

### Fixed (2026-12-03)
- Build: the 2015-style `appinfo.json` is converted to `package.json` (same UUID, version, platforms, capabilities and message-key order, plus the `Health` permission) with the standard SDK `wscript`. Builds for all seven platforms on SDK 4.47.3; checked on the emulator.
- Round watches (chalk, gabbro): three locals used only for the rectangular day/date text were unused on round and gave compiler warnings (SDK 4.47.3 keeps unused variables as warnings; whether CloudPebble's older toolchain made them errors is not verified). Moved them into the rect-only block. No visible change.
- Settings page: a damaged saved copy on the phone stopped the page from opening, and an unreadable reply from the page threw an error. Both are now guarded; a damaged copy falls back to the page defaults.

### Changed (2026-12-03)
- Comments throughout `main.c`, `index.js` and `config.js`: file headers, what each function does and why, units and platform notes. No code change.

### Not fixed, listed for review
- See `PROJECT_CONTEXT.md`, "Current state and next steps" (rect battery ring fill direction, date-color default mismatch, and others).
