# STATE (generated 2026-12-19 23:30 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,474, accepted-runtime 327, deferred 193, todo 1,540, excluded 4,327; 42.035% of game code bytes.
- Active goal `race`: todo 566, deferred 132, accepted 3,762.
- Todo by size: <=48 161, 49-128 273, 129-256 366, 257-512 322, >512 418 (size in bytes: count).
- Names 262 (121 confirmed); 0 proposals open.
- Last regress verdicts: pass 6151, pass-pending-runtime 256, fail 179.

## Now (2026-12-19, branch desktop/production-7)

Session note `docs/SESSION-2026-12-19-desktop-p7.md`: checkpoint 9 (merge #90-#100, regress triage: 0 real
breaks, dead-code and fault waivers, laptop sessions 29-31 adopted, lane B names), phase 6 batch, then wave k
closed early after 2 batches (99 accepts, 12 deferred) when the worker bands moved to Devin's SWE pool. Devin
works the p6 note's items 1-16 and p7's 17-25.

**Next (owner, 2026-12-19, `docs/PLAN-2026-12-19-devin-first.md`):** no wave k. Lane B moves to
`tools/laneb_driver.py` (headless Devin SWE, every size; the owner starts it after this merge). The lead's
Claude budget goes to the daily checkpoint, the driver's report and Opus retries. Split the open p6/p7 "Next
checkpoint" items by lane:
- A1 (gate, harness, oracle): 9, 10, 14, 20.
- A2 (models, stubs, tools): 8, 11, 13, 17, 18, 23, and 22's ReadFile model.
- C (specs, layouts): 5, 6, 7, 15, 19, 21, and 22's specs for the D2 functions.

Items 1-4, 12 and 16 look closed by #97-#102 and the 6 h lease; the lead confirms.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- Ckpt 9 (p7 note): dead-code waivers (owner ruling 12-19; `dead:` reason prefix) 0x0045eda0, 0x005bcc50,
  0x00471ce0, 0x00475b40, 0x00535d14 (0x535fe1 refused); fault waivers 0x004c6550, 0x00467b50. Regress rule: only
  a gate mismatch is a break; 58 new fails, 0 breaks (50 D2, 1 timeout 0x005b4480, 7 stale try verdicts).
- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160 (6 blocks); 0x004d4b50, 0x004d2980, 0x004d2330
  (blocks + taken directions, faults 0x4d4b6b, 0x5ab790, 0x5ab600; ckpt 4-5).
- 0x004302e7 kept as a start (0x0042ff39 accepted, tail-calls it); 0x005db088 renamed sprintf (p5, laptop request).
- N8 `docs/c6/n8-rulings.tsv` (+0x005cfd20, 0x005bd470 R2); extent merges in
  `docs/boundaries/rulings-manual.tsv` (0x005cd4d0, 0x005bd760, 0x005cd420).
- Ckpt 3/7 gates re-verified on 331/48 functions (nightly does the rest); DirectSound level (b) by Devin (#80).
- D4 phase 6 re-accept route (ckpt 8): no-model lead batch, twin-script style: each `tools/phase6_apply.py`
  candidate through `work try --accept` as lead between waves; passes accepted, failures left alone.
- 0x004d5140 hidden-input `ebx` (ckpt 8): no waiver, no declared register; gate fix (same deterministic
  fill of uninitialised stack in both runs, read-before-write = uninitialised, not hidden input), also for 0x00463160.

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
