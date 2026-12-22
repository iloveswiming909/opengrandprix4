# Session 2026-12-22, desktop, production 9

Branch `desktop/production-9` from `checkpoint/laneb-rotation-01` (073fa22, merged as #177). Lead on Opus, no worker
waves (`prompts/lead.md`). Lane B has two pools, Devin and OpenCode, and the laptop runs on Codex
(`docs/WORKLOAD.md` section 8). Open items are rows in `docs/ITEMS.tsv`; this note does not list them again.

## 0. Checkpoint (11:30-12:00)

- `state/INGAME` created at 11:33. No live lane B worker: the driver started at 11:19 had launched only fence
  checks (oc852 and oc853 hit OpenCode's free limit, oc854 passed), then paused on `build/nightly/RUNNING` (the
  22 Dec nightly was still running). Two stale claims from dead drivers were released: 0x00490fe0 (oc760) and
  0x005b7c40 (oc812), both leases expired.
- 37 untracked lane B accepts (20-22 Dec) committed; each is `accepted` in the ledger.
- `origin/main` merged (#170-#177, clean): #171 launch budget, #172 tail-call lint hint (verify.py), #173 adoption
  link check, #174 A2 close-out, #175 laptop names, #176 lane C item 38 vec layouts, #177 rotation.
- **Lane B driver restart:** the driver started at 11:19 ran from this checkout *before* the merge, so it did not
  have #171's launch budget (this branch lacked #171 until the merge). It was stopped through `state/STOP` (pool
  empty, "exiting" in `driver-20261222-111934.log`); STOP was removed. The lead cannot start the driver
  (see the note in section 6): **the owner starts it again from their own terminal.**
- Names: `docs/naming/laneb-2026-12-22.tsv` (31 rows from the driver report's "Proposed names" not in earlier
  files), all approved provisional and applied. This, with the export, unblocks the laptop's L12.
- Export, README status, STATE.

## 1. Nightlies 21 and 22 Dec

The 21 Dec nightly ran: the first full regress with real timeouts (#135). 6,864 functions in 594 min
(`--changed` matched every function), then the Ghidra export and the probe. Pass 6,444, pass-pending-runtime 98,
fail 322. The 22 Dec nightly was full again (below).

Fails on 21 Dec, by kind:

| Kind | Count | What |
|---|---|---|
| gate mismatch, ruled keep | 78 | C6 set (`docs/c6/n8-rulings.tsv`: R3 57, R2 21), unchanged since 19 Dec |
| gate mismatch, known before | 2 | 0x00402fcd (edx high half), 0x0053240a (pf, 0x531f9c handler 21) |
| **gate mismatch, new** | 2 | 0x004a6010 (OutputDebugStringA argument, case 12), 0x0051d1a8 (eax/ecx/edx a caller reads, case 3). Both repeat on 22 Dec. **Requeued, priority 1.** |
| timeout (reconstruction or hidden input) | 2 | 0x0051bd23 (varying hidden ecx makes the original time out), 0x00543407 (reconstruction instruction budget; 22 Dec: the original faults) |
| emu wall clock 300 s | 5 | 0x004452a0, 0x0044535c, 0x00445423, 0x0051f0b8, 0x005338ec (the 0x531f9c call chain); pass-pending-runtime on 20 Dec, timeout on 21 and 22 Dec |
| emu inconclusive | 61 | 45 short of target-body coverage, 16 without a reason |
| emu skip, original faults or times out on the probe | 152 | all `accepted-runtime`: a spec matter, not a mismatch |
| shape tier C | 19 | the same 19 as on 20 Dec (globals J 0.5 or one missing callee at a split start) |
| skipped | 1 | timeBeginPeriod |

22 Dec (full, 6,933 in 603 min; finished 13:04): pass 6,512, pass-pending-runtime 97, fail 324 (mismatch 84,
skip/original faults 153, inconclusive 62, shape 19, wall-clock timeout 6). Against 21 Dec it adds one new
mismatch, 0x00507a20 (accepted-runtime until now; edx original 0 vs reconstruction 0xc0de0300; item 12's printer
models now let its emu run): **requeued, priority 1**. One new timeout, 0x005b4480 (passed on 21 Dec): the lead's
re-verify and equiv batches ran beside the nightly's last hours, so read it as load until it repeats.
0x00543407 moved from reconstruction timeout to "original faults".

Nothing else requeued: timeouts, inconclusive and skip rows are not gate mismatches (regress rule).

**0x00536096 (`FileRecord_Save`), recommendation:** passes on both nights under real timeouts: 200/200 cases,
0 invalid, 93% blocks. Change nothing (budget, noise model or spec), keep it accepted and close the open decision.
Its unvaried-data warning (4,115 bytes of game data at 0x007ad894 and 0x00829878.., never varied) is ordinary lane C
layout work, not a blocker.

## 2. 0x004d9350 (real break): fixed

lanec-10 section 5 applied exactly: `d2 = F8c - Z70` (was `Y6c`; the original is `fld [ecx+0x8c]; fsub
[ecx+0x70]`) and its `GP4_IMPL` spec (`carptrs_00a955bc` layout, the `0x679be4` correlation). `work try --accept`
as lead: **ACCEPTED**, tier A, 200/200, 44/44 blocks, 50/50 directions, and T1r 43 real captured states
bit-exact.

## 3. "landed?" re-verifies (no model, at most 4 at once)

| Item | Result |
|---|---|
| 5 | 0x005d42c0: lanec-9's replacement source ACCEPTED; accepted-runtime -> accepted. Closed |
| 12 | #160's printer models let 0x00507a20's emu run; it then shows an edx gate mismatch (section 1): requeued for lane B. Closed |
| 18, 30, 34, 42 | tool items: `tests.test_layout_gen`, `test_adopt_types_link`, `test_emu_soundness`, `test_laneb_driver`, `test_laneb_pool`, `test_tail_call_hint`: 160 tests OK (6 skipped). 34's `specs/runtime_state.json` covers item 7's 0x00b477b0 bytes. 42 is live once the driver restarts. Closed |
| 29 | #150 covered only 0x00453ab0: spec + rename to `SurfaceGrid_FindTri` ACCEPTED. The 11 other rows: back to open |
| 31 | #172's hint landed. 0x00446240 v10 with the ledger name (`ViewFrustum_BuildFromViewProj`) still fails emu at case 0: requeued for lane B with the hint in the note. Closed |
| 35 | 0x004d9350 (section 2) and 0x004ae2c0 (lanec-10 section 4 spec, name `R2_DrawQueuedStream`) ACCEPTED. Closed |
| 36 | #159's schema landed; lane C's 0x004c9060 spec replacement is still to come: back to open |
| 37 | 0x0046b360 with lane C's spec (lanea2-2): ACCEPTED, accepted-runtime -> accepted. Closed |
| 38 (was open) | #176's layouts landed: 0x0044ef50 and 0x00450b20 requeued for lane B with lanec-11's spec strings. Closed |
| 41 | 0x0044a280 v7: ACCEPTED (`CGP4DEVICE_RENDERBLIT`). Closed |
| 40 | run alone after the nightly. 0x0041ae6c (phase 6 candidate + ledger names) ACCEPTED: 34 min, peak 0.95 GB, 517 real states bit-exact, no MemoryError. Then the owner restarted lane B (6 workers) beside the runs; 0x00444517 was killed by Claude Code on low system memory. 0x00444517, 0x00443393, 0x0041b0ed stay open, for a window with lane B paused. Candidates with ledger names: `build/scratch/<addr>/cand.cpp`; runner `build/lead-20261222/try_peak.py` |

Runner: `build/lead-20261222/try4.sh`, logs beside it.

## 4. Item 43: equiv_accept batches

Setup under `state/INGAME`: `rename_from_ledger.py` (4,823 files, 15,360 rows: impl 9,538, credit 4,492, global
1,252, callee 80; 7 skipped), `phase6_apply.py` (4,823 candidates, 0 failed, 61 s).

Each batch re-runs `rename_from_ledger.py` and `phase6_apply.py` first, so a batch's 500 include the earlier
fallbacks again; "new fallback" counts only those first seen in that batch. Runner `build/lead-20261222/equiv_batch.sh`.

| Batch | Compare | Commit (link + ledger) | Equivalent, committed | New fallback |
|---|---|---|---|---|
| 1 | 117 s | 441 s | 493 | 7 |
| 2 | 100 s | 442 s | 478 | 15 |
| 3 | 105 s | 478 s | 464 | 14 |
| 4 | 105 s | 496 s | 443 | 21 |
| 5 | 106 s | 423 s | 427 | 16 |
| 6 | 95 s | 447 s | 425 | 2 |
| 7 | ~100 s | ~420 s | 425 | 0 |
| 8 | ~100 s | ~420 s | 421 | 4 |
| 9 | ~100 s | ~420 s | 420 | 1 |
| 10 | ~100 s | ~420 s | 416 | 4 |
| 11 | 66 s | ~400 s | 308 | 19 |
| **total** | | about 1 h 40 min | **4,720 of 4,823** | **103 (2.1%)** |

The 103 fallbacks (`build/lead-20261222/equiv-fallback.txt`): 85 readability lint (a per-file `Unknown_<addr>`
struct that redeclares a shared type, mostly `CarDynamicData` and `TrackSector`, also `Rec300_006380d8`), 12
"object differs" (relocations differ, e.g. 0x00418138, 0x00435b61, 0x00488c60, 0x00499dc0, 0x004b2e60,
0x004e5760, 0x0051b1f9), 6 rows now todo (the requeued ones; lane B names them at accept). The nightly
`regress --changed` re-runs the gates on every renamed file, but **not in one night** (corrected later on 22 Dec):
the weeknight cap is 4 hours and a full pass takes about 10, so expect about three nights.

Batch 1's fallbacks are all the readability lint, not the rename: a per-file `Unknown_<addr>` struct that
redeclares fields of `CarDynamicData` (0x0040489c, 0x00409416, 0x00409754, 0x0040f175, 0x0040f19d) or
`TrackSector` (0x00405e19, 0x0040cee7). They need the shared type adopted, which is phase 6 work, not a
rename, so they go through the ordinary route later.

## 5. Lane B pools and measures

- Pool (`tools/laneb_pool.py`, `state/laneb-pool.json`): OpenCode held lane B from 00:56 until the driver exited
  at 11:32; Devin was marked out 00:24-01:02 by its rate limit. While the driver is stopped no pool holds it.
- Accept rate per model: `progress/laneb.md` (copied there). In short: OpenCode's muse-ember 15/15 (6.8
  accepts per worker-hour), subq-savant 12/12 (5.0), deepseek-flash 14/16 (1.7); Devin SWE 51/75 of the
  workers that returned a summary (0.8 per worker-hour, 574 of 652 launches without a summary, mostly the
  rate limit); SWE Max 1/13. cerebras/inkling-2-small and glm-5.3 produced no summary in 17 launches.

## 6. Notes

- Lane B: the owner's other session restarted the driver at about 14:20 (6 workers, `state/INGAME` removed) and
  committed a driver fix on this branch (3a8c279e). The lead started no driver.
- Lane B re-accepted 0x004a6010 (oc865) the same afternoon.
- Left for the next checkpoint: the 12 "object differs" fallbacks from item 43 (ordinary route, at most 4 at
  once); the 85 readability fallbacks wait on type adoption (phase 6).

## 7. Checkpoint p9b (15:00-17:30)

- `state/INGAME` 15:00. 8 lane B accepts (oc858-oc896) committed; `origin/main` (#179-#191) merged (3a6d4f0a):
  `docs/ITEMS.tsv` took main's rows 8 and 11 and kept the lead's closure of 12 (row 23 merged clean). Pushed, PR #192.
  The owner's other session removed INGAME at about 16:05, restarted lane B (5 workers, then up to 8 with Claude
  Sonnet `cc` workers) and merged #193 here (1f4375ff); its later driver commits are 8f328ac5, 0ad53684 (PR #194).
- **Item 40** (one row at a time, 60-min cap, runner `build/lead-20261222b/try_cap.py`, summary beside it):

  | Row | Result | Wall | Peak | Min free |
  |---|---|---|---|---|
  | 0x00444517 | stopped at the 60-min cap, no verdict printed | 3600 s | 0.71 GB | 2.94 GB |
  | 0x00443393 | Python `MemoryError` in `capture.read_capture` (derive_captures reading one .cap) | 1147 s | 0.80 GB | 2.21 GB |
  | 0x0041b0ed | killed at about 16:43 (~21 min) when Claude Code reaped the runner on critically low system memory, lane B running beside it; the runner died before writing its line | ~1250 s | not recorded | - |

  The 0x00443393 MemoryError came with 2.2 GB of system memory free: the replay process itself fails on a large
  capture (read_bytes of the whole file), not the machine. The same reap killed the 0x00435b61 try. Item 40 stays open for lane A1; neither run was restarted.
- **Lane C no-model batch** (only the `GP4_IMPL` spec changed in the live file, names kept; replacement sources
  not pasted): 0x004fb030 (lanec-13), 0x005bc080 (15), 0x004d4dc0 (16), 0x005c1f20 (17) all ACCEPTED.
  0x0048aa70 and 0x004a1e40 not re-accepted (none needed).
- **0x00503c50** new accept: lane B's `build/scratch/00503c50/cand.cpp` + lanec-12's spec + ledger name
  `MenuBridge_RefreshScreenControlsFromVars` (credit line): ACCEPTED (deferred -> accepted).
- **Phase 6 / item 43**: lanea2-5's 17 + lanea2-6's 7 through `phase6_apply` (judgement rows), then
  `rename_from_ledger` on that output (the 7 needed impl/credit renames; the 17 got their ledger names from the
  judgement rows), then `equiv_accept`: 24/24 object-equivalent, committed. The 12 "object differs" files through
  `work try --accept`: 10 ACCEPTED (0x00488c60, 0x00499dc0, 0x004b2e60, 0x004e5760, 0x0051b1f9, 0x005372de,
  0x0053733f, 0x005373bf, 0x00551b64, 0x00553065); 0x00418138 emu inconclusive (coverage 33/38, 4.5 MB of unvaried
  game data) so its old source stays; 0x00435b61 was killed by the same low-memory reap (not retried). Item 43 closed; the 63 readability fallbacks left are the
  new A2 row 45 (`docs/types/item43-readability-fallbacks.txt`).
- **Requeues / ledger**: item 8's 0x00454550, 0x004544c0, 0x0045e130, 0x004acc30 requeued for lane B (priority 1,
  `@heap` note); 0x0044ef50 is with lane B (oc906). Item 36 moved to lane C. 0x0051d1a8 is still `todo` (not yet
  claimed); 0x00507a20 was claimed by lane B (oc865) and deferred as emu inconclusive (printer paths' coverage),
  so its edx mismatch is not yet confronted.
- **Opus retries** ("Deferred after the free ladder", smallest first): 0x004515f0 ACCEPTED (p9o01: memo every
  0x5daabc value incl. R5G6B5; carried channels), 0x004a61a0 ACCEPTED (p9o02: spec only; strengthen note for the
  0x6e2568 palette), 0x004b5ba0 ACCEPTED on a second retry (p9o04 deferred at the cap after fixing the arguments;
  p9o05 added the fourth mode-3 quad and the merge-path step), 0x004623a0 deferred after two (p9o03 cap, p9o06):
  one DXT1 block from the D3DX blit differs, A1 row 46. 0x005ab8d0 needed no model: 32 lead fault waivers (null
  HeapAlloc paths, as 0x005aa160's; probe allocfail=@1..@60) and spec `allocfail=@1`: ACCEPTED as `VoiceBank_Init`.
  Not retried: 0x004a9500 (needs start 0x004a93d0 registered, boundary work), 0x004dbb70 (FILE layout, item 28);
  the rest of the list was already accepted or back with lane B.
- Names: `docs/naming/laneb-2026-12-22b.tsv` (4 rows), approved provisional and applied. Export, STATE.

## 8. Checkpoint p9c (17:37-)

- `state/INGAME` 17:37. 26 lane B accepts committed (cc965-cc1014, oc933, oc953, dv938). `origin/main` (#194, #196)
  merged (05a4f944); git resolved `tools/laneb_driver.py` and `tests/test_laneb_pool.py` itself, and both equal
  main's version. Driver tests: 85 OK (6 skipped). Pushed to PR #195 (still open).
- Tries: at most 2 at once (10 lane B claims live at the start). lanec-19's three with only the `GP4_IMPL` line
  changed: 0x00487750, 0x004877e0, 0x0048b1f0 ACCEPTED. 0x00435b61 retried under INGAME from 17:38 (it ran ~97 min without a verdict this afternoon); a waiter removes `state/INGAME` when the try ends, or at 19:35 at the latest, and its result is committed with the next checkpoint's lane B accepts.
  Item 40's rows are not rerun until lane A1 fixes the capture read.
- Gate mismatches, Opus: 0x0051d1a8 re-accepted by p9o07 as `Frame_PresentToScreen`. The original is pushal/popal,
  so it is now `regs(eax, ecx, edx) -> (eax, ecx, edx)` and leaves r alone; spec adds the D3D device gfield.
  Its emu gate is skipped (`emu=skip:win32 PeekMessageA`), so only the nightly confirms case 3. 0x00507a20 ACCEPTED by p9o08, fully emulated (no win32 skip), 200/200, 6/6 blocks. The edx bug: the source reset its Regs copy between 0x00507bc0 and 0x005448eb, losing Printer_Enumerate's edx. oc865's coverage drop came from a missing pool layout (`globals=layout=pool_005389b9+lang_005448eb`). The spec caps pool space, because the original hangs in 0x0054d04c when level-4 EnumPrintersA returns more than 8 printers (no clamp after the second enum): a real bug in the game. GlobalAlloc has no failure model, so 0x507a75:taken stays uncovered.
- **Deferral sweep** against the live ledger: 260 deferred at the start (251 at p9). Requeued 11 whose recorded
  blockers are all cleared, each with a note: 0x0044a310, 0x00474c80, 0x004778c0, 0x00477b80, 0x004a6130,
  0x0050a020, 0x00509c80, 0x005ae660, 0x005cd6f0, 0x005d41b0 (their callee is accepted), and 0x0050b5f7 (the lead
  added its `specs/heavy.json` entry, as its callee 0x0050b27e: a five-instruction wrapper with immediate stores
  only). 0x005c20b0 has its callee 0x005bf8f0 but still needs the vtable layout of its object at +0x1c, so it
  stays deferred, and 0x005c12c0 and 0x005b6ee0 wait on it (row 50).

  Remaining blockers (247 deferred after the requeues), ranked by functions held:

  | Blocker | Functions | Row |
  |---|---|---|
  | an unaccepted callee (top: 0x0046b1a0 File_OpenFromWadOrDisk 8, 0x005cd2c0 4, 0x0044054e 3; the rest 1-2 each) | 88 | 48 for 0x0046b1a0; the others clear as lane B accepts them |
  | legacy deferral seeded from the 20 Oct snapshot, no reason recorded, no attempt since | 86 | 47 (A2) |
  | emulator model (CRT time/rand, GetCurrentDirectoryA, adapter identifier, D3DX state, ...) | 15 | 49 (A2; 0x004623a0 is row 46) |
  | object/global layout | 14 | 50 (C) |
  | lead coverage waiver (dead or fault paths, proofs in needs) | 14 | 52 (lead) |
  | waits on Devin's second pass | 7 | lane B |
  | esp/stack-slot handling | 6 | 51 (A1) |
  | heavy/budget | 5 | - |
  | register a function start / tail-call target | 4 | - |
  | FILE/loader layout | 4 | 28, 39, 44 |
  | other (model/spec iteration) | 4 | - |

- 0x00536096: decided by the owner, no change; removed from the open decisions.
- Sonnet fill workers: measures in `progress/laneb.md` (26 accepted of 34, 76%; 13.59M tokens, about 523K per
  accept, mostly cache reads). Their 8 deferrals were read: 0x00473b20 requeued for the free ladder, and the other 7
  need waivers, models or layouts (no Opus retry for them).
- Names `docs/naming/laneb-2026-12-22c.tsv` (4 applied provisional, 1 refused: FUN_ placeholder). Export: 6,660
  accepted, 48.95% of game code. STATE.
