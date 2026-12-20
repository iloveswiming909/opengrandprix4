# STATE (generated 2026-12-20 02:40 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,483, accepted-runtime 327, deferred 198, todo 1,527, excluded 4,327; 43.015% of game code bytes.
- Active goal `race`: todo 553, deferred 137, accepted 3,771.
- Todo by size: <=48 161, 49-128 273, 129-256 367, 257-512 322, >512 404 (size in bytes: count).
- Names 276 (121 confirmed); 0 proposals open.
- Last regress verdicts: pass 6151, pass-pending-runtime 256, fail 179.

## Now (2026-12-20, branch desktop/production-8)

Note `docs/SESSION-2026-12-20-desktop-p8.md` (section 6). #118-#121 merged before the 03:00 nightly; D14 landed, so
`gp4re/` pull requests merge at any checkpoint. **`state/STOP` is set: the old driver exits after dv126/dv127; owner
restarts it** (section 6). Item 32 (Unicorn timeout units) merges as soon as it lands, then timeout requeues.

**Next checkpoint list (p8 note):** A1 **32 first**, 9, 10, 14, 20, 26, 35. A2 8, 11, 12, 13, 18, 22a, 23, 24,
25, 27, 30, 31, 34. C 5, 6, 7, 15, 19, 21, 22b, 24, 25, 28, 29.

**gp4-decomp import** (`docs/tasks/GP4DECOMP-IMPORT.md`, owner 2026-12-20): step 1 needs no model (about 10,600
provisional names from the committed TSVs). Steps 2-6 go to whichever plan has headroom (Devin D18).

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- P8 (section 6): dead waivers 0x004841d0 x2, 0x0048d8d0, 0x00494690 (`0x4947d2:taken`, 0x494a9e);
  `0x49490c:taken` refused (no rounding-aware proof); camera dispatch + CRT bytes are runtime/constant state, not
  layouts (item 34); 0x004ae2c0 two-spec union kept as evidence, no waiver (item 35).
- Ckpt 9 (p7 note): dead waivers 0x0045eda0, 0x005bcc50, 0x00471ce0, 0x00475b40, 0x00535d14 (0x535fe1 refused),
  wave k 0x0050aa00, 0x004ddee0; fault waivers 0x004c6550, 0x00467b50, 0x004df470, 0x00485080, 0x005badf0.
  Regress: only a gate mismatch is a break; 58 new fails, 0 breaks (50 D2, 1 timeout 0x005b4480, 7 stale).
- Older (ckpt 3-8, see their notes): waivers 0x005aa160, 0x004d4b50, 0x004d2980, 0x004d2330; 0x004302e7 kept as
  a start; sprintf 0x005db088; N8 and extent rulings (`docs/c6/n8-rulings.tsv`, `docs/boundaries/`); D4 phase 6
  route (lead batch through `work try --accept`); 0x004d5140/0x00463160 uninitialised-stack gate fix, no waiver.

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
