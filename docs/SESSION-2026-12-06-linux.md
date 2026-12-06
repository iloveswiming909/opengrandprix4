# Session 2026-12-06: moving the pipeline to the Linux laptop

Machine: Linux Mint 22.3, 4 cores, 3.7 GB RAM, 206 GB free. Branch `linux/msvc-wine`, from
`main` at `fea8e57`. The first half of the session (doctor, analyze, the `fix_switches` dry run,
the `add_starts` restore, msvc-wine) is written up in more detail in `firstrequest.md`; this is
the whole session in one place.

## Outcome

| | Before | After |
|---|---|---|
| `gp4re doctor` | MSVC and analysis FAIL | all required checks ok |
| Compiler | Windows-only lookup | MSVC 19.52 (VS 18.12.1 Build Tools) under Wine via msvc-wine |
| Ledger | did not exist (`state/` is gitignored) | rebuilt and seeded: 5,669 accepted, 306 accepted-runtime, 126 deferred |
| Progress (`gp4re status`) | 0% | 32.52% of game code bytes |
| Whole-set compile | | 5,977 / 5,977 sources compile, 0 errors |
| `regress` | | stopped by low memory at 1,192 of 5,975; 1,169 pass, 23 fail |

## 1. Analysis and missing starts

- `gp4re analyze` found 12,654 functions (10,497 game). The checkpoint `d71cbd4` had 12,993
  functions, and AGENTS.md says 12,838.
- 81 starts the old ledger had worked on (64 accepted, 15 accepted-runtime, 2 deferred) were
  missing. They were found by comparing with the committed `progress/ledger.txt` and re-added with
  `tools/add_starts.py`. The analysis now has 12,735 functions, and every accepted `.cpp` has a
  function row.
- `tools/fix_switches.py`: dry run only. The 1-byte-apart starts it proposes are real (empty `ret`
  handlers the old ledger accepted). Some tables it flags (`0x546838`, `0x54d7ac`) look like
  table bytes being decoded as code, so check them before applying.

## 2. msvc-wine (WORKLOAD.md section 7)

- `gp4re/msvc.py` finds msvc-wine's `bin/x86` wrappers through `GP4RE_MSVC_WINE`, or
  `~/opt/msvc` by default. Response-file paths are written as `z:` paths (`msvc.toolpath`),
  because the wrappers do not rewrite those; the same fix is in the hook link
  (`gp4re/runtime.py`).
- `verify 0x00401d80` passes (tier A, emu 200/200, 6 s), and so do 8 sampled accepted functions
  across R1/R2/R3/R5.
- One `cl` call takes about 2 s under Wine, so a cold whole-set build of 5,977 sources takes
  about 3.3 h on one core. Keep `wineserver -p` running, and warm `build/obj` with parallel
  compiles before `regress`. With the cache warm, regress links once in seconds.

## 3. `tools/seed_ledger.py` (new)

Seeds a fresh ledger from `progress/ledger.txt` through the gp4re db layer (`db.connect`,
`db.tx`, `db.log_event`). It is a dry run by default; `--apply` backs up the database to
`state/backups/` first.

- accepted / accepted-runtime: set only when the listed `src/` file exists (all 5,975 did). The
  ledger's `src` is set, and the track follows the source folder (no changes were needed).
- The 5 accepted functions that the fresh analysis classified as library code were included
  again (kind `game`, as `work include` does): `0x004fd0d0`, `0x00507a00`, `0x00507a10`,
  `0x0054d04c` (crt) and `0x00507ab0` (crt?).
- deferred (126) and excluded (2,105) are set only on rows that are todo now. One deferred row
  is excluded as library code now and was left alone. 201 snapshot rows are not functions in
  this analysis.
- Each change is logged as a `seed` event. Running it again changes nothing.
- **What the snapshot cannot restore:** names (61 in the checkpoint), the active goal
  (`race-mark0`), attempts, the reasons for deferring and excluding, and each accepted
  function's `best` field, which holds the replay sessions its T1r verdict ran on.

