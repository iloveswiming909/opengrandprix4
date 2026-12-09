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

---

# Follow-up 2026-12-07 (branch `shape/negated-imm`)

## 1. Shape audit: negated add/sub immediates

MSVC 19.52 compiles `x -= ADDR` as `add x, -ADDR`. `gp4re/shape.py` now counts an `add`/`sub`
immediate whose 32-bit negation is a data address in the image (past the headers, outside
`.text`) as a reference to that address. The rule applies to the reconstruction
(`recon_facts`) and to the original (`original_negated_refs`), because the analysis records only
plain addresses. Test: `tests/test_shape_negated_imm.py` (13 cases, synthetic images; 11 fail
without the fix).

| Function | Before | After |
|---|---|---|
| `0x0040b0da` | shape tier C | **PASS** tier A, emu 200/200 |
| `0x00410a65` | shape tier C | **PASS** tier A, emu 200/200 |
| `0x004200a7` | shape tier C | still tier C (emu 200/200 passes) |

`0x004200a7` is not a negation case. The original loads `mov ebx, 0x6380d8` and works through
`[ebx+0x6c]` .. `[ebx+0xbc4]` (four records 0x300 apart). 19.52 folds each base + offset into an
absolute address (`[0x63899c]` = `0x6380d8+0x8c4`). The audit treats addresses within
`FOLD = 0x800` of an original global as the same object, so the six past `+0x800` are reported
as extra: `0x63899c`, `0x638a44`, `0x638a8c`, `0x638b34`, `0x638b38`, `0x638b3c`. Possible fixes
(lead decision): let the original side add `mov reg, IMM` + `[reg+disp]` effective addresses, or
widen FOLD for this case.

## 2. `0x0040a115` requeued

`gp4re work requeue` only handled deferred/claimed/orphaned rows, although the lead playbook
requeues accepts that an audit rejects or regress breaks. It now also takes accepted and
accepted-runtime rows, plus `--note` (kept in `why` and the event log). `0x0040a115` is todo at
priority 2. Note: pf original 1 vs reconstruction 0 at eax=2, edx=0xffffffff; it also fails a
standalone verify. The source copies `eflags` from its `call_regs` to `0x00409cf2`, and
`0x00409cf2` passes 200/200. So the difference is in how the flags come back through
`call_regs` in this build; the cause is not established. Its source stays in `src/` until a new
accept replaces it.

## 3. `tools/twin_retry.py --try`

The JSON line, summarised (full line: build log of the run):

- **accepted (32):** `0x004d2450` `0x004d2b60` `0x004d4970` `0x00513ce1` `0x00547134`
  `0x005a7370` `0x005a73b0` `0x005a73e0` `0x005a78a0` `0x005aa470` `0x005ab6d0` `0x005ab7f0`
  `0x005ac6d0` `0x005aec10` `0x005b0ee0` `0x005b1d40` `0x005b1f40` `0x005b2260` `0x005b4310`
  `0x005b44a0` `0x005b4740` `0x005b4d40` `0x005b4ed0` `0x005ba080` `0x005bd450` `0x005c2510`
  `0x005c91e0` `0x005cbe30` `0x005ce180` `0x005d2220` `0x005d2240` `0x005d2960`
  (31 accepted, 1 accepted-runtime)
- **not_passed (47):** 45 "insufficient target-body coverage", plus `0x005a7580` (27/200) and
  `0x005a77a0` (52/200) invalid for the original (faults at 0x0). Each was released for a model
  tier.
- **skipped:** 0. **warnings:** 18 "spec uses a layout made for the twin" (only `0x00547134` of
  those passed).

`0x005aa470` already had an upstream source (one of two in `src/` that are not in the snapshot;
the other is `0x005b1ab0`, still todo). The run replaced it with the twin's copy, struct name
`Unknown_005a7b20` included. Upstream's source passes too (tier A, 200/200) and was restored.
**`twin_retry.py` should skip targets that already have a `src/` file.**

Ledger after steps 2 and 3: 5,699 accepted, 307 accepted-runtime, 119 deferred, 2,353 todo,
32.57% of game code bytes.

## 4. Regress from `0x0042b4b3`: partial again

The run used `--jobs 1`, batches of 200 (one process per batch), and `wineserver -p` kept
running. Claude Code stopped it for low memory during batch 4 of 25. It covered **712 of 4,815**
functions, `0x0042b563` to `0x00449410`: **692 pass, 20 fail**, and 288 of the passes rest partly
on unvaried game data. No ledger state was changed because of regress.

