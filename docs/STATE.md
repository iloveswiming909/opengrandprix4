# STATE (generated 2026-12-17 19:05 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,161, accepted-runtime 324, deferred 161, todo 1,891, excluded 4,327; 35.884% of game code bytes.
- Active goal `race`: todo 887, deferred 101, accepted 3,475.
- Todo by size: <=48 161, 49-128 325, 129-256 590, 257-512 323, >512 492 (size in bytes: count).
- Names 234 (121 confirmed); 0 proposals open.
- Last regress verdicts: pass 6027, pass-pending-runtime 302, fail 126.

## Now (2026-12-17, branch desktop/production-5)

Session note `docs/SESSION-2026-12-17-desktop-p5.md`: laptop requests answered (0x0046f850, 0x005a49c6, session 26
re-adoption, sprintf); checkpoint 7 = L8 models (wall clock: 7 runtime -> accepted; DirectSound #2 (a) +
IKsPropertySet: 0x005ae370 accepted, 13 EAX setters re-verified) + M3 seed pin (`--pin-seed`), frozen as wave i;
c1e derived (+8 functions with states). Next: waves on i; owner: M3 step 3 pinned, D3D pilot hooks on.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160 (6 blocks); 0x004d4b50, 0x004d2980, 0x004d2330
  (blocks + taken directions, faults 0x4d4b6b, 0x5ab790, 0x5ab600; ckpt 4-5).
- 0x004302e7 kept as a start (0x0042ff39 accepted, tail-calls it); 0x005db088 renamed sprintf (p5, laptop request).
- N8 `docs/c6/n8-rulings.tsv` (+0x005cfd20, 0x005bd470 R2); extent merges in
  `docs/boundaries/rulings-manual.tsv` (0x005cd4d0, 0x005bd760, 0x005cd420).
- Ckpt 3 gates re-verified on 331 functions, ckpt 7 on 48, not all (nightly does it).
- DirectSound enumeration level (b) (callbacks) not built: one todo function (0x004d5140) only (p5).

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
