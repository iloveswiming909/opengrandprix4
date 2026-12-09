# Handoff (2026-12-10, phase 1 finished)

Read this first, then `AGENTS.md`, `docs/WORKLOAD.md` and `docs/SESSION-2026-12-06-linux.md`.

## State

Branch `desktop/phase1-finish` (PR into `main`; phase 1 merged as PR #29). **Single ledger on the desktop** (2026-12-09, after phase 1): accepted 5,913, accepted-runtime
317, deferred 140, excluded 4,295, todo 2,198 (2026-12-10); 32.1% of game code bytes (the denominator grew with
the absorbed and newly added code). Ghidra 12.2 runs on the portable JDK 25 in `toolchain/`
(12.2 refuses JDK 21); every todo function's packet has its pseudocode. R5 is in it: the laptop's
L0 export (`docs/laptop/r5-ledger.jsonl`, 255 rows) was imported with `tools/import_ledger_jsonl.py`
(251 rows changed, 5 new starts, 0 skipped; one `ledger_import` event each), and its 201 accepts
give the same verdicts on MSVC 19.44 as on 19.52. The R5 fence is cleared (`meta fence` empty; the
mechanism and `tests/test_fence.py` stay). Active goal **`race`** = race-mark0..3, R5 back in it
(4,463 functions; the 859 removed members re-added from their `goal_remove` events with
`tools/goal_restore.py`). 69 names (6 confirmed). Everything accepted is verified on behaviour
(T1, some T2). Byte matching is not a goal (owner decision, 2026-12-08).

**MSVC 19.44 on the Windows PC is the reference toolchain.**

| Date | PR | What landed |
|---|---|---|
| 12-10 | phase 1 finish | 27 shape failures fixed; added-start keep rule fixed (24 undone); the laptop's 1,953 proposed actions reviewed (869 applied, 29 of them reverted) in `docs/boundaries/proposed-actions-review.tsv`; 17 boundary deferrals requeued |
| 12-09 | phase 1 | Ghidra 12.2 as second source (function list + pseudocode in packets); three-source start reconciliation, every disagreement ruled (`docs/boundaries/`); 65 starts added, 14 second entries re-included, 48 false starts absorbed, 23 data rows (13 inline strings); `fix_switches` above 0x513000; fingerprint covers interior starts; export unfrozen; read-only ledger for read commands |
| 12-09 | phase 0 | fence cleared, R5 goals restored, laptop R5 ledger imported and regressed; worker core (8 KB) + `prompts/modules/`; `cand.cpp` archived by `work try`; per-function dependency fingerprint and `regress --changed`; Haiku and T3 placeholders removed |
| 12-09 | #19 | the stranded 2026-12-07 desktop session: in-game T2 hook fixes, t1r1/t1r2 captures, smoke-test wave (23 accepts), laptop request answers |
| 12-07 | this | regress memory fix; resumable `tools/regress_batch.py`; regress of everything above `0x00449410`; 42 missing starts and the absorbed-code cleanup; lead decisions; names |
| 12-07 | #6 | this file |
| 12-07 | #5 | Windows PC set up (MSVC 19.44); `tools/add_tail_edges.py`; shape audit counts base-register accesses; the parity-flag failures are MSVC 19.52 |
| 12-07 | #4 | `tools/twin_retry.py` never replaces an existing source |
| 12-07 | #3 | shape audit counts negated add/sub immediates; `work requeue` takes accepted rows; twin run accepted 32 with no model tokens |
| 12-06 | #2 | msvc-wine toolchain on Linux; `tools/seed_ledger.py` rebuilt the ledger from `progress/ledger.txt`; 81 missing starts restored |
| 12-06 | #1 | `docs/WORKLOAD.md`, `tools/twin_retry.py`, tiered lead playbook |

## Machines

| Machine | Role | Toolchain | Limits |
|---|---|---|---|
| Windows PC: Ryzen 5 2600, 16 GB, Windows 11 | main; Claude Code via `claude remote-control` | native MSVC 19.44 (VS 2022 Build Tools); run tools with `.venv\Scripts\python.exe` (psutil installed there) | regress `--jobs 4` measured fine (below) |
| Linux Mint laptop, 4 GB | backup | MSVC 19.52 under Wine (msvc-wine, `~/opt/msvc`) | `--jobs 1`, batches of 50 at most |

`state/gp4re.sqlite` is not in git. The PC holds the current copy; copy it when switching
machines (with its `-wal`/`-shm` files, Claude Code closed). Backups of every change today are in
`state/backups/`.

## Regress memory

`emu.Machine` registers its own bound methods as Unicorn hooks, so the machine and its Unicorn
instance reference each other and each function's machine (every mapped region plus its
pristine copies) was freed only by Python's cyclic collector. A regress worker swung between
334 and 1,337 MB (mean 868) over 50 functions at `--jobs 1`; six of them ran the PC out of memory.
`verify._regress_one` now calls `gc.collect()` after each function: the same 50 functions stay
at 85-100 MB (mean 89), with identical verdicts and time (57 s vs 58 s). `verify.regress` also
takes `maxtasks` (maxtasksperchild) as a fallback. In the full run at `--jobs 4` workers sat at
100-350 MB; peak working sets were 0.4-1.3 GB, and one function in R3 near `0x5378xx`-`0x5384xx`
peaked a worker at 4.3 GB (not pinned down). Total stayed under ~6 GB, so 4 jobs is safe; 5 would
be too if that function is isolated first.

