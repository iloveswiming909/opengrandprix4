# Session 2026-12-07 (desktop, Windows PC): split, M2 coverage, T2 in game, T1r captures

Branch `desktop/ingame-and-wave`. Machine: the Windows PC (MSVC 19.44). This session ran under the
R5 fence of 2026-12-07 (the laptop owned R5). The 2026-12-08 split (`docs/OPTIMISATION-PLAN.md`,
`docs/HANDOFF.md` "Two machines: desktop computes, laptop judges") supersedes it: the desktop holds
the single ledger and every region, R5 included. The fence is undone in the phase 0 PR.

## 1. Split baseline and fence

- `state/gp4re.sqlite` (+ `-wal`/`-shm`) was copied to the laptop with every process holding it
  closed; the owner confirmed the copy before anything below changed the ledger.
- `meta 'fence' = R5-cpp-mixed` (`gp4re goal fence`): claim (also `--addr`), accept, commit, name
  and exclude refuse anything in a fenced region (`gp4re/work.py` `fence_problem`,
  `tests/test_fence.py`).
- Goal `desk` = R1-asm-core + R2-cpp-renderer + R3-c-legacy, set active: 8,094 functions, none in
  R5 (to do then: R1 2, R2 1,232, R3 431).

## 2. M2 coverage (the owner played)

GP4 needs a CD drive mounted (any drive of type CD-ROM; `0x004d17c0` looks for
`sound\PC\tk1.st1` on drives D: onward). Without one it shows "needs to be run from a CD drive"
and exits.

Two hook bugs stopped coverage launches; both fixed:

1. `coverage_funcs.txt` mixed `; 0x... not armed: <reason>` notes longer than the hook's 64-byte
   `fgets` buffer: 32 fragments parsed as addresses (0xa, 0xca, ...), and reading them in DllMain
   killed the process (0xC0000409) on every launch. The notes moved to `coverage_unarmed.txt`; the
   hook arms only whole lines that start with `0x` inside GP4's `.text`.
2. Excluded starts were armed: `0x00504753`, an excluded `data-ptr` start inside a byte table, made
   the game read an INT3 byte as data ~10 s in (0xC0000005). Found by bisecting the 8,480-address
   list (21 launches). Coverage now arms only todo/deferred/accepted rows (7,493).

The owner's second session gave all five F9 marks (the first froze while unbound keys were
pressed; set aside, it adds 86 functions). Raw marks 1-3 all came within 13 s of launch, so raw
mark 3 was used as the menu mark and 4/5 as session start / green light; the remapped log is
`build/coverage/race-session2.log` (`GP4RE_COVERAGE_LOG` points `coverage-import` at it).
After removing 859 R5 members (backup `state/backups/gp4re.20261207-202726.before-race-r5-removal.sqlite`,
one `goal_remove` event each):

| Goal | Phase | Functions | To do / deferred |
|---|---|---|---|
| race-mark0 | launch to menu | 703 | 166 |
| race-mark1 | menu to session loaded | 2,366 | 648 |
| race-mark2 | session loaded to green light | 197 | 11 |
| race-mark3 | racing | 338 | 107 |

## 3. T2: every accepted reconstruction in game

With all 5,747 accepted hooks on, the game died at "Drive", then at "OK", then at the fade to the
loading screen. None of the three was a wrong reconstruction: each was the hook calling
reconstructions differently from how the original is called, in ways the emulator gate cannot
see. Fixed in the hook, in order:

1. **Regs routines with stack arguments** (15 accepted, spec `arg0..` / `pop=N`). The regs thunk
   called every reconstruction as `impl(Regs*)` with a plain `ret`: `arg0` read the adapter's own
   frame (the saved eax) and the caller's stack was never popped. `FUN_005b4650` passed a junk
   index to `FUN_005b6d20`, which faulted on a null slot of the table at `0x00b3d52c` (crash A);
   with 005b4650 off, its caller returned into its own argument `0x12d0`. New `regs_adapter_args`.
2. **The first `regs_adapter_args` let the reconstruction's frame grow over the adapter's Regs
   block and saved return address** (it called from just above them, to keep the arguments in
   place): the chain under `FUN_005b6d20` (`005c9c20` -> `005cbb60` -> ... -> `005cb9c0`) died
   without any handler running. The adapter now copies the argument dwords below its frame and
   writes them back after the call. `tests/native/test_adapter.cpp` covers a `ret 8` routine with a
   2 KB frame (the earlier adapter crashes on it) and a `pop=0` routine writing its argument slot.