Totals over both sessions: **1,904 of 5,975** seeded accepts regressed; 1,861 pass, 43 fail.
`0x0040b0da` and `0x00410a65` now pass, so that leaves 41 outstanding, one of which
(`0x0040a115`) is requeued. About 4,100 accepted functions above `0x00449410` have not been
regressed on this machine.

### (a) Spec uses capture replay: 0

As before, no spec declares `replay=`.

### (b) Looks like the newer compiler: 1 probable

| Function | Gate | Evidence |
|---|---|---|
| `0x0043da95` | emu: pf original 1 vs reconstruction 0 (esi=0x20000000) | the same symptom as `0x0040a115`; not investigated |

### (c) Everything else: 19

| Reason | Count | Functions |
|---|---|---|
| insufficient target-body coverage | 14 | `0x0042cd1e` `0x0042e191` `0x0042e6fc` `0x0042ff39` `0x0043052f` `0x004307a9` `0x00430aef` `0x004346f5` `0x00435b61` `0x004362cd` `0x0043c7d2` `0x0043e253` `0x0043fc0c` `0x00442988` |
| shape tier C: extra callee `0x45ef30` | 4 | `0x00446b20` `0x00448120` `0x00449060` `0x00449400` |
| emulation exceeded 300 s wall clock | 1 | `0x004424ef` |

**The four extra-callee failures were caused by this session, not by the reconstructions.**
Each original ends with `jmp 0x45ef30`. `0x45ef30` was not a function start when `analyze` ran,
so the analyzer counted it as part of each caller, with no edge. Yesterday's `add_starts`
restore made it a start but does not add tail edges from existing callers. The shape gate now
sees the reconstruction's tail call as extra. Fix: add `tail` edges from callers to every
restored start (or re-run the analysis with the restored starts as seeds), then re-verify these
four. The other 80 restored starts may have the same gap.

## Next steps (updated)

1. Fix the missing tail edges into the 81 restored starts and re-verify the four above.
2. Finish regress: batches of 200 at `--jobs 1` still run out of memory. Try 50 per batch,
   `--cases` lower than the default, or run it on a machine with more RAM.
3. `0x004200a7`: decide how the shape audit should match base + offset folding.
4. `0x0040a115` and `0x0043da95`: find out why pf differs through `call_regs` under 19.52.
5. Make `twin_retry.py` skip targets that already have a source; verify `0x005b1ab0`'s
   upstream source.

---

# Follow-up on the Windows PC (2026-12-07, branch `windows/followup`)

Machine: Ryzen 5 2600 (6 cores), 16 GB RAM, Windows 11, native MSVC **19.44.35230** (VS 2022
Build Tools, toolset 14.44) against **19.52** under Wine on the laptop. `state/gp4re.sqlite` was
copied from the laptop. Run the tools with `.venv/Scripts/python.exe` (the system Python has no
capstone/unicorn).

**PR #3 never reached `main`.** It was merged into `linux/msvc-wine` after PR #2 had already
taken that branch into `main`, so `main` lacked the negated-immediate shape fix, the 31 twin
sources the ledger lists as accepted, and the follow-up section above. This branch merges
`origin/linux/msvc-wine` (one conflict in `gp4re/shape.py`, both helpers kept).

## 1. Setup: ok

- `doctor`: all required checks ok (MSVC via vcvars32, analysis 12,735 functions).
- `status`: 5,699 accepted, 307 accepted-runtime, 119 deferred, 2,353 todo; 32.57%. As expected.
- `verify 0x00401d80`: PASS (tier A, 200/200, 2 s).
- Two per region, all PASS: R1 `0x0043190d` `0x00437888`, R2 `0x0044c030` `0x004523d0`,
  R3 `0x0052dca3` `0x0053413f`, R5 `0x005aaed0` `0x005d9290`.

## 2. Parity-flag failures

- **Regress runs the original code of `0x00409cf2`** when `0x0040a115`'s reconstruction calls it:
  the call is `gp4::call_regs(0x00409cf2, ...)`, and the emulator has no redirection from an
  original address to the reconstructed DLL (the whole-set DLL is only used to find the function
  under test). So `0x00409cf2`'s reconstruction cannot be the cause of `0x0040a115`'s `pf`.
- `ebx`/`ecx` widened to full u32 (scratch copies `build/scratch/00409cf2/wide.cpp`,
  `build/scratch/00409c44/wide.cpp`, specs only): **both PASS**, 200/200 and 2,000/2,000.
  `0x00409cf2` covers every non-exempt block and branch; `0x00409c44` misses block `0x409cc7`
  in both its accepted and widened specs. Nothing requeued.
