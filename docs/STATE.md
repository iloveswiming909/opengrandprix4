# STATE (generated 2026-12-30 18:13 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 7,742, accepted-runtime 388, deferred 414, todo 0, excluded 4,324; 85.646% of game code bytes.
- Active goal `race`: todo 0, deferred 139, accepted 4,324.
- Todo by size: <=48 0, 49-128 0, 129-256 0, 257-512 0, >512 0 (size in bytes: count).
- Names 11285 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 7602, fail 378, pass-pending-runtime 143.

## Now (2026-12-30, branch desktop/production-11)

Note `docs/SESSION-2026-12-27-desktop-p11.md`; open items `docs/ITEMS.tsv`. Checkpoint p11b: the p11 side branches are together,
85.62% of game-code bytes is verified, and items 51, 53, 54, 59 and 60 are closed. Item 57 is closed (0x0052fcbf, 30 Dec);
item 52 waits on the menu state (55); item 58 needs the hot-lap save state/image for 0x00531cc2. Item 64's mechanical skip sweep is
done: 31 passes, 147 timeouts, 64 coverage inputs, 8 other input/model rows. Next: item 55/56 state models, item 61 large functions
(0x005d09b0's cause is now input/model), item 63 AI-tick entry states, the owner's 30-minute capture run, and the lane-B retries of
the rows unblocked on 30 Dec (0x0054beac is now accepted; one remains claimed, two need second passes).

Regress of 30 Dec: 28 failures in 1,624 run (note section 8); 12 spec repairs are left, first the seven functions that need the
texture-manager state. Side branch desktop/p11-cdecl15 (emulator speed-up, item 57, five repairs) is ready to merge into production-11.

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
