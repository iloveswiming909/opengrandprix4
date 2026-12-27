# STATE (generated 2026-12-26 23:00 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 7,511, accepted-runtime 409, deferred 577, todo 47, excluded 4,324; 71.819% of game code bytes.
- Active goal `race`: todo 29, deferred 249, accepted 4,185.
- Todo by size: <=48 15, 49-128 9, 129-256 22, 257-512 1, >512 0 (size in bytes: count).
- Names 11249 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 7389, fail 347, pass-pending-runtime 183.

## Now (2026-12-25, branch desktop/production-10)

Note `docs/SESSION-2026-12-25-desktop-p10.md`. Open items: `docs/ITEMS.tsv`.
Checkpoint p10a: lane A2's #206 merged, 141 local lane B accepts and both rented-machine batches are in. The queue was empty
on 25 Dec: what is left is mostly deferred on layouts, models and unaccepted callees. Nightlies 23-25 Dec: no new output
mismatch. Sunday 27 Dec 03:00 is the full regress: nothing touching `gp4re/` or `specs/constants.json` merges after that until it ends.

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
