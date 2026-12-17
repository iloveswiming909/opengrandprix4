# STATE (generated 2026-12-17 12:52 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,123, accepted-runtime 324, deferred 156, todo 1,935, excluded 4,326; 35.217% of game code bytes.
- Active goal `race`: todo 933, deferred 93, accepted 3,437.
- Todo by size: <=48 167, 49-128 333, 129-256 601, 257-512 332, >512 502 (size in bytes: count).
- Names 233 (120 confirmed); 0 proposals open.
- Last regress verdicts: pass 6016, pass-pending-runtime 310, fail 129.

## Now (2026-12-17, branch desktop/production-4)

Session note `docs/SESSION-2026-12-11-desktop-p3.md`: checkpoints 4-5, big lane (7/10, 223.4K/accept),
layouts (view stack, Class_005f0e3c, font manager), wave g (45 Sonnet, 57.3K/accept), audit (0x005ca570
fixed). Rules frozen as g. Nightly 12-12 read: 3 real breaks, requeued (0x005be2f0, 0x005cf320, 0x004cabf0).
Production 4 (`docs/SESSION-2026-12-17-desktop-p4.md`): race check, nightlies, checkpoint 6, waves.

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
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (17 Dec run did not count: no M3 watches, sound on, 2 rewinds);
4 M3 on; 5 capture; 6 D3D pilot.