3. **ecx reused across calls.** The original at `0x0044d8b8` sets ecx once and calls `0x44d290`
   twice; the original never writes ecx, the reconstruction (`__fastcall`) may, so the second call
   got `this = 0x1c`. The emulator gate compares only ebx/esi/edi/ebp for C conventions.
   `gp4re/preserve.py` proves per original which of ecx/edx no reachable instruction writes (no
   call, indirect jump or exit from the extent; `tests/test_preserve.py`); `runtime install`
   lists them in `[preserve]`, and the hook restores them after the reconstruction (465 hooks).
   **Gate gap:** the emulator should check this too (see HANDOFF).

Diagnosis tools added on the way: a fault log (first 20 faults, registers, raw stack words; the
exiting thread's stack at detach; the previous launch's log kept as `gp4hook.prev.log`),
`build/hook/dinput8.map` + `tools/hook_map.py`, `tools/hook_bisect.py` (halving the hooks a
coverage run saw before a mark; 7 runs found crash A's pair), the first 64 stack-argument hook
calls in the log, and a flight recorder (`[trace] ring=1`: the last 4,096 hook entries in a file
mapping that survives a killed process; `tools/hook_ring.py`). The flight recorder found crashes
2 and 3 in one run each.

**Result:** 5,746 hooks on (`FUN_00531f9c` off, see below): menus, Drive, OK, loading, a lap,
quit; 0 faults, clean detach. The owner drove on a keyboard and could not judge physics.
Limits: the telemetry tap `0x0040f960` lies inside `FUN_0040f943`, which runs as a
reconstruction with hooks on, so telemetry recorded no rows; T2 here shows "plays end to end",
not numeric equality. `FUN_00531f9c` (an asm dispatcher whose handlers see a different stack
under `call_regs`) was switched off as a suspect for the "OK" crash, which turned out to be the
same adapter bug; it has not been retried since the fixes.

## 4. T1r captures

Session `t1r1` (hooks off, so the original game logic was recorded): a 3-lap race, 9,972 sim
steps, 910 step snapshots + one `[snapshot_sites]` call site per regress coverage/inconclusive
function (`first=3 every=200 max=20 heap=1`). 870 MB, imported to `build/captures/t1r1` (not
committed). The hook logged one handled first-chance fault in its own snapshot writer (a heap
page read); the run went on to a clean detach.

Not captured: `0x0040dd18` (no direct call site), `0x00424d65` and `0x00435b61` (their sites
did not run). `gp4re verify <addr> --replay t1r1` (no ledger change) on the 14 captured:

| Result | Functions |
|---|---|
| pass (was failing) | `0x0041d645` (20/20 replays), `0x0042e6fc` (20/20), `0x004346f5` (20/20), `0x00418138` (18/20, 2 invalid) |
| replays all pass, still inconclusive (body coverage) | `0x004084e4` `0x0040ce15` `0x0040ce6e` `0x0040dfb8` `0x0043e253` `0x0043fc0c` `0x00523060` (each runs once per session: 1 capture); `0x0040f943` (19/20, 1 timeout) |
| replays invalid (heap not captured) | `0x0055176b` (0/20: unmapped reads, 2 `GetAsyncKeyState`), `0x004362cd` (0/910: unmapped heap reads at `0x0050d02a`) |

**No replay mismatched.** Next capture: heap regions on the step snapshots (`[snapshot]
heap_every=`, e.g. 30 with `max` lowered for size) and `heap=` = `max` on the sites; the
once-per-session functions need captures across several sessions (or session restarts).
The ledger was not changed by any of this (verify records nothing; these functions are
already accepted).

### t1r2 (heap capture on)

Session `t1r2` (hooks off, `[snapshot] session=t1r2 first=600 every=150 max=60 heap_every=600`,
10 `[snapshot_sites]`): 9,636 sim steps, 381 MB, imported to `build/captures/t1r2` (not committed);
`runtime/GP4/telemetry.csv` holds its 9,636 telemetry rows (hooks off, so the tap ran). Both the
t1r1 and t1r2 logs show handled faults in the hook's own snapshot writer (eip `0x66897620`, in the
DLL; 21 and 165 lines matching "fault"), each followed by a clean detach.

`gp4re verify --replay` with t1r1 and t1r2 on the 11 functions still open after t1r1: none promoted,
and **no replay mismatched**.

| Function | Replays | Why not settled |
|---|---|---|
| `0x004362cd` | invalid on all 940 | mostly unmapped reads around `0x0df7xxxx` at eip `0x0050d02a`: one large heap block the snapshots miss |
| `0x00435b61` | 45 of 954 pass | the rest invalid, the same heap block |
| `0x0055176b` | invalid on all 23 | unmapped reads, 2 `GetAsyncKeyState` |
| `0x0040f943` | 21 of 23 pass (2 timeouts) | still coverage-inconclusive |
| 7 once-per-session functions | 2 captures each | not enough for body coverage |

Not captured: `0x0040dd18` (no direct call site), `0x00424d65` (its site did not run). No ledger
state changed: all of these were already accepted.

