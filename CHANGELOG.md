# Changelog

Monogram has never been released (the project is deferred; `appinfo.json` still says 1.0 with a placeholder UUID). This file records code changes since the original March 2026 scaffold. History before it is in `PROJECT_CONTEXT.md`, "Version history".

## Unreleased

### Fixed (2026-12-03, not built)
- Round watches (chalk, gabbro): the build would fail under CloudPebble's `-Werror`, because three locals used only for the rectangular day/date text were unused on round. Moved them into the rect-only block. No visible change.
- Settings page: a damaged saved copy on the phone stopped the page from opening, and an unreadable reply from the page threw an error. Both are now guarded; a damaged copy falls back to the page defaults.

### Changed (2026-12-03)
- Comments throughout `main.c`, `index.js` and `config.js`: file headers, what each function does and why, units and platform notes. No code change.

### Not fixed, listed for review
- See `PROJECT_CONTEXT.md`, "Current state and next steps" (rect battery ring fill direction, date-color default mismatch, and others).
