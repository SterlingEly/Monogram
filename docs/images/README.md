# Monogram images

Design and exploration images for the deferred Monogram face. None of these is a screenshot of the face running; the face never rendered its intended digits (the build still draws a LECO system-font placeholder).

All dates are approximate: the images come from the Monogram design chat, which ran in about March 2026, before the repo's 2026-03-12 context seed (which already summarizes the failed attempts). Exact upload dates were not visible when this was exported on 2026-12-03.

| File | Date | By | What it shows |
|---|---|---|---|
| `2026-03-sterling-draft-AAAA.jpg` | ~2026-03 | Sterling Ely (Photoshop) | Four "A"s as the style target: white strokes on a dark disc inside a thin white ring. Outer letters use the circle arc as their outer side; tops are arcs clipped by the circle; the crossbars line up at the center. |
| `2026-03-sterling-draft-0000-with-guides.jpg` | ~2026-03 | Sterling Ely (Photoshop) | Four "0"s with the Photoshop guides visible: strokes and gutters sit on an even vertical guide grid, and tops/bottoms are arcs of the inner circle. |
| `2026-03-sterling-draft-1111.jpg` | ~2026-03 | Sterling Ely (Photoshop) | Four "1"s in a lighter variant: thinner bars, cut flags, bottoms clipped by the circle, so the outer two are shorter than the inner two. |
| `2026-03-chatgpt-mockup-8888.jpg` | ~2026-03 | ChatGPT image generation, prompted by Sterling | A good-looking one-off "8888" monogram (oval frame). The look worked; it could not be repeated consistently across digits. |
| `2026-03-chatgpt-mockup-0000-9999.jpg` | ~2026-03 | ChatGPT image generation, prompted by Sterling | Attempt at the full digit set, 0000 to 9999. Sterling described these as "distorted": proportions and frames vary from digit to digit. |
| `2026-03-claude-early-quadrant-concept.png` | ~2026-03 | Claude (Python/PIL) | The first throwaway concept: digits in a 2×2 grid with generic geometric numerals. Rejected; the layout is four columns in one row. Code: [`../wip/2026-03-quadrant-concept-scaffold.md`](../wip/2026-03-quadrant-concept-scaffold.md). |
| `2026-03-claude-rejected-programmatic-attempts.png` | ~2026-03 | Claude (Python/PIL) | Contact sheet of 19 programmatic glyph attempts in order (rings, ovals, stretched A/B/C letterforms, parameter sweeps, "1111" crescents). All rejected; see `PROJECT_CONTEXT.md`, "Rejected approaches". Assembled 2026-12-03 from the chat's saved outputs. |

## Not included

- **Third-party monogram references.** Sterling shared five reference images of commercial circle-monogram lettering (a black "ABC", a sheet of colored three-letter monograms, an embroidery "AAAA … IIII" sheet, a full A–Z alphabet sheet, and a white "ABC" car decal). They are other people's work, so they are not in this public repo. They are described in `PROJECT_CONTEXT.md` ("Design intent"). Sterling said these "pretty much were my starting designs, just with letters".
- **Photoshop source files** (PSD) and any digits beyond the three drafts above have not been recovered.