## 5. Smoke-test wave

`race-mark0` had only 6 head-band functions (48 bytes or less), so the session created goal `race`
= race-mark0..3 minus R5 (3,604 functions; `goal_create` event, note "head-band trial needs 40
functions; race-mark0 has 6") and set it active in place of `race-mark0` or `desk`. Neither change
was reported to the owner at the time (the session ran out of tokens before its report; recovered
in `docs/SESSION-2026-12-06-linux.md`, Follow-up 3). No backup was taken before the wave.

`tools/twin_retry.py --try` first: 31 claimed, 0 accepted, 19 skipped. Then 4 workers (a01, a02 on
Haiku, CAP=3; a03, a04 on Sonnet, CAP=5), N=10 each, and a Sonnet refill a05 (N=6, COUNT=3):

| Worker | Model | Handled | Accepted | Deferred | Tokens |
|---|---|---|---|---|---|
| a01 | Haiku | 12 | 8 | 4 | 87,918 |
| a02 | Haiku | 10 | 3 | 7 | 97,251 |
| a03 | Sonnet | 10 | 9 | 1 | 77,828 |
| a04 | Sonnet | 4 | 2 | 2 | 56,843 |
| a05 | Sonnet | 3 | 1 | 2 | 47,836 |
| **Haiku** | | 22 | 11 (50%) | 11 | 185,169: **~16,800 per accept** |
| **Sonnet** | | 17 | 12 (71%) | 5 | 182,507: **~15,200 per accept** |

Token counts are the sub-agent totals from the task notifications. Not 20 + 20: a04 stopped after
one claim of 4 (the record does not say why) and a05 claimed 3 of its 6. Haiku accepted less often
and cost more per accept than Sonnet.

Accepted (23, the untracked sources committed with this doc): `0x0045ef00` `0x00450e90`
`0x00464b00` `0x004aa8f0` `0x004ad3a0` `0x004c9540` `0x004ca2a0` `0x004cacf0` `0x004cb980`
`0x004ccdc0` `0x004d3d60` `0x004d87e0` `0x004ddbe0` `0x004fcee0` `0x004fcf00` `0x004fcf20`
`0x004fcf40` `0x004fcf60` `0x004fcf80` `0x004fcfa0` `0x004fcfc0` `0x004fcfe0` `0x00502e90`.

Deferred (16): `0x0045ee80` `0x00477950` `0x00495ee0` `0x004f9790` `0x004fcec0` `0x004ffc30`
`0x00503070` `0x00509c80` `0x00509ee0` `0x0050b5f7` `0x0050b633` `0x0050f83d` `0x0050f853`
`0x00513be7` `0x0051f849` `0x0052d897`. Most need a lead layout. `0x004fcec0` and `0x004ffc30`
share a runtime limit (their cdecl callee reads entry eax, which `cdecl_` cannot pass);
`0x00513be7` tail-calls `0x531f9c`, the dispatcher kept off in T2.

For the lead: a01 deferred `0x004fcee0` and `0x004fcf00` (its reconstruction returned
`0x005b4b00`, not the original's value, because callee `0x5b4bd0` falls into excluded `0x5b4bd6`)
and accepted both two minutes later; a03 flagged `0x00502e90` as passing on unvaried game data.
`work sweep` and the 1-in-20 audit were not run in this session (done in the phase 0 PR).

## 6. Laptop requests

Answered in `a3b425e` after merging laptop PRs #10-#13; the answers are the "Desktop answers"
section at the end of `docs/laptop/REQUESTS.md` (laptop lines untouched).

- Done: `f32{...}`/`f64{...}` value sets and two's-complement hex in signed sets
  (`tests/test_spec_valuesets.py`).
- Done: a failed `spec` gate no longer uses up an attempt.
- Done: `tools/hooks/guard.py` refuses a Write over an existing `build/scratch/<addr>/vN.cpp`.
- Done: coverage exemption for `0x005bb130` (block `0x5bb159`, branch `0x5bb14e:taken`).
- Open: stack-dependent PF/AF and `ecx` (owner's call; phase 4 caller liveness is the plan's fix),
  the `IKsPropertySet` and `IDirect3DVertexBuffer8` COM models, and R5 fall-through into excluded
  starts (now phase 1 boundary work, since R5 is the desktop's again).

## 7. State at the end (as recovered on 2026-12-09)

Ledger: accepted 5,723, accepted-runtime 307, deferred 135, excluded 4,257, todo 2,355; 32.345% of
game code bytes. `meta fence = R5-cpp-mixed`, active goal `race`. Backups this session:
`state/backups/gp4re.20261207-191516.split-baseline.sqlite` and
`state/backups/gp4re.20261207-202726.before-race-r5-removal.sqlite`.
