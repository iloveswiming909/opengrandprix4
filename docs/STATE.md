# STATE (generated 2026-12-20 01:10 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,480, accepted-runtime 327, deferred 191, todo 1,530, excluded 4,327; 42.556% of game code bytes.
- Active goal `race`: todo 556, deferred 130, accepted 3,768.
- Todo by size: <=48 161, 49-128 273, 129-256 367, 257-512 322, >512 407 (size in bytes: count).
- Names 276 (121 confirmed); 0 proposals open.
- Last regress verdicts: pass 6151, pass-pending-runtime 256, fail 179.

## Now (2026-12-20, branch desktop/production-8)

Session note `docs/SESSION-2026-12-20-desktop-p8.md`. The lane B driver is running (dv081-dv119+); it pauses for
the 03:00 nightly, which is a broad regress after #112-#114 and #117. Fixed tonight: the whole-set link (0x005a7f80
`unk_010` -> `object_010`), which had blocked every accept since ckpt 9c. 0x004ff550 was accepted under #117.
Items 1-4 and 16 are closed and 12 is reopened (A2). No `gp4re/`, `config/` or runtime merges before the 21 Dec checkpoint.

**Next checkpoint list (one list for the Devin lanes, every item marked in the p8 note):**
- A1 (gate, harness, oracle): 9, 10, 14, 20, 26.
- A2 (models, stubs, tools): 8, 11, 12, 13, 18, 22a, 23, 24 (MoveFileA), 25 (GetInfo, heap block), 27, 30.
- C (specs, layouts, strengthen): 5, 6, 7, 15, 19, 21, 22b, 24 (layouts, strengthen), 25 (list, strengthen), 28, 29.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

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