Use `tools/regress_batch.py` (ordered, resumable, one JSON line per function in
`build/regress-win/results.jsonl`, `--rss` for a memory log).

## Regress status

Every accepted function has now been regressed once: below `0x00449410` on the laptop (19.52),
the rest on the PC (19.44; 4,144 functions, 3:15 h at `--jobs 4`). On the PC, after re-running
failures against today's analysis fixes: 3,816 pass, 290 pass pending the in-game check,
**38 fail** (`build/regress-win/combined.jsonl`; groups in the session doc, section "Follow-up 2").
No ledger state was changed because of regress.

## Behavioural work, in order (before any workers)

0. Done 2026-12-10: the 27 phase 1 shape failures all pass again (14 re-accepted with tail calls,
   13 fixed by undoing starts a rule bug had kept). Owner decisions still pending: the nightly
   Ghidra re-export + full regress as a scheduled task, and Function ID databases for
   VC6/zlib/libpng/D3DX8 (phase 1 section 7). Stack-dependent PF/AF/`ecx` deferrals wait for C6
   (caller liveness, phase 4): decided, no per-spec exemption.
1. The 38 regress failures: 14 coverage, 3 timeouts (the 300 s limit is wall clock), 3 inconclusive
   with invalid cases, 2 emu mismatches (`0x0053240a`: `pf` like `0x0040a115`, but on 19.44), 15
   shape tier C not caused by today's edits (single missing fall-through callees such as
   `0x0051001e` -> `0x510026`, and low global Jaccard in R3), 1 skipped emu with tier B.
2. `0x0054defe` (requeued): needs a runtime primitive that pushes the caller's frame (flags +
   pushal image) and jumps, because `0x54e011` pops its caller's frame; or a lead ruling that it
   is a shared epilogue.
3. Done 2026-12-09 (phase 1): starts reconciled from three sources (ledger, Ghidra, the laptop's
   scan) by `tools/reconcile_starts.py`; every disagreement has a ruling in
   `docs/boundaries/rulings.tsv`, the applied ones are in `docs/boundaries/applied.tsv`. Rerun:
   `reconcile_starts.py`, `boundary_rulings.py`, `apply_rulings.py` until nothing is left to apply,
   then `apply_rulings.py --history`. Upstream's 201 extra excluded starts are kept in
   `progress/ledger-upstream-d71cbd4.txt`.
4. Done 2026-12-07/09: M2 was re-run on the desktop (`race-mark0..3`), and the active goal is
   `race`, their union, 4,463 functions with R5 back in it.
5. Done 2026-12-09: export unfrozen; upstream's snapshot kept as `progress/ledger-upstream-d71cbd4.txt`.
6. Done 2026-12-09: both tables are sound `call [eax]` handler tables jumped over in code;
   `fix_switches.py` applied with `--lo 0x513000` only. Below that, the two menu-interpreter
   switches (`0x511810`, `0x512240`) have case bodies shared by accepted-runtime case-label
   functions; excluding them stretched those functions over the whole switch, so they stay as the
   shared-tail rulings left them (a later `--closure` run would add 21 more starts there).
7. Ask upstream for its ledger's replay records (`best` field) and `build/captures/`.
8. Done 2026-12-07: the Haiku trial ran (`docs/SESSION-2026-12-07-desktop.md`, section 5), and
   with the laptop's trial it ruled Haiku out. The next wave is Sonnet/Opus per `docs/WORKLOAD.md`,
   only when the owner says so.

## Two machines: desktop computes, laptop judges (from 2026-12-08)

