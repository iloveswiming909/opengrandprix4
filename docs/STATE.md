# STATE (generated 2026-12-18 07:59 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,186, accepted-runtime 313, deferred 165, todo 1,873, excluded 4,327; 36.691% of game code bytes.
- Active goal `race`: todo 869, deferred 105, accepted 3,489.
- Todo by size: <=48 161, 49-128 326, 129-256 593, 257-512 323, >512 470 (size in bytes: count).
- Names 251 (121 confirmed); 0 proposals open.
- Last regress verdicts: pass 6057, pass-pending-runtime 308, fail 131.

## Now (2026-12-18, branch desktop/production-6)

Session note `docs/SESSION-2026-12-18-desktop-p6.md`: checkpoint 8 = merge of #80/#81/#84-#86 (wave i closed),
the three Devin notes' "For the lead" handled (9/10 re-verified without `emu=skip`, 5 requeued, 17 lane B names
provisional, 4 worker tips), Devin pilot of 30 (49-256 B) + 4 `--addr` retries listed. Next: wave j (Sonnet
`--max-size 256`, one Opus retry, at most 6 next to Devin's 4); owner: new Devin lane B session + D0 live check.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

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
