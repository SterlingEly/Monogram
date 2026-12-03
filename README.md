# Monogram

> **DEFERRED (2026-10-24).** Sterling's decision: [TallBoy](https://github.com/SterlingEly/TallBoy) on round watches delivers about 90% of what Monogram was meant to be, so TallBoy is the project chosen for continued development. This repo is kept, not deleted, as design history and a possible future branch point. See [Status](#status).

> **Collaborators (human or AI):** read [`PROJECT_CONTEXT.md`](./PROJECT_CONTEXT.md) before making any code changes. It has current status, architecture, build rules, critical constants, and the deferral rationale and revival path.

A Pebble watchface concept built around custom monogram-style digit designs — tall vertical letterforms arranged within a circular boundary, inspired by traditional monogram aesthetics.

---

## Status

**Deferred (2026-10-24).** Superseded in practice by TallBoy. Not in any app store; no release is planned.

Store listing: **none**. Monogram has never been published, so there is no store page to link; [`STORE_LISTING.md`](STORE_LISTING.md) records that status. Code changes since the scaffold are in [`CHANGELOG.md`](CHANGELOG.md).

Why: TallBoy on round (Pebble Time Round, Pebble Round 2) already gets about 90% of the look Monogram was aiming for, without the 40 hand-drawn digit bitmaps this design needed.

Revival path: if a future TallBoy technique can dynamically push every digit bound out to fit the circle even more tightly, in the way a true monogram does, Monogram would be **branched off TallBoy** rather than revived from this scaffold — unless the same fit can simply be added to TallBoy itself, in which case no separate face is needed.

State at deferral: implementation scaffold only (derived from Radium 2). The overlay renders a `LECO_36_BOLD_NUMBERS` system-font placeholder. The 40 digit assets (10 digits × 4 positions) were never completed.

---

## Design

Designed by **Sterling Ely**.

- Round watches: digits fill the overlay circle, no day/date on face
- Rect watches: digits in overlay circle, day/date above/below outside the circle
- Outer ring: battery (right half) and step count (left half)
- Overlay always visible (no shake/art mode)

---

## Implementation

Implementation by Sterling Ely & Claude (Anthropic). Skeleton derived from [Radium 2](https://github.com/SterlingEly/Radium2). The checked-in scaffold is C with PebbleKit JS configuration. An Alloy rewrite was preferred during exploration, but never selected or built.

---

## Design history

The earliest recorded concept is from January 2026: place four custom numerals inside a round, traditional monogram. The Pebble adaptation and first glyph trial followed that initial concept. The scaffold preserved Radium 2’s ring and settings ideas, but the custom digit family was not completed. This repository documents the exploration, not a released watchface.

The look Sterling was after: four tall digit columns set into the circle like the letters of a circle monogram, the outer digits taking the circle as their outer edge, bold white strokes on a dark disc. His Photoshop drafts, the AI image attempts and the rejected programmatic experiments are in [`docs/images/`](docs/images/README.md); the reasoning is in `PROJECT_CONTEXT.md` ("Design intent" and "Rejected approaches").

## Scaffold targets (not a device-test matrix)

| Platform | Watch | Resolution | Colors |
|----------|-------|------------|--------|
| Aplite   | Pebble Classic / Steel | 144×168 | B&W |
| Basalt   | Pebble Time / Steel | 144×168 | color |
| Chalk    | Pebble Time Round | 180×180 | color |
| Diorite  | Pebble 2 | 144×168 | B&W |
| Emery    | Pebble Time 2 | 200×228 | color |
| Flint    | Pebble 2 Duo | 144×168 | B&W |
| **Gabbro** | **Pebble Round 2** | **260×260** | **color** |

---

## License

Copyright © 2026 Sterling Ely.

- **Code** (the C and JavaScript source and the build files) is licensed under the GNU General Public License, version 3 or (at your option) any later version. The full text is in [`LICENSE`](LICENSE).
- **Images and written material** (icons, screenshots and the Markdown documents) are licensed under [Creative Commons Attribution-ShareAlike 4.0 International](https://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0).

Both licenses let anyone share and adapt the work, as long as they credit the author and release their version under the same terms.
