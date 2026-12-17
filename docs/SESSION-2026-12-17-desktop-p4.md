# Session 2026-12-17, desktop, production 4

Branch `desktop/production-4` from main 3ccfd32 (PR #69). Lead on Opus. Times UTC.

## 0. At the PC (owner list, with preflight and verify)

`python` = `.venv\Scripts\python.exe`, from the repo root; nothing else runs meanwhile. Every launch step
starts with `python -m gp4re runtime preflight <step> --no-sound` (must print READY: it shows the hooks,
sound, telemetry/watch, snapshot and d3dlog mode the game will load) and ends with `python -m gp4re
runtime verify <step>` (must print RUN COUNTS) before any `keep`. Launch with `--step <step>`: it refuses
on a FAIL. Hooks are set with `install --hooks on|off`, not `set GP4RE_HOOKS` (in PowerShell `set` sets
no environment variable, and install then hooks everything).

1. ISO, 5 min: mount; `dir <X>:\sound\PC\tk1.st1`. Send: letter, file found?
2. No-sound smoke, 10 min: `python -m gp4re runtime prepare`; `runtime preflight smoke --no-sound`;
   `runtime launch --no-sound --step smoke`; one lap; `runtime verify smoke`. Send: started? dialog
   text? crash (`runtime/GP4/gp4hook.log` tail)?
3. M3 hooks off x2, 25 min: `python tools/m3_telemetry.py watch`; `runtime install --hooks off`;
   `runtime preflight m3-off --no-sound`; `runtime launch --no-sound --step m3-off`; AI race, no keys
   (no replay, no restart) until lap 2 ends, quit; `runtime verify m3-off`; `m3_telemetry.py keep off`;
   again (preflight, launch, verify), copy to `build/m3/telemetry-off2.csv`; `m3_telemetry.py diff
   <off> <off2>`. Send: empty diff or first step.
4. M3 hooks on, 15 min: `runtime install --hooks on`; `runtime preflight m3-on --no-sound`; same race
   with `--step m3-on`; `runtime verify m3-on`; `keep on`; `diff`. Send: the diff. Bisect
   (`tools/hook_bisect.py`) only if time allows (preflight m3-on before each bisect run is expected to
   show MIXED hooks: read the mode line, not the verdict).
5. Capture, 30 min: `runtime install --hooks off`; `python tools/pick_sites.py --write`; `[snapshot]
   enabled=1` and a new `session=`; `runtime preflight capture --no-sound`; launch `--no-sound --step
   capture`; race through a pit stop; `runtime verify capture`; `enabled=0`; `python -m gp4re capture
   derive <session>`. Send: session name, size, crash or not, derive line.
6. D3D pilot, 20 min: `runtime install --hooks off`; `[d3dlog] enabled=1 frames=30`; `runtime
   preflight d3d --no-sound`; launch `--no-sound --step d3d`; replay paused, F9, quit; `runtime verify
   d3d`; log to `build/d3d/A/`, repeat to `A2/`; `python tools/d3d_diff.py A A2`; `enabled=0`.
   Send: IDENTICAL or first difference.

## 1. Race check (17 Dec, 12:35:40-12:42:26)

From the files only. Step 3 (M3 hooks off), first run. **Does not count.**

| Check | Found | Evidence |
|---|---|---|
| Which run | step 3 attempt: hooks off, telemetry on | `gp4hook.log` 12:42:26, `telemetry.csv` 12:42:13, `log.txt` 12:35:40; no `d3dcalls.log`; no `build/m3/`; `build/captures/` newest 10 Dec |
| Install | not re-run today: `gp4hook.ini` and `dinput8.dll` are from 10 Dec (03:25 / 02:48); the 10 Dec install was hooks-off | ini [hooks] all `=0`; log `0 hooks installed, 5975 listed off (6237 reconstructions compiled in)`; ledger now 6,447 accepted (stale for step 4, harmless for 3) |
| Telemetry tap | on, entry 0x004362cd | log `telemetry: entry 004362cd -> stub ... 10 watches` |
| [watch] | **not the M3 set**: the 10 install defaults (clocks + car0x/car0z), `m3_telemetry.py watch` not run (no `; M3` line, no `c00_` fields) | ini [watch] |
| Rows | 11,043 rows, step 1..10,212; **the step counter went back twice** (6709->6301 after a 1.8 s pause, 6812->6391 after 1.9 s): 831 steps repeat, so a step-aligned diff is not possible. Sim clock 340 s; no lap field watched, lap 2 not provable | `telemetry.csv` |
| --no-sound | **did not take effect**: no `no_sound` key in [runtime], no `no_sound:` line in the log, dsound.dll threads running | ini, log thread list |
| Snapshots | off (`[snapshot] enabled=0`), d3dlog absent | ini |
| Faults | none: `detach ticks=11043 marks=0 faults=0`, clean exit | log |

The log is kept as `build/m3/rejected-2026-12-17-1242.csv` (not used for M3).

Added: `python -m gp4re runtime preflight <step>` (ini + dll + ledger: hooks, sound, telemetry/watches,
snapshots, d3dlog, coverage, stale install, unkept telemetry; prints the mode; exit 1 on FAIL),
`runtime verify <step>` (log + telemetry after the run: hooks installed, dsound stubbed, tap, faults,
one row per step), `runtime install --hooks on|off`, `runtime launch --step <step>` (preflight, refuses on
FAIL). Test `tests/test_preflight.py` (5). On today's files: preflight m3-off NOT READY (sound, watch),
verify m3-off RUN DOES NOT COUNT (sound, rewinds).

## 2. Nightlies 12-13 to 12-17 (read; 12-17 in full)

Each night: full regress of 6,447 accepts at 4 jobs (283-288 min), Ghidra re-export (2.3 min), nightly
probe of 40 functions (13.2 min), all rc 0, 15.7-16.7 GB free.

| Nightly | pass | pass-pending-runtime | fail | Verdict changes vs the night before |
|---|---|---|---|---|
| 12-12 | 6,015 | 310 | 125 | (read in production 3: 3 real breaks requeued) |
| 12-13 | 6,016 | 310 | 121 | 0x005b4480 fail -> pass (the 300 s wall under load seen on 12-12); 3 requeued rows left the set |
| 12-14 .. 12-17 | 6,016 | 310 | 121 | none |

12-17 in full: the 121 fails were all failing on 12-11 too (the known C6 set, nothing new): emu
mismatch 79 + 2 runtime, shape tier C 18, emu coverage inconclusive 11, coverage under the wall
(timeout) 9, shape+emu 1 (0x005ab750), no-gate runtime row 1 (0x004b4c40). No function changed
verdict after 12-13, so nothing to re-run alone and nothing to requeue. The 20 timeout/inconclusive
rows of the old set are re-run alone once the PC is free (not a requeue: an old-set re-check).

## 3. M3 hooks off x2 (owner, 13:2x-13:37): not deterministic

Both runs verified (preflight READY, verify RUN COUNTS: 0 hooks, dsound stubbed, 402 watches, one row
per step, 0 faults; off 6,747 steps, off2 5,918). Diff over steps 1..5,918: 375 of 405 columns differ.
The sim clocks never differ (clock, step, stepper, dtms, dtfrac, cwnorm, fpucw, mxcsr), so the step
alignment holds. Order of divergence: `ccSpeed` on all 22 cars at step 1 (it varies every step: 3,261
distinct values in A); fuelLaps and engineRPM at step 125; positions, speeds, steering at 571-578
(the cars start moving); segNr 601; timeLast 3,275. The original differs from itself from the first
step: a random state seeded per run (time or tick based, not located yet) drives ccSpeed. M3 stops
here as planned: a hooks-on diff means nothing until the seed is pinned. Next (lead, static): find the
seed and its source, add a hook option that pins it, then repeat step 3.

## 4. Checkpoint 6 (rules changed here only, then frozen)

Code fixes by three lead sub-agents (general-purpose), each with a brief and a test; prompt edits and
rulings by the lead. The owner ran the capture/D3D steps at the same time (light CPU only: no regress).

| Item | Result | Test |
|---|---|---|
| `_chkstk` as implied (f02) | already in place since ckpt 5 (`shape.COMPILER_IMPLIED = {0x5dd520}`); 0x00483380 accepted | `tests/test_shape_compiler_implied.py` |
| Epilogue `add esp,N` flags (f01) | emu: since ckpt 5 (0x0045b260 accepted). Replay: new `emu.flags_not_compared()` (flag_exempt.json + `epilogue_stack_flags`, one implementation) used by `emu.differential` and `capture.replay_differential`; the replay's warning goes into the gate's warnings like the emu gate's. 0x0045b260 has no captures, so no replay changed | `tests/test_capture_epilogue_flags.py` 5/5; test_capture 38/38; test_epilogue_flags 8/8 |
| GetModuleHandleA model (f07) | already in place since ckpt 5 (stub: 0x400000 for NULL/GP4.exe); 0x004ad170 accepted 17/17 | `tests/test_stubs_module.py` |
| twin_retry gate stamp | copies carry `// twin_retry: gates <fp>` (wave_freeze's `gates` digest, new `gates_fingerprint()`); an old stamp is replaced; same gates -> identical copy (still REFUSED), new gates -> new try. work.py's identical check unchanged | `tests/test_twin_retry.py` 15/15 (4 new); dry run 38 candidates |
| Per-ID claim file (g02) | core (both worker files): a saved claim goes to `build/scratch/<ID>-claim.txt` | - |
| "Repeat until handled = N" (g01, g09) | core loop rewritten: "Repeat steps 1-5 until handled = N ... (one claim is not the end of the run)" | - |
| GP4_GLOBAL idiom (f06) | core: an lvalue expression, `#define DAT_x GP4_GLOBAL(t, a)` | - |
| adoption_lists class column (L4) | the row's `class` column, else the file stem: 848 of 848 listed functions tied to an adopted type (620 before); 32 CGP4Shader rows move to their derived shader classes | `tests/test_adoption_class.py` 4/4 |
| check_types paths (L3) | `--source adopted|proposed|both` (default both; results say which); a header address is a method only with a ledger state word, a vtable slot number or a field-evidence access mark. Proposed: 57 PASS/4 FAIL -> 59/1/1 SKIP; adopted (new): 61/1/1 SKIP. 3 old straddles were false; the real one left: Class_005f0850_members.h +0x0 over field_00 at 0x0047dcd0 | `tests/test_check_types_paths.py` 6/6 |
| 0x0054defe ruling (g09) | 0x54e004..0x54e010 is the inline string "Bad format\r\n"; 0x54e011 is reached only by 0x54defe's `jge` at 0x54e000 and 0x54e01d only by its `jmp` at 0x54e002; the `popal; popal; popfd; ret` undoes 0x54defe's own `pushfd; pushal`. Absorbed: both starts kind data + excluded, 0x54defe re-explored 265 -> 277 bytes, row in `docs/boundaries/rulings-manual.tsv`; requeued priority with the note | - |
| 0x005aa600 dead path (g04) | verified: 0x5aaf70 returns 0 when word[+0x54]==0xffff, and on its other paths writes only [+0x56] (slot 0x78 -> 0x5b3cd0 -> 0x5adbd0, IDirectSoundBuffer::GetStatus, writes only its stack out-parameter; slot 0x80 only after [+0x56]=0); `specs/coverage_exempt.json` block 0x5aa63b + 0x5aa639:fallthrough with the proof | **ACCEPTED** (v3 + a comment line: 200/200, blocks 7/7, directions 8/8) |

Unit tests of the touched areas: 89 run, OK.

## 5. Capture run (owner, step 5): counts

verify capture: RUN COUNTS (0 hooks, dsound stubbed, 4 F9 marks, 0 faults, 5,063 ticks). Session
**c1e**, 3.1 GB, 467 files, moved to `build/captures/c1e` (`capture import --move`; 13 GB free after).
Snapshot summary: taken 700, written 487, dropped 240, heap 193. No 0x005ad79a sound crash without
sound. `capture derive c1e` not run yet (CPU; next session).

## 6. D3D pilot (owner, step 6): IDENTICAL

GP4 has no saved replays: the owner loaded a saved game (GPSAVES) mid race, paused at once, F9, 5 s,
quit; twice. Hooks off, d3dlog frames=30. `tools/d3d_diff.py build/d3d/A/d3dcalls.log
build/d3d/A2/d3dcalls.log`: 29 frames compared (from frame 1), 15 functions, **IDENTICAL**. Log sizes
17.2 MB / 11.5 MB (the windows start at a different point; the compared frames match). A paused saved
game is a valid fixed scene for the renderer pilot. `[d3dlog]` and `[snapshot]` set back to enabled=0.

## 7. Session totals (12:40-14:15)

Accepts: 1 (lead, 0x005aa600 after the ckpt 6 ruling); no waves ran (owner at the PC). Priced
(`tools/token_report.py --since 2026-12-17T12:40`): lead 1,895.6K; checkpoint 6 sub-agents (3,
general-purpose) 947.8K. Per band: none (no worker waves).

## Next (production 4, continued)

1. `python -m gp4re capture derive c1e` (CPU), then `capture states` for the unblocked functions.
2. Re-run alone the 20 old timeout/inconclusive regress rows (section 2).
3. Waves on wave h's frozen rules: big lane (Opus >512) waves of 10; Sonnet <=512, 8-10 workers; a
   wave summary agent; checkpoint after each. Requeued first: 0x0054defe (ckpt 6 ruling).
4. M3: find the per-run random state behind ccSpeed (static), pin it in the hook, repeat step 3.
5. D3D pilot with hooks on (renderer reconstructions) against run A, same saved game.
