# Session 2026-12-25, desktop, production 10

Branch `desktop/production-10` from `origin/main` a257ccdc (#208). Runner logs: `build/lead-20261225/`.

## 1. Checkpoint p10a

- `origin/devin/lanea1-items40-46-51-01` merged (57221cc3): lane A2's #206 (14 sources, com/stubs/spec models, items
  45, 47, 49), which had been merged into that branch after #205 landed. 141 local lane B accepts committed
  (20896cd7): 120 accepted, 21 accepted-runtime, checked against the ledger. 687 other uncommitted files were
  byte-identical to main (the rented machine's batches).
- Tests: 63 of 63 modules pass. Three failed on main before this branch and are fixed here:
  - `test_com_ksproperty`: #206 fixed the interface index and made the logged memory tags longer. The draws did not change
    (with the old tag format the digest still matches its pin), so the test now ignores the added text.
  - `test_phase6_apply`: rows of re-accepted files left `phase6-substitutions.tsv` (5 stale files, and item 45's 61).
  - `test_readability`: 0x190 of `Class_005fa138` is a named field now; the test uses the padding at 0x198.

## 2. Nightlies 23, 24 and 25 Dec

| Night | Functions | Pass | Pending runtime | Fail |
|---|---|---|---|---|
| 23 Dec | 2,799 | 2,722 | 22 | 55 |
| 24 Dec | 1,876 | 1,694 | 72 | 110 |
| 25 Dec | 2,902 | 2,632 | 65 | 205 |

**New output mismatches: none, so nothing was requeued.** Compared with 19-22 Dec, the only new failures are:

- 17 on 24 Dec, lint "expected one source, found 0": lane A sources not yet in the main checkout. They are now.
- Reconstruction timeouts, no differing value: 0x0040b0c3 (23 Dec; inconclusive on 25 Dec), 0x0052d5e4 and 0x0052eb40
  (24 Dec, both accepted-runtime, in the original's 0x00549d26), 0x005b4480 (25 Dec, known from p9).
- Inconclusive: 0x0041970f (passed on 25 Dec), 0x0043ba31, 0x0045a490, 0x0050b842 (300 s wall clock).

0x0051d1a8: the 24 Dec nightly passed it only with emulation skipped, so case 3 was not checked there. Its skip was
unnecessary. Without it the function passes 200/200 cases with full coverage: **ACCEPTED** (was accepted-runtime).
0x00507a20 passed 200/200 on 24 Dec.

## 3. No-model accepts and requeues

- 0x0044d290 (lanec-20's regs version: edx and flags modelled) and 0x0044d310 (only the `GP4_IMPL` line changed): ACCEPTED.
- 0x004b3f60 from lane A2's v8.cpp: ACCEPTED, 200/200.
- Item 45: 60 of the 61 candidates object-identical, committed by `equiv_accept`; 0x005b2210 through `work try`: ACCEPTED.
- Requeued: 0x0044cc80 (lanec-20's spec and the 0x1107 padding fix in the note), item 47's 17, 0x004d2fb0, 0x005c2b80.

## 4. Item 52 (14 functions)

| Function | Result |
|---|---|
| 0x00458740 | ACCEPTED: 3 waivers; the spec's record list no longer loops on itself |
| 0x00471b00 | ACCEPTED: 4 dead blocks; one spec with two correlations replaces the two-spec union |
| 0x00475f70 | ACCEPTED: 6 dead directions (resize returns 0 only for length 0) |
| 0x004b22c0 | ACCEPTED: 3 dead blocks (all 287 slots overwritten, none with -1; checked by script) |
| 0x004b3180 | ACCEPTED: only the 3 count==0 blocks (dead) and the 3 index>=count blocks (fault). Refused: the clamp and `<1` arms, whose proof ignores float rounding at large coordinates |
| 0x00465cf0 | ACCEPTED without a waiver: the original's leaf 0x0059db79 writes the fourth argument, so it serves as the callback |
| 0x0046c8e0 | ACCEPTED without a waiver: lane A2's CRT rand state reaches the blocks |
| 0x005b18c0 | first null-alloc block waived (fault at 0x005b195d). The second is reachable, so not waived: needs its HeapAlloc index |
| 0x0054bf98 | waiver refused: the CPUID branches run on real machines. Needs a CPUID and AC/ID flag model |
| 0x005a7740, 0x005aa570 | no waiver possible: stack residue in ecx/edx still differs with #206's fill |
| 0x0052d897 | not a waiver: the original faults at 0x0053cde1/0x0053cb31, so it needs a menu layout |
| 0x005b6550 | open: PeekMessageA behind callee 0x005b51d0 |
| 0x0051b814 | not a waiver: 1,024 palette searches exceed the wall budget |
