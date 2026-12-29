# Session 2026-12-27/28, desktop, production-11

Branch `desktop/production-11` from `origin/main` (after #211). Gate changes were made in the side tree
`../ogp4-p11` (`desktop/p11-oracle`) and merged on 28 December at 19:28 and about 20:15, after the regress ended.

## 1. Result

@@RESULT@@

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

@@CAUSES@@

31 of these functions (34 KB) are queued or with a worker: their stated blocker no longer exists.
"Body mismatch" is the newest candidate's verdict in the sweep of 28 December; functions without a candidate are
sorted by their ledger entry, so "input" and "model" there are the last worker's reading, not a measurement.

**Holders.** 0x0054acd3, 0x0046b1a0 and 0x00450710 held 58 functions between them. An unaccepted callee is not a blocker
in itself, since callees run at their original address. The waiters whose original runs were requeued at once; the others
stop on their own inputs. 0x0046b1a0 (File_OpenFromWadOrDisk) is accepted: 184 real states and 200 generated cases.

## 4. What changed in the gates

| Item | Change |
|---|---|
| 53, 59 | Liveness v19: constant loads, masks, COM calls, masked call tables, argument counts of imports (a thunk pops what its import pops). A cdecl function's own argument slots are not compared where every caller drops them. |
| 54 | The function's own unwritten frame holds one byte per case in both versions, in replays too. `stackfill=<byte>` pins it. Two pointers into the two finished frames compare as equal. |
| 57 | GetFullPathNameA, GetPrivateProfileStringA, HeapValidate and the gdi32 font and bitmap calls are modelled. |
| 58, 48 | `files={<glob>[!]:<content>}` gives files real contents (`gp4re/filedata.py`, `specs/files/`). |
| 60 | 0x0044f5f0 and its callers have specs. `comfail=fail:<Method>` makes one COM method always fail. |
| - | A pending verdict without an explicit `emu=skip` needs half of the blocks. |
| - | `allocfail=<size>#<n>` fails one of the first n allocations of one size. |
| - | Flags left by `add esp, n` are skipped per case, only on paths that end that way; every other path compares them. |

Liveness v20: the dead-argument walk uses import argument counts and skips
overwritten slots: 141 functions gain dead slots, none loses any. 0x0047ba80, 0x004e7b00, 0x00456cb0, 0x004a9960 and
0x00475cf0 still need the argument counts of virtual calls.

**Tests.** After the merge of 28 December, 19:28, four tests of `test_capture_epilogue_flags` failed because their fakes lacked new
fields; only part of the suite had been run then. The fakes are fixed and the whole suite was run before the second merge.

## 5. Captures instead of layouts

**Yes, they work.** Real renderer states replay validly with their D3D pointers: 0x0044f5f0 154 of 154, 0x004e64f0 43 of 43,
0x004d2fb0 25 of 25. They reach few blocks alone (0x004e64f0: 17 of 181), so generated cases stay necessary; real states prove
the common path and show what a layout must look like.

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

- **Item 61, large functions.** Opus, largest first: 0x0048e0b0, 0x00485c50, 0x0049dbb0, 0x005d09b0, 0x005b5bc0,
  0x004dfe90, 0x004798b0.
- **Slow derivation.** 0x004302e7 "never returned a verdict" because finding its 51 real states re-runs every parent capture of
  six sessions (0x004362cd, a whole AI tick, hundreds of times). `derive=<n>` caps it per session. Better: `capture derive`
  records which snapshots contain a state of each callee, and the replay runs only those (item 62).
- **Virtual calls.** Pop counts for the dead-argument rule (four functions of item 59).
- **Weak specs.** Vertex buffers fully compared; engine +0x20d8 pinned to 1 in 0x004f7450, 0x004a3300 and 0x00490fe0;
  HasRollSource pinned in 0x00490970 and 0x00490fe0; larger lock buffers; 0x005ac050's +0x260 is an IDirectSound3DBuffer (17
  sources); 0x004da6b0 command 0x15; 0x004da0e0's event queue at 0x00a9ed00; 0x004be680's already-loaded texture path.
- **Unvaried data.** 0x009eb900+208, 0x00b491e0+64, 0x00b49180, 0x009ee164, 0x00b47e70, 0x009edc70, 0x009eb288.
- **In-game checks.** 0x0044f5f0 and 0x0051d036 (LoadImageA).
- **Runtime.** `call_regs_cdecl` stops at 6 stack arguments; 0x005036f0 needs 8.

## 7. Audit and tokens

One new accept in 20, chosen at random, plus three extra large ones: 0x004c4740, 0x004bd7e0, 0x004eff90, 0x005002d0,
0x00466000, 0x00509ed0, 0x004dd7f0, 0x004ddbd0, 0x005c8c90, 0x004d22a0. None rejected. Two remarks: 0x004c4740 uses raw offsets
where 0x004bd7e0 defines the overlay's structure (one shared type is due), and 0x004dd7f0 leaves its count in ecx through a
helper kept out of line, which depends on the compiler: rewrite it with the regs form.

@@TOKENS@@
