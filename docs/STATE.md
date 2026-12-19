# STATE (generated 2026-12-19 14:23 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,321, accepted-runtime 319, deferred 180, todo 1,715, excluded 4,327; 38.47% of game code bytes.
- Active goal `race`: todo 711, deferred 120, accepted 3,630.
- Todo by size: <=48 161, 49-128 306, 129-256 472, 257-512 322, >512 454 (size in bytes: count).
- Names 252 (121 confirmed); 0 proposals open.
- Last regress verdicts: pass 6151, pass-pending-runtime 256, fail 179.

## Now (2026-12-19, branch desktop/production-6)

Session note `docs/SESSION-2026-12-18-desktop-p6.md`: checkpoint 8 (merge, Devin notes acted on, PR #87), then
wave j: 126 functions accepted by Sonnet <=256 B + Opus retries (10/12), 14 deferred (heap model, COM models,
dead code); waiver 0x00494e60; tips in regs/win32/cpp/specs. Next: wave k on the same rules; Devin works the
note's "Next checkpoint" items 1-16.

## Open decisions (owner)

- Deleting anything in `build/captures/`.
- Coverage waivers for provably dead code (4 deferrals: 0x005bcc50, 0x0045eda0, 0x00471ce0, 0x00475b40; session note p6).

## For weekly review (lead rulings)

- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160 (6 blocks); 0x004d4b50, 0x004d2980, 0x004d2330
  (blocks + taken directions, faults 0x4d4b6b, 0x5ab790, 0x5ab600; ckpt 4-5).
- 0x004302e7 kept as a start (0x0042ff39 accepted, tail-calls it); 0x005db088 renamed sprintf (p5, laptop request).
- N8 `docs/c6/n8-rulings.tsv` (+0x005cfd20, 0x005bd470 R2); extent merges in
  `docs/boundaries/rulings-manual.tsv` (0x005cd4d0, 0x005bd760, 0x005cd420).
- Ckpt 3 gates re-verified on 331 functions, ckpt 7 on 48, not all (nightly does it).
- DirectSound enumeration level (b) built by Devin (#80); 0x004d5140 still blocked (ruling below).
- D4 phase 6 re-accept route (ckpt 8): no-model lead batch, twin-script style: each `tools/phase6_apply.py`
  candidate through `work try --accept` as lead between waves; passes accepted, failures left alone.
- 0x004d5140 hidden-input `ebx` (ckpt 8): no waiver, no declared register; gate fix (same deterministic
  fill of uninitialised stack in both runs, read-before-write = uninitialised, not hidden input), also for 0x00463160.

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