- `0x0040a115` (todo since the laptop requeued it) and `0x0043da95` both **PASS** a standalone
  verify here, and `0x0043da95` passes in regress too. Both fail under 19.52, so the `pf`
  difference is the compiler, not the reconstructions' logic. `0x0040a115`'s accepted source
  could be accepted again (lead decision; the ledger was not touched).

## 3. Tail edges into the restored starts

`tools/add_tail_edges.py` (new) re-explores each function whose extent covers one of the 81
starts `tools/add_starts.py` restored, with those starts known, and inserts the `tail` edges that
land on them: **53 edges into 40 starts** (backup
`state/backups/gp4re.20261207-135045.before-tail-edges.sqlite`, each edge logged as a
`tail_edge` event, a second run finds none). `add_starts.py` now does the same for new starts.
Extents are unchanged; the four callers of `0x45ef30` still end at `0x45ef37`.

The four named functions now **PASS** (tier A): `0x00446b20` `0x00448120` `0x00449060`
`0x00449400`. All 19 accepted callers that gained an edge were re-verified:

| Result | Functions |
|---|---|
| PASS (15) | the four above, `0x0044e120` `0x0044e7d0` `0x0045a760` `0x0045ad00` `0x0045d9c0` `0x005111fc` (runtime) `0x00540035` `0x005b4fa0` `0x005b5010` `0x005c3a80` `0x005d4410` |
| **newly failing** (1) | `0x0054defe`: missing callee `0x0054e011` |
| failed before, still failing (3) | `0x0053832b`: was extra `0x538421`, now also missing `0x538432`. `0x005b5530`, `0x005c2a10`: the new edge removed their extra `0x5d9290`; the missing `0x5ae990` is older and unrelated |

`0x0054defe` and `0x0053832b` both branch (`jge 0x54e011`, `jmp 0x538432`) into an error-report
block, `pushal; mov esi, <message>; call 0x0054e232; popal`, that is its own start. Their
reconstructions inline that block instead of calling the start, which rule 6 forbids; the gate
was blind to it before. Lead decision: requeue them, or rewrite them to call
`0x0054e011`/`0x00538432`. The ledger was not touched.

## 4. Shape audit: base-register accesses

`shape.original_base_refs` walks the original in address order and records `mov reg, IMM`
followed by `[reg + disp]` as `IMM -> {IMM + disp}` (the base lasts until the register or a part
of it is written; eax/ecx/edx do not survive a call). The audit then treats a reconstruction
global equal to (within FOLD of) any `IMM + disp` as matched, and counts the base `IMM` as
matched when the reconstruction names one of its derived addresses. A reconstruction that
keeps the base register is not affected. Tests: 4 new cases in `tests/test_gate_soundness.py`
(found until overwritten; folded access is not extra; base kept still passes; an unrelated far
global is still extra).

`0x004200a7`: the original's derived set includes all six laptop extras (`0x63899c` ..
`0x638b3c`). It **PASSES** here (tier A, J = 1.0), but it also passed before the change: 19.44
keeps `ebx` as a base, and only 19.52 folds the accesses. So the fix is for the laptop's
compiler and could not be confirmed end to end on this one.

## 5. `0x005b1ab0`

Upstream's source (from checkpoint `d71cbd4`, not in the snapshot, so seeded `todo`) **PASSES**:
tier A, 200/200, full coverage. Ready to accept; the ledger was not touched.

## 6. Regress: stopped by low memory after 32 of 4,145

Planned: the 4,103 accepted functions above `0x00449410` plus the 42 laptop failures still
accepted (`0x0040a115` is todo, see section 2), with `--jobs 6`, through a driver around
`verify.regress` that writes one JSON line per function (`build/regress-win/results.jsonl`).
Claude Code stopped it because the PC ran critically low on memory: only **32 results**, 22 from
the laptop list and 10 above `0x00449410`. It was not restarted. With 16 GB and 6 processes this
was not expected; memory per worker has not been measured.

- **Above `0x00449410`: 10 of 10 pass** (`0x0044a4f0` .. `0x0044d280`).
- **Laptop failures: 12 of 22 pass now**, 10 still fail. No ledger state was changed.

