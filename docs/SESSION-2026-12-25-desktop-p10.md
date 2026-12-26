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

## 5. Deferral sweep (634 deferrals read)

**Waivers.** 135 rows for 28 functions in `specs/coverage_waivers.tsv`, each checked by the lead against the
disassembly (jump targets into the waived blocks, the value the branch rests on, or the faulting read). 20 functions
accepted with their existing source, no model used:

`0x004c3750` `0x00476320` `0x00476450` `0x00477bb0` `0x0047e500` `0x004df540` `0x004e4e90` `0x004e5600` `0x004ea4a0`
`0x00503780` `0x0050aae4` `0x00516e5b` `0x00517105` `0x00526ac7` `0x005b7260` `0x005bd760` `0x00458850` `0x004c8e00`
`0x004ca7f0` `0x005b2740`

Refused: `0x005c5ab0` (a virtual call between the clear and the loop could refill the list; not proven) and `0x004fb120`
(its uncovered blocks come from a shader file without an end token, not only from the dead one).

**Requeued, blocker gone (42).** 33 whose named callee is accepted now, so its spec can be reused; `0x0046d500`,
`0x004a2a00`, `0x004a9500`, `0x00509ee0` after registering the shared bodies they jump to (`tools/add_starts.py`:
`0x0046c5b0`, `0x004a1f30`, `0x004a93d0`, `0x004cb7a0`); `0x004f9790`; `0x00475c10` and `0x00536a48` with their waivers in
place; `0x00471e40` (an `std::string` method like its accepted siblings, so not excluded).

**PeekMessageA is not what the menu functions wait for.** Its model has been in main since 20 December, and the
machine's workers had it. The menu loop faults in the draw chain or spins in the pump: item 55.

**Liveness (item 53).** Call sites that make ecx/edx live although the compiled caller reads nothing:

| Function | Site | What is counted as a read |
|---|---|---|
| `0x00450710` | `0x004a22f3` | `or edx,-1` (the result does not depend on edx) |
| `0x0044c4c0` | `0x004b09b1` | ecx at a COM stdcall `call [edx+0x18]` |
| `0x004da6b0` | 19 sites in `0x004e64f0` | `edx & 0xffffff00`: old upper bytes under a byte load |

`0x0046b1a0` is the same family (sites `0x00463606`, `0x00478e7c`) and holds 19 deferrals.

**Blockers, by family** (573 deferrals, 341 KB, after this sweep; families overlap): items 53 and 55 to 60 in `docs/ITEMS.tsv`.

| Family | Functions | Bytes | Item |
|---|---|---|---|
| menu loop, message boxes, file dialog | 120 | 20,525 | 55 (C, with A2) |
| file contents (TGA, GP4MESH, .gpf, scripts) | 42 | 35,833 | 58 (A2) |
| network link, timer, DirectPlay | 37 | 6,541 | 56 (A2) |
| uninitialised stack | 27 | 27,352 | 51, 54 (A1) |
| GetFullPathNameA, GetPrivateProfile* | 23 | 21,158 | 57 (A2) |
| liveness | 20 | 13,085 | 53 (A1) |
| dead argument slots | 9 | 10,272 | 59 (A1) |
| texture-bin/render object layout | `0x00450710` holds 17 | | 60 (C) |

**Item 52, left over:** `0x005b6550` and `0x0052d897` need item 55; `0x005a7740` and `0x005aa570` item 53 or 54;
`0x0054bf98` a CPUID/AC/ID model (A1); `0x0051b814` a cheaper run; `0x005b18c0` the HeapAlloc index of its second null
block (`allocfail` 2 to 33 with 4 cases gave nothing inside 60 s each).

## 6. Callee stack fill (follow-up to #206)

#206 filled the undefined bytes below a callee's entry esp by absolute address. A reconstruction's frame is rarely the
original's size, so the same helper then found different bytes in its uninitialised locals, and correct code failed:
`0x0047e180`, `0x004cc8b0` and `0x004ce340` had no known mismatch before #206 and failed after it. The fill is now laid
out from entry esp, with a 0 at every 16th byte so that a string read from an unwritten buffer ends inside it
(`_callee_fill`, `gp4re/emu.py`). A new test fails on the old fill and passes on the new one.

| Function | Result with the new fill |
|---|---|
| `0x0047e180` | 200 of 200 cases pass |
| `0x004ce340` | trial version: 162 valid cases and 35 captured game states pass, 38 generated cases invalid (allowed next to captured states) |
| `0x004cc8b0` | trial version only: case 186 still differs |

Sample regress of 80 random accepted C functions on the OLD fill, stopped at 72 when memory ran low: 69 pass;
`0x005a7ab0` and `0x005aada0` fail on edx, both known since 10 December (`docs/c6/n8-rulings.tsv`, item 53's family);
`0x0045a490` ran into the 300 s wall clock with other jobs running, no mismatch seen. The sample was not rerun on the
new fill: Sunday's full regress does that.

Existing candidates dry-run on the new fill, no model used: `0x00503870` and `0x004923d0` (2,106 bytes) pass 200 of 200
cases. `0x004923d0` needed one spec field: its callee `0x004939e0` takes the device from `0x00a4dc28`, which the spec never
set (67 cases faulted at `0x00493a8e`). Still a mismatch: `0x004b76b0`, `0x004a58f0`, `0x0049d010`, `0x004d17c0`,
`0x004c9560`, `0x00490970`. Too little coverage in a run without captured states: `0x004d5140`, `0x0047e740`.

Lane B was paused (`state/INGAME`) from 25 Dec 16:33 until this checkpoint on 26 Dec. #209 was merged without the fill
fix, so the fix goes in with the next pull request. Accepted at the checkpoint: `0x00503870`, `0x004923d0`, `0x004ce340`.