`docs/OPTIMISATION-PLAN.md` (owner's plan, 2026-12-08) replaces the R5 region fence of
2026-12-07. The desktop holds the single ledger and does every build, try, regress, in-game step
and worker wave, in every region including R5. The laptop runs no workers; it writes proposals
(shared types in `include/gp4/types/proposed/`, names in `docs/names/`, boundary evidence in
`docs/t3/`, audits in `docs/types/`) from `docs/LAPTOP-TASKS.md`, by pull request.

- The desktop answers laptop requests only in the `## Desktop answers` section at the end of
  `docs/laptop/REQUESTS.md`, and writes nothing above that heading (owner ruling 2026-12-09).
- The desktop never edits the laptop's paths (`include/gp4/types/proposed/`, `docs/names/`,
  `docs/types/`, `docs/laptop/`, `docs/t3/`, `tools/t3/`, `tools/laptop_*.py`,
  `docs/LAPTOP-TASKS.md`). It adopts proposals by copying or importing them into its own paths at
  a checkpoint.
- R5 came home on 2026-12-09: `docs/laptop/r5-ledger.jsonl` (task L0) was imported into the single
  ledger, and its 201 accepts were regressed on 19.44 with no verdict different
  (`build/regress-win/r5-laptop.jsonl`).
- `docs/laptop/REQUESTS.md` lists what the laptop needs from shared code.
- `gp4re export` is unfrozen (2026-12-09, phase 1). `gp4re asm|xref|find|status` open the ledger
  read-only, so the laptop's reads never change its copy.

**Goal (owner decision, 2026-12-08):** behaviourally exact, readable source that builds a
standalone GP4 with a modern compiler. Byte matching (T3) is dropped. Behaviour is proven per
function in the emulator (T1, T1r) and for the whole game by the M3 telemetry race (same AI race on
the original and the rebuild). Accepted sources keep their `// FUNCTION:` annotations, so a
matching pass stays possible later, but nobody plans for it.

## Road to the finished goal

The phases are in `docs/OPTIMISATION-PLAN.md` ("Roadmap"): plumbing and the single ledger (0),
function boundaries (1), verification on captured game states (2), class-by-class shared types
and names at accept time (3), caller-liveness outputs and the M3 whole-game check (4), the
standalone build linking every `src/gp4/**` file with extracted data tables (5), and the
readability pass over older accepts (6). Each phase ends with its acceptance check, a checkpoint
PR and tokens per accept in the session note.

## Known gaps (recorded 2026-12-09, not fixed yet)

1. **The emu gate does not compare ecx/edx for C conventions.** It checks only ebx/esi/edi/ebp,
   but some callers rely on ecx/edx the original never writes (`0x0044d8b8` sets ecx once and
   calls `0x44d290` twice). In game, `gp4re/preserve.py` proves per function which of ecx/edx no
   reachable instruction writes and the hook restores them after the reconstruction (465 hooks,
   `[preserve]` in `gp4hook.ini`). The emulator does not check this. The fix is the plan's
   caller-liveness work (phase 4, C6): compare what some caller reads.
2. **`FUN_00531f9c` has not been tried in game since the adapter fixes.** It was switched off as
   a suspect for the "OK" crash, which turned out to be the adapter bug; every other accepted hook
   ran (T2 with 5,746 of 5,747 hooks). Its caller `0x00513be7` is deferred on it.
3. **The telemetry tap at `0x0040f960` sits inside the hooked `FUN_0040f943`** (Sim_Tick). With
   hooks on, the reconstruction runs instead and the tap never fires, so telemetry records nothing.
   This blocks M3 (the hooks-off vs hooks-on telemetry race) until the tap moves, e.g. to the
   call site of `0x0040f943` or into the hook's own wrapper.
4. **GP4 needs a mounted CD drive.** Any drive of type CD-ROM: `0x004d17c0` looks for
   `sound\PC\tk1.st1` on drives D: onward; without one the game says it "needs to be run from a
   CD drive" and exits. Every in-game step (coverage, T2, captures, M3) needs it.
5. **Capture settings and the heap the snapshots miss.** t1r1: `[snapshot] first=3 every=200
   max=20 heap=1` plus one `[snapshot_sites]` site per function (870 MB). t1r2: `session=t1r2
   first=600 every=150 max=60 heap_every=600`, 10 sites (381 MB). Both left handled faults in the
   hook's own snapshot writer (eip `0x66897620`). Replays still go invalid on unmapped reads near
   `0x0df7xxxx` (eip `0x0050d02a`): one large heap block is not in the snapshots (`0x004362cd`
   invalid on all 940 replays; `0x00435b61` 45 of 954 valid). Next capture: heap regions on the
   step snapshots (`heap_every=` lower, `max` lowered for size) and `heap=` = `max` on the sites.
   Once-per-session functions need captures across several sessions.

## Never

Start `/gp4-lead` before the owner says so; change ledger states because of regress; push to
`main` (branches and PRs only); write inside `Grand-Prix-4/`.
