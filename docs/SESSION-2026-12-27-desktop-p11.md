# Session 2026-12-27 to 29, desktop, production-11

Branch `desktop/production-11` from `origin/main` (after #211). Gate changes were made in the side tree
`../ogp4-p11` (`desktop/p11-oracle`) and merged on 28 December (19:28 and before midnight) and 29 December, after the regress ended.

## 1. Result

From 27 December to 14:00 on 29 December, against `origin/main` (#211):

- 155 functions accepted for the first time, 203,715 bytes. 65 of them are over 1,024 bytes (172,538 bytes), among them the largest,
  0x0049a1a0 (the car render pass).
- 71 earlier accepts accepted again: the register group, the false matches (section 2) and two corrected sources (section 6).
- At the 29 December 14:00 snapshot GP4's code had gone from 71.82% to 83.70% (1,436,281 of 1,715,976 bytes). At the p11b checkpoint
  (30 December, about 07:40) it is 85.61% (1,469,083 bytes): 7,731 functions are verified and 393 wait for an in-game check.
- Lane B's driver had not run since 27 December, 20:38 at the 14:00 snapshot. It was restarted on 30 December after the stale
  lease/duplicate-driver cleanup; the 30 December retry wave is recorded in section 3a.

Owner decision of 26 December, recorded in `docs/WORKLOAD.md` section 8: until the deferrals are cleared, the
lead also does the lane A and lane C work that holds up accepts. The `ITEMS.tsv` rows taken over say `lead`.

## 2. The regress of 27 December and the nightlies

The first full check of the new callee stack fill: 7,961 functions, 7,444 pass, 176 pending, 341 fail. Of the
341, 322 had failed before and 19 were new. By group:

| Group | Functions |
|---|---:|
| `emu=skip`, but the original also faults | 154 |
| A caller reads a register or flag the source does not return (edx 52, ecx 18, eax and flags few) | about 75 |
| Coverage | 42 |
| Shape | 19 |
| Unvaried inputs | 13 |
| Wall clock | 13 |
| The reconstruction timed out | 12 |
| The edx:eax pair | 4 |

- 26 December nightly: 2,255 checked, 2,217 pass, 32 pending, 6 fail. 0x00451460 passes now; 0x0043bdf3, 0x0043bd97
  and 0x0043d4b1 are timeouts; 0x005da020 has a refused `emu=skip`.
- 28 December nightly: the 347 functions whose dependencies had changed; no new failure.
- 29 December nightly: 2,046 of 8,017 in its 4 hours, 2,034 pass, 3 pending, 9 fail; 5,971 left, so the full recheck takes three
  more nights. 0x004569d0 has been accepted anew since. The other eight pass on earlier nights and
  ran into the 300 s limit: 0x00434e54 repeats a loop of 2.7 million instructions, 12 s a time on a busy machine, with the gate of 26
  December as with today's. The message "after instruction budget" also covers this wall limit. All eight get their own limit (`wall=1500`); the re-accepts are running.
- **Register group.** Liveness v19 cleared part of it (section 4). Of the rest, 53 were re-accepted with sources
  that return the register. 0x005ab4c0 and 0x005c43e0 leave the previous SEH handler in ecx: `gp4::seh_head()` returns it.
- **Declared but not compared.** In the regs form an output is compared only if a caller reads it. Six conversions had
  such an output (0x005bc2e0, 0x00491c50, 0x00487530, 0x00507a10, 0x0053edd4, 0x005d9eb0), and so do the three wrappers
  0x005d23c0, 0x005d2420 and 0x005d2480. All nine were verified again with every declared register compared and pass; a
  control with an inverted edx fails.
- **False matches.** 0x004a46c0, 0x00454ab0, 0x00472100, 0x004cae00, 0x004cb100 and 0x004d2150 had passed by writing
  the stack residue that the old emulator happened to show. All six were rewritten and re-accepted under the merged gates.
  0x005aa930 still computes a value from a stack address: check whether its edx is read.
- Still open: 0x00510bf3 (its spec faults at 0x00494377), 0x0055176b (coverage), the 10 timeouts.
  0x00453330, 0x005be0e0 and 0x004cb980 looked like naming errors; the first two also missed a register. All three accepted.

## 3. Open functions by cause

Unfinished functions at 14:00 on 29 December (467, 151,101 bytes; 341 KB were deferred at the start):

| Cause | Functions | Bytes | Over 1,024 bytes | Their bytes |
|---|---:|---:|---:|---:|
| model | 116 | 37,599 | 9 | 20,963 |
| coverage | 73 | 30,297 | 8 | 16,185 |
| body mismatch | 33 | 23,331 | 6 | 13,999 |
| queued or with a worker | 34 | 22,953 | 5 | 12,067 |
| input | 161 | 22,582 | 1 | 2,164 |
| verify too slow | 29 | 11,402 | 3 | 5,280 |
| worker cap | 21 | 2,937 | 0 | 0 |

"Body mismatch" is the newest candidate's verdict in the sweep of 28 December; functions without a candidate are
sorted by their ledger entry, so "input" and "model" there are the last worker's reading, not a measurement.

**Holders.** 0x0054acd3, 0x0046b1a0 and 0x00450710 held 58 functions between them. An unaccepted callee is not a blocker
in itself, since callees run at their original address. The waiters whose original runs were requeued at once; the others
stop on their own inputs. 0x0046b1a0 (File_OpenFromWadOrDisk, 184 real states and 200 generated cases) and 0x00450710
(GetTextureIndex, 200 cases and 65 of 66 blocks) are accepted; 0x0054acd3 waits for the network link (item 56).

**Outdated reasons.** 28 deferrals (12 KB) still named a blocker that had gone (file contents, GetFullPathNameA, allocation failures by
size), and three had a waiver since 25 December that nobody had followed up with a try. All were requeued; most passed within a day.

## 3a. Checkpoint p11b (30 December, about 08:00)

The p11 side branches are together on `desktop/p11-cdecl15`; this is the merge checkpoint for `desktop/production-11`.

- Ledger/export at the checkpoint: 7,731 accepted, 393 accepted-runtime, 415 deferred, 0 todo and five lane-B claims;
  85.612% of game-code bytes. Since the 14:00 snapshot there are 47 distinct first-time accepts (28,774 bytes; seven
  over 1,024 bytes, 14,672 bytes), plus the skip-sweep re-accepts. Ten of the first-time accepts came from lane B/OpenCode.
- Items closed since the snapshot: 51 (all six stack-slot functions), 53 (liveness), 54 (uninitialised stack), 59 (dead argument
  slots) and 60 (texture/render object graph). Item 57 has 21 of 23 accepted; only 0x0052fcbf and 0x00533765 remain. Item 52 has
  12 of 14 accepted; 0x0052d897 and 0x005b6550 still wait for the menu state of item 55. Item 58's remaining real function is
  0x00531cc2 (captured hot-lap save state/image).
- Item 64's first sweep is complete: all 250 modelled-skip rechecks ran; 31 passed and no longer skip the API, 147 time out,
  64 lack target-body coverage and 8 have another input/model verdict. The 219 non-passers are specs or in-game proof now, not
  mechanical skip removal.
- New oracle/runtime support after the snapshot: seeded registry values; a seeded CPUID/AC/ID processor environment; DirectSound
  device enumeration with a usable device; composable environment pins (`env=`); live-register cdecl calls to 15 stack arguments;
  and evidence-gated fixed-work callee bridges (`stubcall=` plus `specs/stubcalls.json`). The fixed-work bridge is narrow: it checks
  the call sequence only and requires the spec to state the callee's register/memory effect.
- Important accepts after the snapshot include 0x0044b400, 0x00489a10, 0x005c2b80, 0x004798b0, 0x005036f0, 0x004ffc90,
  0x0054bf98, 0x00512f2a, 0x00456cb0, 0x0047ba80, 0x00509ca0, 0x00509d80, 0x004ff070 and 0x00500ec0. 0x00500ec0 is fully verified
  (200/200 cases, 31/31 blocks, 23/24 directions); its accepted spec documents the supported-mode/menu-state correlation and the
  fixed-work bridge over the core table rebuild, so it is a correct but deliberately narrow proof.
- 0x005d09b0 was traced for item 61. The old "case 16 HeapAlloc" failure is resolver/input residue, not a case body: kinds
  0x10-0x13, 0x16 and 0x17 jump straight to the exit. The best probe is 86/110 blocks and 57/80 branch directions; forced non-null
  roots reach less, not more, because the generated control/screen/element/resource-cache graph is incoherent. Recorded cause:
  input/model. Stop sites now named in the ledger: 0x005b7e53, 0x005b915e, 0x005bcd0b, 0x005cd063 and the 0x00b2e810 mesh-manager
  path at 0x005d9473.
- Lane B was restarted headless with the correct OpenCode and Devin CLI paths. Six callee-unblocked rows were requeued
  (0x0053ed83, 0x0054beac, 0x00512fd1, 0x00512fe0, 0x00513c83 and 0x00512311). At the checkpoint 0x00512311 has been deferred again
  on the menu dispatcher input (faults at 0x0053cde1); the other five are still with lane-B workers.
- Verification for the checkpoint: the whole accepted set builds cleanly (8,126 objects, no warnings) and the unit suite passes
  847 tests (8 skipped). One stale phase-6 substitution expectation was updated to the re-accepted nullptr form first.

### Post-checkpoint lane-B harvest (30 December, about 08:30)

- 0x0054beac is accepted after all: the missing piece was only GetSystemInfo. The oracle now writes a fixed x86 SYSTEM_INFO,
  the worker candidate was retried without its three Win32 skips, and it passes 200/200 cases with 4/4 blocks and 2/2 directions.
- 0x00513c83 was deferred again on the save-stream input state (the packer fault at 0x00512c87). 0x00512fe0 and 0x0053ed83 hit
  the free-model worker's 30-minute cap and need a second pass; 0x00512fd1 is still a lane-B claim. The save wrapper probes need
  the accepted packer's input layouts, not ad hoc small output buffers: with those layouts composed, the lead's first probe case of
  0x00512fe0 is valid and reaches its whole one-block body. A stale orphaned probe of 0x0053ed83 from the timed-out first worker
  was killed.

## 4. What changed in the gates

| Item | Change |
|---|---|
| 53, 59 | Liveness v19: constant loads, masks, COM calls, masked call tables, argument counts of imports (a thunk pops what its import pops). A cdecl function's own argument slots are not compared where every caller drops them. |
| 54 | The function's own unwritten frame holds one byte per case in both versions, in replays too. `stackfill=<byte>` pins it. Two pointers into the two finished frames compare as equal. |
| 57 | GetFullPathNameA, GetPrivateProfileStringA, HeapValidate, the gdi32 font and bitmap calls read-only file mappings (D3DX's ...FromFile loaders), lstrcpyA/lstrcatA, window rectangles and icon bitmaps are modelled. |
| 58, 48 | `files={<glob>[!]:<content>}` gives files real contents (`gp4re/filedata.py`, `specs/files/`). |
| 60 | 0x0044f5f0 and its callers have specs. `comfail=fail:<Method>` makes one COM method always fail. |
| 62 | `capture entries` lists the functions each snapshot enters; replays skip the others. |
| - | A pending verdict without an explicit `emu=skip` needs half of the blocks. |
| - | `allocfail=<size>#<n>` fails one of the first n allocations of one size. |
| - | Flags left by `add esp, n` are skipped per case, only on paths that end that way; every other path compares them. |

Liveness v20: the dead-argument walk uses import argument counts and skips
overwritten slots: 141 functions gain dead slots, none loses any. 0x0047ba80, 0x004e7b00 and 0x00456cb0 still need the argument counts of virtual calls.

**Waivers** (`specs/coverage_waivers.tsv`), each checked in the disassembly: 0x00472100 (font file names are never empty), 0x00475cf0
(reference count never 0 or 0xff), 0x0047edb0 (two null allocations, one string that stays empty), 0x004e3760 (its callee always returns 0), 0x0047b920 (GetTextureIndex never returns -1), 0x00483110 (loop counters
never negative), 0x0044b400 (its third inlined state flush finds every counter cleared), 0x00482020 and 0x004a6560 (null pointer after a
failed allocation), 0x004a9500 (the loop runs 22 times, so the parity is fixed), 0x005c5ab0 (its first callee empties the list), 0x00508ea0 (its callee 0x004a60c0 always returns 0),
0x004cc8b0. Refused: 0x004525b0, whose block only looks dead because the emulated heap refuses 4.8 MB (`MAX_BLOCK`).

**Tests.** After the merge of 28 December, 19:28, four tests of `test_capture_epilogue_flags` failed because their fakes lacked new
fields; only part of the suite had been run then. The fakes are fixed and the whole suite was run before the second merge.

## 5. Captures instead of layouts

**Yes, they work.** Real renderer states replay validly with their D3D pointers: 0x0044f5f0 154 of 154, 0x004e64f0 43 of 43,
0x004d2fb0 25 of 25. They reach few blocks alone (0x004e64f0: 17 of 181), so generated cases stay necessary; real states prove
the common path and show what a layout must look like.

**The AI tick.** Its 2,900 snapshots hold no heap, so nearly every run stopped at the first heap table after 75 to 100 functions. With
the heap of the nearest snapshot in the session it runs to its end and enters 452 to 558. Only two open functions (102 bytes) are among
them, so this strengthens the proof of the simulation core and does not help the deferrals: item 63.

Steps for one 30-minute run, from the repository root in a Windows prompt, `python` = `.venv\Scripts\python.exe`.
C: has 6.3 GB free, and the hook stops capturing below 7 GB, so the snapshots go to D: (230 GB free). No old capture moves.

1. Folders on D: and links to them:
   `mkdir D:\gp4-captures\hook D:\gp4-captures\large1`
   `mklink /J runtime\GP4\captures\large1 D:\gp4-captures\hook`
   `mklink /J build\captures\large1 D:\gp4-captures\large1`
2. `python -m gp4re runtime install --hooks off` (the installed hook is older than the last build), then
   `python tools/pick_sites.py --large 800 --write` (80 sites, one per open function of 800 bytes or more).
3. In `runtime\GP4\gp4hook.ini`, section `[snapshot]`: `enabled=1`, `session=large1`, `every=2000`. Leave the rest.
4. `python -m gp4re runtime launch --no-sound --step capture`. It refuses to start if a check fails: send me the FAIL line.
5. In the game, F9 at the main menu, then: open the options, the car setup and the replay menus once each; start a race
   weekend; F9 when the session has loaded; F9 at the green light; drive or watch five laps with one pit stop, in rain if you can
   choose it, and change the camera a few times; after the race watch the replay for a minute; quit to Windows.
6. `runtime\GP4\gp4hook.log` must have a line `snapshot: session large1 range ...` and no `free disk` line.
7. `python -m gp4re runtime verify capture`, then set `enabled=0` again. `python -m gp4re capture import runtime/GP4/captures/large1 --move`, then
   `python -m gp4re capture derive large1`.
8. Send me: any crash, the import line and the derive line.

Expect about 400 snapshots and 2.5 GB (the last run: 487 snapshots, 3.1 GB).

## 6. For the next checkpoint

- **Item 64, runtime-level accepts.** The weakest part of the ledger: 410 functions, 62 KB. Two that were looked at again had real mistakes
  hidden by `emu=skip`: 0x00472100 (CreateFontA's weight passed as its orientation, and a missing store) and 0x005b90e0 (number parse
  not skipped for file versions below 0x420). 250 of the 410 skip an API that is modelled now: verify each without the skip.
  Both are corrected and accepted again without the skip.
- **Item 61, large functions.** Opus, largest first; the queue holds the retries.
- **Virtual calls.** Pop counts for the dead-argument rule (four functions of item 59).
- **Weak specs.** 0x00483110 passes on 2 cases (one takes minutes). Vertex buffers fully compared; engine +0x20d8 pinned to 1 in 0x004f7450, 0x004a3300 and 0x00490fe0;
  HasRollSource pinned in 0x00490970 and 0x00490fe0; larger lock buffers; 0x005ac050's +0x260 is an IDirectSound3DBuffer (17
  sources); 0x004da6b0 command 0x15; 0x004da0e0's event queue at 0x00a9ed00; 0x004be680's already-loaded texture path;
  0x004ba5f0's archive stream; 0x004dc340 block 0x4dca04; 0x00450710's null slot table; 0x004781b0's 17,195 unvaried bytes; 0x0049a1a0's
  4,587, and its inline spec is at the length limit: move it to `specs/layouts`.
  0x00485c50 runs only the first car (0x00a4d688 pinned to 0) on a made-up mesh, with its part tables (0x00644538, 0x006444d0,
  0x00644294) and keyword entry 0x32 of 0x0063ef90 set by the spec; its try takes 34 minutes. 0x0046d690 loads only empty textures
  (15 minutes). 0x004ea7f0 never sees an animation whose mesh name is unknown (the original then uses index 999 of 300). 0x00498220 never gets a glyph texture
  (CreateTexture always fails); 0x005053a0 misses three error texts, because CheckDeviceMultiSampleType fails with one code only
  (more codes would change about 8% of all fingerprints: add them with the next COM change).
- **Shared types due.** CTweenSys at 0x00a539bc (seven sources, each with its own part), the 0x230-byte message box at 0x00a64f58
  (0x004ac3d0, 0x004accc0, 0x004acb50), TvOverlay, the menu manager, JamFile and JamPicture, Mesh (declared per file in five sources), CarDynamicTexture
  (0x99c8 bytes); CountedString's field_08 and field_0c are the length and the capacity.
- **Unvaried data.** 0x009eb900+208, 0x00b491e0+64, 0x00b49180, 0x009ee164, 0x00b47e70, 0x009edc70, 0x009eb288.
- **In-game checks.** Worth a look although the gate passes: 0x0049a1a0 (the car render pass), 0x0044f5f0
  and 0x0051d036 (LoadImageA); 0x00485c50 with a full grid of cars.
- **Runtime.** `call_regs_cdecl` stops at 6 stack arguments; 0x005036f0 needs 8.

## 7. Audit and tokens

One new accept in 20, chosen at random, plus three extra large ones: 0x004c4740, 0x004bd7e0, 0x004eff90, 0x005002d0,
0x00466000, 0x00509ed0, 0x004dd7f0, 0x004ddbd0, 0x005c8c90, 0x004d22a0, 0x004a6560, 0x004d77e0, 0x0048cb30. None rejected. Two remarks: 0x004c4740 uses raw offsets
where 0x004bd7e0 defines the overlay's structure (one shared type is due), and 0x004dd7f0 leaves its count in ecx through a
helper kept out of line, which depends on the compiler: rewrite it with the regs form.

The table counts an accept only when the worker's own closing summary names it, so its accepts are too low
(section 1 has the real number) and its cost per accept too high.

### Tokens: p11o

Window 2026-12-27T00:00:00+00:00 to now (UTC). Counted from the transcripts by `tools/token_report.py` (one row per API response). Total = input + output + cache read + cache write. Priced = input-equivalent at API price weights (output x5, cache write x1.25 (5 min) / x2 (1 h), cache read x0.1). Compaction calls are not recorded with usage.

| Line | Workers | Accepts | Defers | Input | Output | Cache read | Cache write | Total | Total/accept | Priced | Priced/accept |
|---|---|---|---|---|---|---|---|---|---|---|---|
| retry <synthetic> COUNT 1 | 1 | 0 | 0 | 0.0K | 40.2K | 2,017.3K | 157.8K | 2,215.4K | - | 600.2K | - |
| retry opus COUNT 1 | 35 | 33 | 4 | 1.4K | 1,211.9K | 84,669.4K | 11,513.9K | 97,396.6K | 2,951.4K | 28,920.0K | 876.4K |
| retry opus COUNT 1, | 6 | 21 | 17 | 0.5K | 302.3K | 31,396.3K | 4,424.1K | 36,123.3K | 1,720.2K | 10,181.9K | 484.9K |
| **workers** | 42 | 54 | 21 | 1.9K | 1,554.4K | 118,083.1K | 16,095.9K | 135,735.3K | 2,513.6K | 39,702.1K | 735.2K |
| **lead** | - | - | - | 1.2K | 686.1K | 135,583.0K | 3,634.0K | 139,904.3K | 2,590.8K | 24,258.0K | 449.2K |
| **all** | | 54 | | | | | | 275,639.6K | 5,104.4K | 63,960.2K | 1,184.4K |

Workers without a JSON summary (counted, 0 accepts): p11o08, p11o24.

## 8. Regress of 30 December, and item 57

The nightly ran 1,624 of 6,230 changed functions before its 4-hour limit: 1,560 pass, 36 pending in-game, 28 fail. No failure in the
table below is a proven wrong reconstruction.

| Failures | Cause | State |
|---|---|---|
| 0x00456cb0, 0x0047ba80, 0x004ff070, 0x004ffc90, 0x005036f0, 0x00509ca0, 0x00509d80, 0x00512f2a, 0x0051b814, 0x0054bf98 | "expected one source, found 0": accepted in the shared ledger, source not in the main tree yet | all ten pass on the side branch; 0x00509d80 took 1,714 s against its 1,800 s limit, so it may time out in a loaded nightly |
| 0x00504da0 | stack-fill mismatch on uninitialised display modes; fixed by 52ea077d | passes |
| 0x00478120, 0x00501260, 0x00500d30 | the settings writer needs more than the default instruction budget | repaired, 200/200 |
| 0x00477cf0 | level tables and 0x00a662dc never varied | repaired, 200/200, full coverage |
| 0x005069d0 | SetParameters is modelled now and needs a valid DIEFFECT at 0x00ae696c | repaired, 200/200, full coverage |
| 0x00470c50, 0x0048d600, 0x00495d70, 0x004a7c00, 0x004accc0, 0x004bceb0, 0x004fcdb0 | GetFullPathNameA is modelled now, so the original runs on into the texture and buffer managers (0x0044f0a0, 0x0044f220, 0x0044f5f0, 0x00450370, 0x00450710) without their state | open: give them those functions' accepted manager inputs and remove the skip |
| 0x0046ca60, 0x0046c3f0 | timeouts under 0x0045a2c0/0x0045a330 | open: bound the loop inputs |
| 0x00458320 | faults in 0x004569d0 (0x00456a5d) | open: needs that function's file input |
| 0x004623a0 | mip and size branches never reached | open: coverage |
| 0x00506d30 | IDirectPlayLobby3A::CreateCompoundAddress is not modelled | open: model |

Item 57 is closed. 0x0052fcbf passes 200/200, 18 of 19 blocks and 11 of 12 directions. Its inputs script two passes through the menu, so
cases 2 and 3 run and the loop then leaves; the clamp for a selection above 3 is not reached. 6,163 bytes it reads are never varied.
The emulator now runs `rep movs/stos/lods` as one operation (tests in `tests/test_emu_soundness.py`); being a gp4re change, it alters
every fingerprint, so the next nightly will list all functions as changed.

## Pause, 31 Dec 16:50 (usage limit)

Ledger at 16:46: 87.93% of game bytes accepted, 359 deferred. Nothing is pushed since #212; no pull request is open.

- **Accept logs to check first:** 17 menu functions of p11o72 (`build/scratch/<addr>/r1.cpp`: 005c44b0 005c61d0 005c6d90
  005b77e0 005bb540 005c12c0 005b6ee0 005c5540 005c5630 005c64a0 005c64f0 005bcfc0 005ca260 005d1810 005d1e30 005d8e90
  005d8f10), 0x0051f849 (`v11.cpp`) and 0x00499f80 (`l1.cpp`) were being accepted in the background. Commit the new `src/`
  files; rerun `build/lead-20261227/acc.sh <addr> <file>` for any that is not accepted. Their layouts are committed.
- **Workers stopped mid-work, claims still open:** p11o77 on 0x00495f00 (the original ran up to the font manager), p11o73 on
  0x00553f72 (from `p3.cpp`/`p7`). Unreviewed: read their files before using them.
- **Workers left waiting on their own runs:** p11o75 (0x0050ec37), p11o78 (0x004a2a00), p11o79 (0x004999c0).
- **0x0054bb3d:** `r2.cpp` is unproven; read `build/scratch/0054bb3d/kv3.log`. It needs a `heavy.json` entry (cases 2-4) and
  `maxinsn=200000000`.
- **Next, callees all accepted now:** 0x0048f860, 0x004bd040, 0x004542f0, 0x004ffc30, 0x00464cb0, 0x00497d10, 0x005b6550 (the menu
  layout exists). `build/lead-20261227/sp.py` takes accepted specs apart for composing a caller's.
- **Tool changes today** (every accept is rechecked, about four nights): rep-string coverage, `CreateCompoundAddress`,
  float `values` in buffer layouts, spec strings up to 32 KB.
- **Checkpoint still to do:** export, README, STATE, ITEMS, cause table, laptop names file, the two idioms for `prompts/modules/`
  (`globals=fuzz` overwrites string constants; `if (i == 0)` in a loop can fold to false), the 1-in-20 audit, push, pull request.
- **Update 16:55:** 0x004a2a00 and 0x004999c0 accepted (88.19% of bytes, before the deferral below). 0x0051f849 failed on a real
  captured state (t1r2/derived-0@step2, fault at 0x004e5b76) and is deferred again. 0x004a2a00 is being re-accepted under its
  new name `LoadEnvironmentMaps` (`build/scratch/004a2a00/named.cpp`); until that lands, its source has the old name and lint
  will report it. p11o77 and p11o73 are paused again; p11o75 (0x0050ec37) has not reported.

## 9. Callee models, 31 December evening to 1 January

**Result.** The ledger stood at 88.19% at the pause; it is 90.05% at this checkpoint. Since #212: 300 functions accepted
for the first time.

**How items 55 and 56 were solved.** The menu runner, message boxes, file dialogs, the link waits and whole-frame callees cannot run in the
emulator. Their callers can: `model=0x<callee>` in a spec replaces a callee by its contract in `specs/callee_models.json` (evidence,
inputs, stack arguments, results, kept registers, writes; overrides per target). At every such call the gate compares the callee, its
declared inputs and all memory written so far, in both runs; everything undeclared is garbage afterwards, and the gate reports when
the caller reads something that the contract does not give.

*What such an accept proves:* the caller does the same as the original for every modelled outcome. *What it does not prove:* anything
about the callee. Callees marked "accepted" in the evidence have their own proof; the others are still open in the ledger.

**Corrected while doing this.** Replays no longer skip the function under test when it is itself a bridge of the harness
(`capture.replay_stubs`; 0x0051f849 was skipped in the original only). 0x00497d10 and 0x0051f849 are in the queue again.

**Waivers.** 19 `dead` rows for 0x00511810 (race weekend flow): the jump-table clamps and the stage values that its callees cannot return.

**Cause table, 1 January, 02:45** (open functions, after the sweep):

| Cause | Functions | Bytes | Largest |
|---|---|---|---|
| with an Opus worker | 2 | 8,685 | 0x00495f00, 0x005118b5 |
| callee model possible, candidate not written yet | 50 | 8,267 | 0x005424e8, 0x0053f861, 0x00535538 |
| too slow to emulate (colour and light tables, per-car driver) | 14 | 6,478 | 0x00553f72, 0x0043e488, 0x004405a4 |
| input: no layout that gives enough valid or covering cases | 30 | 5,976 | 0x005016c0, 0x00465650, 0x005d9320 |
| model missing: D3DX mesh, DirectSound, DirectPlay, DirectInput, Bink | 17 | 4,801 | 0x004658a0, 0x004aa2c0, 0x004d1470 |
| accept running or queued (comparison passes) | 25 | 4,697 | 0x005458f7, 0x00544cdb, 0x0052a36d |
| model missing: Windows or C runtime (printer, sockets, heap, files, time zone) | 13 | 2,025 | 0x004d39d0, 0x00507e50, 0x00482d00 |
| body: a register or flag differs (stack-derived flags, exception frame) | 7 | 1,360 | 0x004985b0, 0x005b4780, 0x00529cc9 |
| not functions, or never return (ruling or gate rule needed) | 9 | 542 | 0x00512240, 0x00407ffb, 0x005c0050 |
| **total** | **167** | **42,831** | |

**Perhaps not functions.** 0x00536911 and 0x005ab766 look like tails of accepted functions, but each has a second caller to check first;

**Next checkpoint (gate changes, together).**
- A conditional jump whose taken side is a modelled callee is not counted as taken (`emu._note_reached` is not called for the model's
  address): 0x0051248c passes every case and fails only coverage (`0x5124b1:taken`).
- A target override may not add `keeps` or drop an input; both were worked around with the callee's own contract.
- `model_reads_difference` reports the upper bytes of a masked dword read when the body itself wrote the low byte (0x0049738f).
- An oracle rule for functions that never return (0x0051e4f4, 0x0051e4fb, 0x00407ffb, 0x00512240).

**Weak proofs to strengthen:** 0x004999c0, 0x005b6550, 0x0049dbb0, 0x0054a894, 0x0053080f, 0x005bb540, 0x005c5540, 0x005d1e30, 0x0050c980,
0x0050fa26, 0x0046cb30, 0x004dd490, 0x004c6e40, 0x004e64f0, 0x0050edb6, 0x00489a10, 0x00489620, 0x0051cd93, 0x00483110, 0x00500ec0, 0x005d09b0,
0x00507000, 0x00497d10, 0x005238b3, 0x0054b212, 0x004c7430 (queue drawing path), 0x00511810 (0x0066fe38 pinned to 0).

**Audit,** 12 of 247 at random: 0x0054facf, 0x00553ec4, 0x0054a7da, 0x005d8f10, 0x0054bae4, 0x00532424, 0x004e5050, 0x00533718, 0x0052faa1,
0x00534b79, 0x00547a8b, 0x0050e321. None rejected. Remark: the menu accepts return jump-table addresses and flags in registers because a
caller is unknown; that goes in the readability pass once liveness covers the dispatcher.

**Names.** `docs/naming/laneb-2027-01-01.tsv`: 37 rows, all applied as provisional. The laptop can take the file as its name list; the sources
still say `FUN_` for those functions.

## 10. Checkpoint p11d, 1 January: the queue is empty

**Result.** 8,538 functions accepted, 1 deferred (0x0053740d, 62 bytes). No accepted source skips the comparison any
more: `emu=skip` is gone from `src/gp4`, and the 117 accepted-runtime functions without a skip passed too.

| Open function | Bytes | Cause | Needs |
|---|---|---|---|
| 0x0053740d `GameMain_InitRunMenuLoopAndClosedown` | 62 | saves esp and a landing address, which C++ cannot express | the owner's ruling |

### The percentage was wrong: 92.5% is 99.996%

The denominator held 1,829 excluded rows (127,913 bytes) that still had the kind "game"; 1,751 of them had lost their reason when
the ledger was rebuilt from `progress/ledger.txt`. Each was classified by following every accepted function's flow through
its jumps and jump tables (`build/lead-20261227/gaps.py`, `why.py`) and its reason written back (backup:
`state/gp4re.20270101-before-reasons.sqlite`):

| What it is | Rows | Bytes |
|---|---|---|
| C runtime and static libraries from 0x005da8e0 on | 593 | 57,072 |
| false start: every byte belongs to an accepted function | 136 | 31,223 |
| D3DXMath and helpers, 0x0055b895-0x00560000 | 132 | 18,261 |
| jump tables, text, constants, instruction fragments | 835 | 12,075 |
| false start, partly data or padding | 47 | 7,403 |
| library region R4 | 3 | 506 |
| dead code (below) | 3 | 270 |
| padding | 3 | 8 |

`gp4re status` now leaves excluded rows out of the denominator. The kinds were not changed, because caller liveness reads them.
**Earlier percentages in this project are against the old denominator** (1,715,930 bytes) and compare only with each other.

The same pass looked for GP4 functions missing from the ledger: none that live code reaches. It did find code nothing refers
to. Whole functions: 0x0053966c (300 bytes), 0x0053dfe8 (250), 0x00540c93 (114), 0x0054a4a7 (110), 0x0053eb36 (76),
0x00540bb1 (53), 0x005387b5 (33), 0x0054fdbd (33), 0x0054e1d5 (29), 0x00534d39 (26); and blocks inside accepted functions
behind an unconditional jump, such as 0x00546342, 0x004301f8, 0x0052583f, 0x00556459, 0x005564c1 and 0x005264ed. They are not in
the count. Whether to recover the dead functions is the owner's choice. The limit of the method: an address computed at run
time would not be seen.

### Faults that the skipped comparisons had hidden

| Function | What the accepted source did |
|---|---|
| 0x00509250 (window procedure) | took Alt keys (0x104, 0x105) as ordinary keys |
| 0x00508a90 | resolution presets one entry off against the jump table 0x00508e7c |
| 0x005c7eb0 | mouse poll skipped an event after a wheel movement (the message of 22d4342c describes it wrongly) |
| 0x0053e0e2 | emptied the key queue on every turn |
| 0x00544fa6, 0x00544a3f | did not report registers they change |
| 0x00509b50, 0x00509f00 | ecx and edx after import calls |

### Checks

- Test suite after the last gate change: 903 tests, all pass (8 skipped). Contract test passes.
- Sample regress with the changed gate: 107 of 107 (70 random functions and those using the changed models, 60 cases each).
- Not run: the full regress. `emu.py` and `com.py` changed, so every function needs a recheck, about four nights.
  Until then the other accepts stand on the gate version they passed.
- Hold the ledger claim while an Opus worker works on a function; lane B took one in between.

### What the new accepts do not prove

A caller accepted through callee models is proven for the modelled outcomes, not for the callees together. In addition to
section 9's list:

- Never-returning and endless functions are compared up to a fixed number of modelled calls (`stop=`): 0x0054a2c3 1,500,
  0x00445b9a 600, menu loops 60 to 200.
- Window calls never run a window procedure, and timers never fire by themselves.
- Reduced cases: 0x0050b748 and 0x00527592 48, 0x0040563c 40, 0x00484050 64; `specs/heavy.json`: 0x00510cfc, 0x00550aab and
  0x0051c9cb 3, 0x0054c815 2, 0x00512c8d 4, 0x004839d0 12.
- Pinned state: 0x0054b9a9 session kind 0; 0x0053daae window active; 0x00495f00 its start-up globals.
- Paths not run: no memory in 0x0053783e (waived), 0x005c8740 and 0x005bd1a0; the clamp in 0x0043e488; D3DXCleanMesh success in
  0x004685a0; text meshes and meshes over 2 faces in 0x004658a0 and 0x00465650.
- Every callee is modelled in 0x00553f72 and 0x0054bb3d; replay of 0x0051f849 and 0x004d6cb0 is cut at `derive=4`.
