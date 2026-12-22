# STATE (generated 2026-12-22 17:51 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,660, accepted-runtime 320, deferred 247, todo 1,309, excluded 4,324; 48.951% of game code bytes.
- Active goal `race`: todo 331, deferred 186, accepted 3,942.
- Todo by size: <=48 165, 49-128 226, 129-256 326, 257-512 238, >512 354 (size in bytes: count).
- Names 11246 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 6512, fail 331, pass-pending-runtime 99.

## Now (2026-12-22 night, branch desktop/production-9)

Note `docs/SESSION-2026-12-22-desktop-p9.md` (sections 7 and 8: checkpoints p9b and p9c). Open items: `docs/ITEMS.tsv`.
PR #195 open (origin/main up to #196 merged). Lane B runs up to 8 workers incl. Claude Sonnet fill (`cc`), which share
the plan limit (measures in `progress/laneb.md`). p9c: lanec-19's three re-accepted; gate mismatches 0x00507a20
(accepted) and 0x0051d1a8 (accepted-runtime, nightly confirms); deferral sweep requeued 12 and ranked the rest
(rows 47-52). Item 40 waits on lane A1's capture-read fix. Renamed files need about three nights of nightly regress.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- P8b (section 8): constants 0x0088febc+8, 0x00817270..0x817388, 0x00893eb0+0x28, 0x00894054+0x30,
  0x00894088+0x22 (lanec-2), 0x009e8668..0x9e874c (lanec-3), 0x00b4772c+4 (new) kept exact-width, lead
  write scan clean. lanec-4's 11 0x004c9060 rows accepted one by one (rows 0x4c9298/0x4c930e: proof is
  "capacity > 0 means an allocated buffer"). 0x0050b27e heavy.json `ni_cases 0` scan claims confirmed.
  0x004c9060's heap-floor spelling (0x30000d30) accepted for now, replaced by A1 item 36. 0x00493aa0
  `0x493cec:taken` stays open (no waiver).
- P8 (section 6): dead waivers 0x004841d0 x2, 0x0048d8d0, 0x00494690 (`0x4947d2:taken`, 0x494a9e);
  `0x49490c:taken` refused; camera dispatch + CRT bytes are runtime/constant state (item 34); 0x004ae2c0
  two-spec union kept as evidence (item 35).
- Ckpt 9 and older: see the p7 note and `docs/c6/n8-rulings.tsv`; regress rule: only a gate mismatch is a break.

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