| Group | Functions |
|---|---|
| replay | 0 (no spec declares `replay=`) |
| compiler: passed on 19.52 vs failed on 19.44 | none |
| compiler: failed on 19.52, pass on 19.44 | `0x0040a115` `0x0043da95` (`pf`); `0x004200a7` (folded globals; the audit fix covers it on 19.52 too) |
| fixed by this branch's audit/edge changes | `0x0040b0da` (negated imm, PR #3), `0x00449060` `0x00449400` (tail edges; `0x00446b20` `0x00448120` pass a verify) |
| laptop failure now passes, not explained | `0x0041970f` (was a 300 s timeout) `0x00428481` `0x0042a354` `0x0042cd1e` `0x0042e191` `0x00430aef` `0x0043c7d2` (were coverage) |
| coverage (insufficient target-body coverage) | `0x0040ce15` `0x0040ce6e` `0x004346f5` `0x004362cd` `0x0043e253` `0x0043fc0c` (0 of 8 cases valid: original faults or times out), `0x0040dd18` (1,500/1,500 valid), `0x00435b61` (153/246 valid) |
| timeout | `0x0041df3f` (300 s wall clock again, 133/133 passed until then) |
| other | `0x0041d645`: 3 of 200 cases invalid for the original (2 faults, 1 timeout) |

The time limits are wall clock and the PC was low on memory, so the timeouts here, and the
timeout-invalid cases inside the coverage group, are no stronger evidence than the laptop's.
20 laptop failures were not reached: `0x00408478` `0x004084e4` `0x0040b0ac` `0x0040b0c3`
`0x0040dfb8` `0x0040f943` `0x00410a65` `0x00418138` `0x00422642` `0x004247fa` `0x00424d65`
`0x0042506e` `0x0042e6fc` `0x0042ff39` `0x0043052f` `0x004307a9` `0x00442988` `0x004424ef`
`0x00446b20` `0x00448120` (the last two pass a standalone verify).

## Next steps

1. Re-run regress with fewer jobs (`--jobs 2` or 3) and watch memory; the driver appends, so
   skip the addresses already in `results.jsonl`.
2. Lead: re-accept `0x0040a115` and accept `0x005b1ab0`; decide on `0x0054defe` and `0x0053832b`
   (inlined error-report blocks).
3. `0x005b5530`, `0x005c2a10`: missing callee `0x5ae990`, older than this session.
4. When 19.52 is used again, re-verify `0x004200a7` to confirm the base-register rule there.

---

# Follow-up 2 on the Windows PC (2026-12-07, branch `windows/regress-and-decisions`)

