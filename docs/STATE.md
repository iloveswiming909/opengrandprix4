# STATE (generated 2027-01-01 12:24 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 8,538, accepted-runtime 0, deferred 1, todo 0, excluded 4,329; 99.996% of game code bytes.
- Active goal `race`: todo 0, deferred 1, accepted 4,462.
- Todo by size: <=48 0, 49-128 0, 129-256 0, 257-512 0, >512 0 (size in bytes: count).
- Names 11321 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 7927, fail 371, pass-pending-runtime 98.

## Now (2027-01-01, branch desktop/production-11)

Checkpoint p11d: every queued function is accepted except 0x0053740d (62 bytes, owner's ruling). 99.996% of GP4's own code bytes. The
denominator changed on 1 January: excluded rows (libraries, false starts, data) no longer count; the old figure would be 92.54%.
Note: `docs/SESSION-2026-12-27-desktop-p11.md`, section 10. Open items: `docs/ITEMS.tsv` (63, 66, 71).

Next: let the nightlies recheck everything against the changed gate (about four nights); then stronger proof for the weak accepts
(note sections 9 and 10; item 63, AI ticks as real states); then the later parts of the definition of done: names and
structures, and the standalone exe. Many accepts prove a caller against modelled callees, not the callees together.

## Open decisions (owner)

- 0x0053740d: how to express a function that saves esp and a landing address.
- Item 71: recover ten dead functions, or leave them out.
- Deleting anything in `build/captures/` (drive C: has about 5 GB free, which is what a nightly needs).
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