Applied: 8,206 changes. Backup: `state/backups/gp4re.20261206-184902.before-seed.sqlite`.

## 4. `gp4re regress --jobs 2`: partial

Claude Code stopped the run because the laptop ran critically low on memory. Before that it
covered **1,192 of 5,975** accepted functions, `0x00401000` to `0x0042b4b3` (mostly R1, the
sim core): **1,169 pass, 23 fail**, and 517 of the passes rest partly on unvaried game data.
No ledger state was changed because of regress.

### (a) Spec uses capture replay: 0

No accepted source declares `replay=` in its `GP4_IMPL` spec. (30 sources say "replay", but
they mean the game's race replays.) T1r evidence lived in the old ledger's `best` field and in
`build/captures/`; neither came over, so regress here runs on generated inputs only. Some of
group (c) may be functions that were accepted on real-state replay; there is no local record to
tell which.

### (b) Looks like the newer compiler: 2 confirmed, 2 probable

There were no build errors: all 5,977 sources compile with 19.52. The newer compiler shows up in
code generation instead:

| Function | Gate | Evidence |
|---|---|---|
| `0x0040b0da` | shape tier C, global `0x89423c` missing | source `field -= 0x0089423cu`; 19.52 emits `add dword ptr [esi+0x1c], 0xff76bdc4` (negated immediate), so the shape audit no longer sees the address |
| `0x00410a65` | shape tier C, global `0x7adb4c` missing | same pattern: `add eax, 0xff8524b4` for `- 0x007adb4cu` |
| `0x0040a115` | emu: `pf` original 1 vs reconstruction 0 (eax=2, edx=0xffffffff) | probable: the flags output depends on which instructions the compiler picks |
| `0x004200a7` | shape tier C, 6 extra globals `0x63899c`..`0x638b3c` | probable: absolute addresses where the original used base + offset; not disassembled yet |

### (c) Everything else: 19, all emu inconclusive

| Reason | Count | Functions |
|---|---|---|
| insufficient target-body coverage | 9 | `0x004084e4` `0x0040ce15` `0x0040ce6e` `0x0040dd18` `0x0040f943` `0x004247fa` `0x00424d65` `0x00428481` `0x0042a354` |
| emulation exceeded 300 s wall clock | 7 | `0x00408478` `0x0040b0ac` `0x0040b0c3` `0x0041970f` `0x0041df3f` `0x00422642` `0x0042506e` |
| cases invalid for the original (fault or timeout) | 3 | `0x0040dfb8` (3/100) `0x0041d645` (1/100) `0x00418138` (29/100) |

The 300 s limit is wall-clock time, and the machine was swapping hard enough for the run to be
killed. The 7 timeouts, and probably the 26 timeouts inside `0x00418138`, may be the laptop and
not the reconstructions. Coverage and invalid-original failures are what losing the replay
evidence would look like, but that is not proven.

## 5. `tools/twin_retry.py`: dry run

79 functions to do have an accepted twin (72 todo, 7 deferred), and 0 were skipped. By region:
R5 43, R3 26, R2 10. One twin, `0x005a7b20`, covers 30 of them, and `0x004015dc` covers 15.
18 carry the warning "spec uses a layout made for the twin". Nothing was written or claimed.

## Next steps

1. Finish regress in pieces small enough for 3.7 GB: `--jobs 1`, or `regress --addr ...` in
   address batches, with nothing else running. Then re-run the 7 timeouts on an idle machine
   before believing them.
2. Shape gate vs the newer compiler: teach the shape audit to accept `add x, -IMM` as a
   reference to `IMM`, or rewrite those sources so the compiler keeps `sub`. Lead decision;
   upstream accepted these with an older MSVC.
3. Ask upstream for its `state/gp4re.sqlite`, or at least an export of the `best` (replay)
   fields and names, plus `build/captures/`, so T1r verdicts can be repeated here.
4. Restore the active goal and names (the checkpoint had `race-mark0` and 61 names).
5. Run `tools/twin_retry.py --try` (79 candidates) once regress is understood.
6. Check the self-referencing tables before applying `tools/fix_switches.py`.
