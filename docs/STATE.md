# STATE (generated 2027-01-01 02:45 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 8,005, accepted-runtime 372, deferred 143, todo 3, excluded 4,324; 90.05% of game code bytes.
- Active goal `race`: todo 0, deferred 68, accepted 4,388.
- Todo by size: <=48 1, 49-128 1, 129-256 0, 257-512 0, >512 1 (size in bytes: count).
- Names 11321 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 7630, fail 392, pass-pending-runtime 115.

## Now (2027-01-01, branch desktop/production-11)

Note `docs/SESSION-2026-12-27-desktop-p11.md` (section 9: callee models and the cause table of every open function); open items
`docs/ITEMS.tsv`. Checkpoint p11c: 90.05% of game-code bytes verified, 167 functions (42,831 bytes) open. Items 51 to 54, 57, 59, 60
and 62 are closed; 55 and 56 landed as callee models (`model=` in a spec, contracts in `specs/callee_models.json`).

Next: the remaining callers whose callees can be modelled (cause table, row "callee model possible"), the gate changes of items 65 to 68
together at one checkpoint, the COM and Windows models the table names, the track builder 0x00553f72, and the race start-up 0x00495f00.
An accept through callee models proves the caller for the modelled outcomes, not the callees.

## Open decisions (owner)

- Deleting anything in `build/captures/`.
- The 30-minute capture run (steps: p11 note, section 5).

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
