# STATE (generated 2026-12-20 16:52 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,541, accepted-runtime 323, deferred 243, todo 1,430, excluded 4,327; 44.596% of game code bytes.
- Active goal `race`: todo 455, deferred 182, accepted 3,826.
- Todo by size: <=48 155, 49-128 223, 129-256 329, 257-512 324, >512 399 (size in bytes: count).
- Names 672 (135 confirmed); 0 proposals open.
- Last regress verdicts: pass 6218, fail 369, pass-pending-runtime 231.

## Now (2026-12-20 evening, branch desktop/production-8, PR #143)

Note `docs/SESSION-2026-12-20-desktop-p8.md` (sections 7-9). origin/main (#122-#141) merged under `state/INGAME`;
the driver the owner restarted at 11:02 kept running (#130 changed only `--report` printing). Item 32 requeues done
(15 deferrals); no-model re-accept batch, laptop names and module idioms in. **Tonight's nightly is a full regress**
(emu.py changed): timeouts are real since #135, so read every timeout row again.

**Next checkpoint list (p8 note, section 9):** A1 35, 36 (vector-state schema), 40 (capture-replay cost). A2 8, 11, 12, 18, 23, 30,
31, 34, 37 (FileTimeToLocalFileTime). C 5, 7, 15, 19, 21, 22b, 24, 25, 28, 29, 38 (vec layouts 0x0044ef50,
0x00450b20), 39 (crt_filex follow-ups, ReadFile D2 specs). Closed today: 6, 9, 10, 13, 14, 20, 22a, 26, 27, 32, 33.

**gp4-decomp import** (`docs/tasks/GP4DECOMP-IMPORT.md`, owner 2026-12-20): step 1 needs no model (about 10,600
provisional names from the committed TSVs). Steps 2-6 go to whichever plan has headroom (Devin D18).

## Open decisions (owner)

- Deleting anything in `build/captures/`.
- 0x00536096 `FileRecord_Save` no longer probes clean (hidden-input timeouts in its success-path loops, lane C
  batch 7 note section 4): change the budget, the noise model or its spec? Re-read after tonight's nightly first.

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
