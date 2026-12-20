## Now (2026-12-20, branch desktop/production-8)

Session note `docs/SESSION-2026-12-20-desktop-p8.md`. The lane B driver runs headless and pauses for the 03:00
nightly, a broad regress (#112-#114, #117, and #119's D14 fingerprints, merged tonight with #118, #120 and #121).
D14 has landed: the "every second day" rule for `gp4re/`, `config/` and runtime pull requests is lifted, and they
merge at the next checkpoint like any other. Fixed tonight: the whole-set link (0x005a7f80 `unk_010` ->
`object_010`). Lane C's timeout finding is confirmed (item 32: Unicorn takes microseconds, so every run had about
0.3 s): **item 32 merges as soon as it lands**, then every timeout deferral and accepted-runtime function is requeued.

**Next checkpoint list (one list for the Devin lanes, every item marked in the p8 note):**
- **A1 item 32 first** (timeout units, `gp4re/emu.py:579`, plus a 5 ms vs 5 us test).
- A1 (gate, harness, oracle): 9, 10, 14, 20, 26, 35.
- A2 (models, stubs, tools): 8, 11, 12, 13, 18, 22a, 23, 24 (MoveFileA), 25 (GetInfo, heap block), 27, 30, 31, 34.
- C (specs, layouts, strengthen): 5, 6, 7, 15, 19, 21, 22b, 24 (layouts, strengthen), 25 (list, strengthen), 28, 29.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- P8 (lane C #118/#121, p8 section 6):
  - Dead waivers (lead read the disassembly): 0x004841d0 `0x4841f9:taken`, `0x484240:taken` (0x451220 never
    writes the queue globals); 0x0048d8d0 `0x48dc9c:taken` (strlen of a buffer that starts with 'viso');
    0x00494690 `0x4947d2:taken` + block 0x494a9e (same extended h+0.5-y recomputed, positive). **Refused for now:**
    0x00494690 `0x49490c:taken` (only an ideal-arithmetic proof; x87 rounding not bounded).
  - Runtime/constant state, not input layouts: 0x00494690's 252 bytes (vector-op dispatch table 0x009e85a8+4,
    template 0x009e8668+228 copied by 0x00578fad, its state 0x009e8754+4; CRT FP constant 0x009edc60+4; SSE
    rsqrt constants 0x00b49180+12) and the shared CRT bytes (TLS index 0x009ee120+4, locale codepage
    0x00b47830+4, fd-table capacity 0x00b47c20+4, heap handle/type 0x00b47c40+8). An unvaried-input warning on
    only these ranges is closed, not a strengthen request. The image constants among them go into
    `specs/constants.json` with a write scan (C); the runtime-initialised ones need an invariant list the
    warning reads (A2 item 34).
  - 0x004ae2c0: the null-safe primary spec is accepted; the Unlock edge (block 0x4ae2c9) is covered only by
    lane C's second spec, recorded as manual evidence in the p8 note, not as a waiver (it is reachable). A
    nested pointer-alias / conditional-correlation primitive is A1 item 35 (also 0x004d9350 and repeated
    `points_into`).
  - 0x00524568: after item 32, re-verify with `wall=1200` and the `FUN_` -> `Keys_PollViewMode` rename.
- Ckpt 9 (p7 note): dead waivers 0x0045eda0, 0x005bcc50, 0x00471ce0, 0x00475b40, 0x00535d14 (0x535fe1 refused),
  wave k 0x0050aa00, 0x004ddee0; fault waivers 0x004c6550, 0x00467b50, 0x004df470, 0x00485080, 0x005badf0.
  Regress: only a gate mismatch is a break; 58 new fails, 0 breaks (50 D2, 1 timeout 0x005b4480, 7 stale).
- Older (ckpt 3-8, see their notes): waivers 0x005aa160, 0x004d4b50, 0x004d2980, 0x004d2330; 0x004302e7 kept as
  a start; sprintf 0x005db088; N8 and extent rulings (`docs/c6/n8-rulings.tsv`, `docs/boundaries/`); D4 phase 6
  route (lead batch through `work try --accept`); 0x004d5140/0x00463160 uninitialised-stack gate fix, no waiver.

## At the PC (owner; full list: `docs/SESSION-2026-12-17-desktop-p4.md` section 0)

Each launch step: `runtime preflight <step> --no-sound` (READY), `runtime launch --no-sound --step <step>`,
`runtime verify <step>` (RUN COUNTS) before any `keep`. Hooks via `install --hooks on|off`.
Steps: 1 ISO; 2 smoke; 3 M3 off x2 (done 17 Dec: not deterministic, seed first); 4 M3 on (after 3 is
empty); 5 capture (done: c1e); 6 D3D pilot (done: IDENTICAL; use a paused saved game, no replays).
