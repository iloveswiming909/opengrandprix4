# STATE (generated 2026-12-17 14:12 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,124, accepted-runtime 324, deferred 153, todo 1,936, excluded 4,327; 35.224% of game code bytes.
- Active goal `race`: todo 933, deferred 92, accepted 3,438.
- Todo by size: <=48 167, 49-128 333, 129-256 601, 257-512 333, >512 502 (size in bytes: count).
- Names 233 (120 confirmed); 0 proposals open.
- Last regress verdicts: pass 6016, pass-pending-runtime 310, fail 129.

## Now (2026-12-17, branch desktop/production-4)

Session note `docs/SESSION-2026-12-17-desktop-p4.md`: race checks (runtime preflight/verify), M3 hooks-off
x2 diverges at step 1 (ccSpeed: per-run random state; M3 paused), capture c1e (3.1 GB, counts), D3D pilot
IDENTICAL (paused saved game), nightlies 12-13..12-17 clean, checkpoint 6 done and frozen as h
(0x005aa600 accepted). Next: the note's "Next" list (derive c1e, waves on h).

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160 (6 blocks); 0x004d4b50, 0x004d2980, 0x004d2330
  (blocks + taken directions, faults 0x4d4b6b, 0x5ab790, 0x5ab600; ckpt 4-5).
- 0x004302e7 kept as a start (0x0042ff39 accepted, tail-calls it); 0x005db088 named ReplaceWildCards but is
  sprintf at GetFont's call (L4).
- N8 `docs/c6/n8-rulings.tsv` (+0x005cfd20, 0x005bd470 R2); extent merges in
  `docs/boundaries/rulings-manual.tsv` (0x005cd4d0, 0x005bd760, 0x005cd420).
- Ckpt 3 gates re-verified on 331 functions, not all (nightly does it).

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