From `origin/main` at `98afb84` (PR #5 in: `shape.py` has both the negated-immediate and the
base-register helpers), with `docs/handoff` (PR #6) merged in. `doctor` ok; `status` matched
(5,699 / 307 / 119 / 2,353). MSVC 19.44 is now the reference toolchain.

## 1. Regress memory: a reference cycle, fixed

`tools/regress_batch.py` at `--jobs 1` on the first 50 accepted functions above `0x0044d280`,
RSS logged after each function:

| | worker RSS min / mean / max | parent | time | verdicts |
|---|---|---|---|---|
| before | 334 / 868 / 1,337 MB, sawtooth (+~60 MB per function, dropping at each cyclic GC) | 38 MB | 58 s | 49 pass, 1 pending |
| after `gc.collect()` per function | 85 / 89 / 100 MB, flat | 38 MB | 57 s | identical |

Cause: `emu.Machine` hands its bound methods to Unicorn as hooks, so machine and Unicorn
reference each other and each function's address space (and pristine copies) waits for the cyclic
collector. Fix in `verify._regress_one` (`finally: gc.collect()`), plus `maxtasks`/`chunksize` on
`verify.regress`. Details: `docs/HANDOFF.md`, "Regress memory".

## 2. Regress: finished above `0x00449410`

`--jobs 4`, the 20 unreached laptop failures first, then everything above `0x0044d280`: 4,063
functions in 3 h 15 min, no memory trouble (peaks noted in HANDOFF). The 80 failures were re-run
once against the analysis fixes below and a fresh whole-set build (the first run's DLL predated
the `0x0053832b` re-accept); the later result counts.

**Totals on the PC (4,144 accepted functions): 3,816 pass, 290 pass pending the in-game check,
38 fail.** 1,274 of the passes rest partly on unvaried game data. 41 of the first run's 80
failures were analysis gaps fixed in section 3.4. No ledger state was changed because of regress.

| Group | n | Functions |
|---|---|---|
| replay | 0 | no spec declares `replay=` |
| compiler | 0 confirmed | nothing passes on one compiler and fails on the other among functions run on both; `0x0053240a` (pf 1 vs 0 at eax=2) looks like `0x0040a115`'s pattern but fails on 19.44, so it is not only 19.52 |
| coverage | 14 | `0x004084e4` `0x0040ce15` `0x0040ce6e` `0x0040dd18` `0x0040f943` `0x00424d65` `0x0042e6fc` `0x004346f5` `0x00435b61` `0x004362cd` `0x0043e253` `0x0043fc0c` `0x00523060` `0x0055176b` |
| timeout (300 s wall clock) | 3 | `0x00408478` `0x0041df3f` `0x00422642` |
| other: inconclusive, invalid cases for the original | 3 | `0x0040dfb8` (5 faults) `0x00418138` (3 faults, 44 timeouts) `0x0041d645` (2 faults, 1 timeout) |
| other: emu mismatch | 2 | `0x0053240a` (pf); `0x00510bf3` (the original faults at `0x00494377` on 8 probe cases the emu skip does not explain: input domain) |
| other: shape, missing fall-through callee | 9 | `0x0051001e`->`0x510026` `0x00510028`->`0x510030` `0x00530022`->`0x530032` `0x00530162`->`0x5301d8` `0x005301e8`->`0x5301f2` (+`0x52fe95`) `0x00535239`->`0x535246` `0x005368f2`->`0x536911` `0x00540235`->`0x54025c` `0x005ab750`->`0x5ab766` (+`0x5ac770`) |
| other: shape, global Jaccard below 0.6 | 6 | `0x0051f27f` `0x00522c52` `0x00522c96` `0x00530dda` `0x005486f7` `0x005520a0` (globals the reconstruction does not name) |
| other: emu skipped, shape tier B | 1 | `0x004b4c40` (`timeBeginPeriod`; extra global `0x5f0388`) |

None of the 38 has an edge or global added or removed today. Of the 22 laptop failures re-run
earlier plus the 20 reached today, 18 still fail (the coverage, timeout and inconclusive rows
above), all in R1.

## 3. Lead decisions

Backup first: `state/backups/gp4re.20261207-145059.before-lead-decisions.sqlite` (and one per
analysis change). Each change is logged as a `lead_decision` event with its note.

1. **`0x0040a115` re-accepted** with its existing source: verify PASS (tier A, 200/200) on 19.44.
2. **`0x005b1ab0` accepted** (upstream's source): verify PASS (tier A, 200/200, full coverage).
3. **`0x0053832b` rewritten and accepted**: the failure path now tail-calls `0x00538432` through
   `gp4::call_regs` instead of inlining its report block. Tier A, 200/200 (after 3.4 removed the
   `call 0x54e232` edge it had inherited from `0x538432`'s code).
   **`0x0054defe` requeued** (todo, priority 2, note in `why`): the original reaches `0x54e011` by
   `pushfd; pushal; jge 0x54e011`, and that block ends `popal; popal; popfd; ret`, popping its
   caller's frame and return address. Through `call_regs` it would pop the runtime's own frame, so
   the rewrite cannot be done with today's runtime.
4. **`0x5ae990` in `0x005b5530` / `0x005c2a10` was an analysis gap.** Both are
   `mov ecx, IMM; jmp 0x5d9290` thunks that had absorbed restored start `0x5d9290` (`jmp 0x5ae990`)
   and kept its tail edge. Both PASS (tier T) after the fix. Fixes, all in `tools/add_tail_edges.py`:
   - stale cleanup: call/tail edges, globals and imports a caller's own body no longer reaches are
     removed (21 edges and 15 globals for the 81 earlier restores);
   - callers that absorbed a start *below* their own address (`0x0045fb00` and 8 more jump back to
     `0x45ef30`; `0x004cb820` to `0x4cadd0`): 10 more tail edges, 10 stale globals;
   - **42 more missing starts**: call targets of accepted upstream sources that are not starts here
     (`0x00512311` is used by 7 of the `0x005123xx` case handlers, `0x005019c0`'s 5,103 bytes sat
     inside `0x005019b0`, `0x0046b840`/`0x0046b8e0` inside `0x0046b480`/`0x0046b490`, ...). Missed
     yesterday because `progress/ledger.txt` has no todo rows. Added with `tools/add_starts.py`
     (which now also runs the tail-edge and stale cleanup): 57 tail edges in, 396 stale edges and
     1,352 stale globals/imports out, over 49 callers. List: `build/missing_call_targets.txt`.
   Every accepted caller each step touched was re-verified: 14 + 10 + 50, all PASS except
   `0x0054defe` (requeued above).

## 4. Names and goal

- The 61 names in `progress/symbols.txt` are restored with `work name` (6 confirmed with
  `--force`, 55 provisional), evidence "restored from checkpoint d71cbd4"; the table now matches
  the snapshot exactly.
- `race-mark0` is **not** restored: its membership came from an in-game coverage import that is
  not in the repo, and an active goal with no members makes every claim empty.

Ledger after: 5,700 accepted, 307 accepted-runtime, 119 deferred, 2,394 todo (42 new starts),
4,257 excluded; 32.31% (the new starts' bytes are still also counted in their absorbing callers'
sizes, since extents were not rewritten).

---

# Follow-up 3 on the Windows PC (2026-12-07 evening, recovered 2026-12-09, branch `desktop/m2-recovery`)

The desktop session of 2026-12-07 evening (prompt at 19:14 UTC, last action 23:03 UTC) ran out of
tokens before its step 6. Its work exists only on this PC: branch `desktop/ingame-and-wave`, never
pushed (11 commits of its own plus 2 merges of `origin/main`), an uncommitted session doc
`docs/SESSION-2026-12-07-desktop.md` (sections 1-4), 23 untracked accepted sources, and the
ledger. This section records what it did, from the repo, the ledger (read-only), the files on disk
and the session transcript. Nothing was fixed or redone for this record. "Inferred" marks what the
evidence does not show directly.

## State found (2026-12-09)

- **Git.** Current branch `desktop/ingame-and-wave`, no upstream, no stash. Commits not on any
  remote: `47e37a4` fence; `3d31bb0` coverage list; `36d043f` no excluded starts; `84c6ac6`
  `GP4RE_COVERAGE_LOG`; `5dd73f1` fault log; `b6a48f4` stack-argument adapter + `hook_bisect.py`
  / `hook_map.py`; `6ef63c9` trace + stack guarantee; `83e75ff` flight recorder; `a44cdac` adapter
  copies the arguments; `f445f0e` ecx/edx preserve; `a3b425e` answers to the laptop requests; merges
  `0b6bbf4` and `0cc2c05` of `origin/main`. `origin/main` has moved 8 commits since (PRs #14-#16:
  the optimisation-plan split, the R5 handover export, laptop types 01). Untracked:
  `docs/SESSION-2026-12-07-desktop.md` and 23 sources under `src/gp4/c/`.
- **Ledger** (`gp4re status`): accepted 5,723, accepted-runtime 307, deferred 135, excluded 4,257,
  todo 2,355; 32.345%. Against Follow-up 2's end state: +23 accepted, +16 deferred, -39 todo.
  `meta`: `fence = R5-cpp-mixed`, `active_goal = race`.
- **Goals** (`gp4re goal list`): `desk` 8,094; `race` 3,604; `race-mark0` 703; `race-mark1` 2,366;
  `race-mark2` 197; `race-mark3` 338. Active: **`race`**, not `desk`.
- **Event log since the last committed `progress/ledger.txt`** (`d71cbd4`, 2026-10-23). The log
  starts at the 2026-12-06 seed (8,206 `seed` events), so nothing older is in it. 2026-12-06: 32
  accept, 81 add_start, 1 requeue. 2026-12-07: 27 accept, 18 defer, 42 add_start, 1 requeue, 6
  lead_decision, 120 tail_edge, 1,794 stale_edge, 1 goal_create, 859 goal_remove. Of 2026-12-07's,
  this session's (after 18:00 UTC): the 859 `goal_remove`, the `goal_create` of `race`, 31
  claim/release pairs by `twin`, and 23 accept + 18 defer by workers a01-a05 (step 5). The rest
  belong to Follow-up 2.
- **Backups** (`state/backups/`), this session's: `gp4re.20261207-191516.split-baseline.sqlite`
  (the copy handed to the laptop) and `gp4re.20261207-202726.before-race-r5-removal.sqlite`. None
  before `goal create race` / `goal set race`, or before the worker wave.
- **Captures imported:** `build/captures/t1r1` (870 MB, 21:47) and `build/captures/t1r2` (381 MB,
  22:25). `runtime/GP4/captures/` is empty: the duplicate copies were removed after import.
- **`runtime/GP4/`** (gitignored): `dinput8.dll` built 21:37 (the hook with every fix above);
  `gp4hook.ini` (22:08) has all 5,747 `[hooks]` entries **off**, a `[preserve]` section, `[trace]
  ring=0`, `[snapshot] session=t1r2 first=600 every=150 max=60 heap_every=600` and 10
  `[snapshot_sites]` for t1r2. Logs kept in `runtime/GP4/testlogs/` (`gp4hook.t2-pass.log`,
  `gp4hook.t1r1.log`, `gp4hook.t1r2.log`, the bisect and crash runs). `telemetry.csv` has 9,636
  rows from t1r2 (hooks off, so the tap ran).
- **`build/regress-win/`:** nothing new. The newest files (`combined.jsonl`, `rerun.*`, 18:29) are
  Follow-up 2's.
- Other build output of this session: `build/coverage/` (raw and remapped coverage logs, the
  all-hooks ini, ring copies), `build/t1r/` and `build/t1r2/` (verify JSONs), `build/hook/`.
- C: has 8.6 GB free.

## Step by step

### 1. Baseline for the laptop, then fence: done

The split-baseline backup (19:15) exists; the owner confirmed the copy in the session. `47e37a4`
adds the fence (`gp4re/work.py` `fence_problem`, `tests/test_fence.py`); `meta fence =
R5-cpp-mixed`. Goal `desk` (R1+R2+R3, 8,094 functions) exists and was set active, but it was
replaced as active goal by `race` in step 5. `desk` has no `goal_create` event: `goal region`
does not log one (inferred from the event counts).

### 2. M2 coverage: done

Two hook bugs blocked coverage launches and were fixed (`3d31bb0`, `36d043f`; details in
`docs/SESSION-2026-12-07-desktop.md` section 2). GP4 needs a mounted CD-ROM drive to start. The
owner's second play session gave all five F9 marks; raw mark 3 was taken as the menu mark (marks
1-3 all fell within 13 s of launch), remapped into `build/coverage/race-session2.log`, and imported
with `GP4RE_COVERAGE_LOG` (`84c6ac6`). 859 R5 members were removed after the backup, one
`goal_remove` event each. Sizes after removal (functions / to do or deferred at the time):
race-mark0 703 / 166, race-mark1 2,366 / 648, race-mark2 197 / 11, race-mark3 338 / 107.

### 3. T2 in game: done

With all accepted hooks on, the game died at "Drive", at "OK" and at the fade to loading. All
three were the hook calling reconstructions differently from the original, not wrong
reconstructions: regs routines with stack arguments (`b6a48f4`), the adapter frame overlapping
its own saved state (`a44cdac`), and callers relying on ecx/edx that the original never writes
(`f445f0e`, `gp4re/preserve.py`, 465 hooks restore them). Diagnosis tools: fault log, map
lookup, hook bisection, flight recorder (`5dd73f1`, `6ef63c9`, `83e75ff`).
`testlogs/gp4hook.t2-pass.log`: "5746 hooks installed, 1 listed off ... 465 keep ecx/edx", detach
`faults=0`. The owner went through menus, Drive, OK, loading, one lap and quit. Limits:
`FUN_00531f9c` stayed off and was not retried after the fixes; telemetry recorded nothing with
hooks on, because the tap at `0x0040f960` lies inside the hooked `FUN_0040f943`. So T2 shows
"plays end to end", not numeric equality. **Gate gap** found: the emulator gate compares only
ebx/esi/edi/ebp for C conventions, not the ecx/edx that callers rely on. No states were changed.

### 4. Captures for T1r: done, but settled only 4 functions

`t1r1` (hooks off, 3-lap race, 9,972 steps, 910 step snapshots plus one site per function) and
`t1r2` (heap capture on, 9,636 steps) were recorded and imported. Both logs show handled faults
in the hook's own snapshot writer (eip `0x66897620`, in the DLL; 21 and 165 lines matching
"fault") and a clean detach. `gp4re verify --replay` (records nothing):
- t1r1: `0x0041d645`, `0x0042e6fc`, `0x004346f5` pass 20/20 and `0x00418138` 18/20 (2 invalid);
  all four were failing before.
- t1r1+t1r2 on the 11 left: none promoted, **no replay mismatched**. `0x004362cd` is invalid on
  all 940 replays (most of them unmapped reads around `0x0df7xxxx` at eip `0x0050d02a`, one large
  heap block the snapshots miss); `0x00435b61` passes 45 of 954, the rest invalid the same way;
  `0x0055176b` is invalid on all 23 (unmapped reads, 2 `GetAsyncKeyState`); `0x0040f943` passes
  21 of 23 (2 timeouts) and stays coverage-inconclusive; the 7 once-per-session functions have 2
  captures each, not enough for body coverage.
- Not captured: `0x0040dd18` (no direct call site); `0x00424d65` (its site did not run).
No ledger states changed: these functions were already accepted.

### 5. Smoke-test wave: done, but not as specified, and with ledger changes

`race-mark0` had only 6 head-band (48 bytes or less) functions, so the session created goal
`race` = race-mark0..3 minus R5 (3,604 functions; `goal_create` event, note "head-band trial
needs 40 functions; race-mark0 has 6") and **set it active instead of `race-mark0` or `desk`**.
The user was told of neither change: the session ran out before its report. `tools/twin_retry.py
--try` first: 31 claimed (31 claim/release events by `twin`, attempts recorded), 0 accepted, 19
skipped. Then 4 workers (a01, a02 on Haiku with CAP=3; a03, a04 on Sonnet with CAP=5), each with
N=10, plus a Sonnet refill a05 (N=6, COUNT=3):

| Worker | Model | Handled | Accepted | Deferred | Tokens |
|---|---|---|---|---|---|
| a01 | Haiku | 12 | 8 | 4 | 87,918 |
| a02 | Haiku | 10 | 3 | 7 | 97,251 |
| a03 | Sonnet | 10 | 9 | 1 | 77,828 |
| a04 | Sonnet | 4 | 2 | 2 | 56,843 |
| a05 | Sonnet | 3 | 1 | 2 | 47,836 |
| **Haiku** | | 22 | 11 (50%) | 11 | 185,169: **~16,800 per accept** |
| **Sonnet** | | 17 | 12 (71%) | 5 | 182,507: **~15,200 per accept** |

Token counts are the sub-agent totals from the task notifications. Not 20 + 20: a04 stopped
after one claim of 4, and a05 claimed 3 of its 6 (why a04 stopped is not in the record). The event
log matches the reports, and the 23 accepted sources are the 23 untracked files. Accepted:
`0x0045ef00` `0x00450e90` `0x00464b00` `0x004aa8f0` `0x004ad3a0` `0x004c9540` `0x004ca2a0`
`0x004cacf0` `0x004cb980` `0x004ccdc0` `0x004d3d60` `0x004d87e0` `0x004ddbe0` `0x004fcee0`
`0x004fcf00` `0x004fcf20` `0x004fcf40` `0x004fcf60` `0x004fcf80` `0x004fcfa0` `0x004fcfc0`
`0x004fcfe0` `0x00502e90`. Deferred (16): `0x0045ee80` `0x00477950` `0x00495ee0` `0x004f9790`
`0x004fcec0` `0x004ffc30` `0x00503070` `0x00509c80` `0x00509ee0` `0x0050b5f7` `0x0050b633`
`0x0050f83d` `0x0050f853` `0x00513be7` `0x0051f849` `0x0052d897`. Most deferrals need a lead
layout. `0x004fcec0` and `0x004ffc30` share a runtime limit (their cdecl callee reads entry eax,
which `cdecl_` cannot pass); `0x00513be7` tail-calls `0x531f9c`, the dispatcher kept off in T2.

For the lead to check: a01 deferred `0x004fcee0` and `0x004fcf00` (its reconstruction returned
`0x005b4b00`, different from the original, because callee `0x5b4bd0` falls into excluded
`0x5b4bd6`) and accepted both two minutes later; a03 flagged `0x00502e90` as passing on unvaried
game data. **Not done:** `work sweep`, the 1-in-20 audit, a backup before the wave (no evidence
of any of the three in the transcript or `state/backups/`).

### 6. Report: partly done

- **Done.** `docs/laptop/REQUESTS.md` answered in `a3b425e` ("Desktop answers"), after merging
  laptop PRs #10-#13 (`0cc2c05`). Five changes: f32 value sets and negative hex in specs; spec
  parse errors no longer use up an attempt; the scratch guard refuses to overwrite an existing
  `vN.cpp`; a coverage exemption for `0x005bb130`; tests in `tests/test_spec_valuesets.py`; the
  full suite passed. Left open: flags/ecx that depend on the stack address (owner's decision),
  two DirectX/sound object models (not built), R5 fall-through into excluded starts (laptop's).
- **Partly done.** `docs/SESSION-2026-12-07-desktop.md` has sections 1-4 but no t1r2 result, wave
  or requests section, and it is uncommitted.
- **Not done.** `docs/HANDOFF.md` is unchanged on the branch (no commit touches it). Nothing was
  pushed and there is no PR.

## Left open by this record

1. Push `desktop/ingame-and-wave` (rebased or merged onto today's `main`), with the session doc
   and the 23 sources, then open its PR.
2. Update `docs/HANDOFF.md`: the emu gate gap (ecx/edx for C conventions, regs stack arguments),
   `FUN_00531f9c` untested, the telemetry tap inside a hooked function, the CD-drive requirement,
   capture settings and heap gaps.
3. Decide whether `race` stays the active goal, then run the sweep and audit for the wave's 23
   accepts (`0x004fcee0`, `0x004fcf00`, `0x00502e90` first).
4. Reconcile the ledger with the laptop's R5 handover export on `main` (`e608d41`) before the next
   database copy.
