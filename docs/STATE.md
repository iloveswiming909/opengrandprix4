# STATE (generated 2026-12-29 13:54 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 7,671, accepted-runtime 406, deferred 433, todo 19, excluded 4,324; 83.701% of game code bytes.
- Active goal `race`: todo 8, deferred 153, accepted 4,297.
- Todo by size: <=48 1, 49-128 0, 129-256 7, 257-512 1, >512 10 (size in bytes: count).
- Names 11278 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 7492, fail 350, pass-pending-runtime 176.

## Now (2026-12-29, branch desktop/production-11)

Note `docs/SESSION-2026-12-27-desktop-p11.md`. Open items: `docs/ITEMS.tsv` (rows with lane `lead` are the lead's until the
deferrals are cleared, owner 26 Dec). Checkpoint p11a: the 27 Dec full regress is triaged, liveness v20, file contents in specs
(`files=`), the path, ini, heap, gdi32 and file-mapping models, the stack fill and per-path flags are merged. The unfinished
functions went from 341 KB to about 151 KB; the cause table is in section 3 of the note. Next: Opus workers on the rest of the
large functions; item 64 (accepted-runtime sources verified again without their skip); the owner's 30-minute capture run (steps
in section 5 of the note); the full recheck needs three more nightlies.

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
