# Changelog

Monogram has never been released (the project is deferred; the manifest still says 1.0 with a placeholder UUID). This file records code changes since the original March 2026 scaffold. History before it is in `PROJECT_CONTEXT.md`, "Version history".

## Unreleased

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
