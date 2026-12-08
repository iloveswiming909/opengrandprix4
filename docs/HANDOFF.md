# Handoff (2026-12-07, evening)

Read this first, then `AGENTS.md`, `docs/WORKLOAD.md` and `docs/SESSION-2026-12-06-linux.md`.

## State

Branch `windows/regress-and-decisions` (PR into `main`). Ledger: 5,700 accepted, 307
accepted-runtime, 119 deferred, 2,394 to do; 32.31% of game code bytes on this fork's analysis
(12,777 functions; the 42 starts added today raised the denominator, see below). The 61 names are
back (6 confirmed, 55 provisional). No active goal (see "Behavioural work"). Everything accepted
is verified on behaviour (T1, some T2). Nothing is byte-matched (T3).

**MSVC 19.44 on the Windows PC is the reference toolchain.**

| Date | PR | What landed |
|---|---|---|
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

1. The 38 regress failures: 14 coverage, 3 timeouts (the 300 s limit is wall clock), 3 inconclusive
   with invalid cases, 2 emu mismatches (`0x0053240a`: `pf` like `0x0040a115`, but on 19.44), 15
   shape tier C not caused by today's edits (single missing fall-through callees such as
   `0x0051001e` -> `0x510026`, and low global Jaccard in R3), 1 skipped emu with tier B.
2. `0x0054defe` (requeued): needs a runtime primitive that pushes the caller's frame (flags +
   pushal image) and jumps, because `0x54e011` pops its caller's frame; or a lead ruling that it
   is a shared epilogue.
3. **Starts upstream had that are still missing.** `progress/ledger.txt` lists no todo rows, so
   both restores worked from accepted/deferred/excluded only. Today's 42 came from call targets in
   accepted sources. Ask upstream for its function list, or export starts into the snapshot.
4. The active goal `race-mark0` cannot be restored: its members came from an in-game coverage
   import (milestone M2) that is not in the repo, and setting a goal with no members makes every
   `work claim` return nothing. Re-run M2 (`GP4RE_COVERAGE=1 ... runtime coverage-import race`)
   or ask upstream for its `goals` table.
5. Do not run `gp4re export` blindly: `progress/ledger.txt` still holds upstream's snapshot, and an
   export from this analysis would drop its 201 excluded rows for starts this fork lacks (the
   only local record of them). Export only after the missing starts are settled.
6. Check the self-referencing tables (`0x546838`, `0x54d7ac`) before applying `tools/fix_switches.py`.
7. Ask upstream for its ledger's replay records (`best` field) and `build/captures/`.
8. First wave per `docs/WORKLOAD.md`: Haiku trial (40) against Sonnet (40), 4 workers on the PC.

## Two machines: desktop computes, laptop judges (from 2026-12-08)

`docs/OPTIMISATION-PLAN.md` (owner's plan, 2026-12-08) replaces the R5 region fence of
2026-12-07. The desktop holds the single ledger and does every build, try, regress, in-game step
and worker wave, in every region including R5. The laptop runs no workers; it writes proposals
(shared types in `include/gp4/types/proposed/`, names in `docs/names/`, boundary evidence in
`docs/t3/`, audits in `docs/types/`) from `docs/LAPTOP-TASKS.md`, by pull request.

- The desktop never edits the laptop's paths (`include/gp4/types/proposed/`, `docs/names/`,
  `docs/types/`, `docs/laptop/`, `docs/t3/`, `tools/t3/`, `tools/laptop_*.py`,
  `docs/LAPTOP-TASKS.md`). It adopts proposals by copying or importing them into its own paths at
  a checkpoint.
- R5 comes home: the laptop's last ledger state arrives as `docs/laptop/r5-ledger.jsonl` (task
  L0). Import it if present; otherwise rebuild R5 from `src/`. Laptop accepts were verified only
  on MSVC 19.52, so regress them on 19.44 before trusting them.
- `docs/laptop/REQUESTS.md` lists what the laptop needs from shared code.
- `gp4re export` is unfrozen once R5 is in the single ledger and the missing-starts question in
  "Behavioural work" item 5 is settled.

**Pending owner decision:** the plan drops byte matching (T3) from the goal. Until the owner
confirms, leave the T3 sections of `AGENTS.md`, `docs/STRATEGY.md` and this file as they are.

## Road to a matching decompilation (T3)

1. Target: per-function byte matches first, then a whole-exe relink. No relocations, so every
   absolute address must match exactly.
2. Toolchains (Rich header, `docs/STRATEGY.md`): VC6 C++ builds 8047, 8168, 8569, 8966; VC6 SP5 +
   Processor Pack build 9044 (193 objects); MASM 6.13 (39) and 6.14 (1); pre-release VC7 build
   9178 (85, probably D3DX, excluded). Expect more than one VC6 service pack; map objects to
   builds. The owner supplies licensed copies into `toolchain/msvc6` (`config/project.toml`).
3. Flags: compile 5-10 small accepted C functions from R5/R2 with candidate options (`/O2` or
   `/Ox`, `/G5` or `/G6`, `/Oy`, `/Gs`) until bytes match; record per region.
4. Byte gate: `gp4re match <addr>` - compile with VC6, take the function's bytes from the COFF
   object, resolve calls and absolute references against GP4.exe, report % match; runs after
   the emu gate, which stays as regression check. Sources already carry reccmp-style
   `// FUNCTION: GP4 0x...` annotations, so reccmp (github.com/isledecomp/reccmp) may be adapted.
5. Matching workers: new protocol starting from the accepted behavioural source (statement
   order, types, temporaries); cheap model tiers plus a random-permutation script for the last
   few instructions.
6. Asm track (R1 core, much of R3): register-level C++ cannot byte-match. Only 39 MASM objects
   exist for ~3,000 asm-track functions, so many may be inline `__asm` in VC6 C files. Settle
   which before choosing MASM files or inline asm.
7. Files and link order: recover object boundaries (region fingerprints, padding, string
   pools), assign functions to source files, link with linker 6.0 in the original order.
8. Data: `GP4_GLOBAL(addr)` globals become real definitions at their original addresses in
   `.data`/`.rdata` (overlaps the definition of done's extracted data tables).

Owner decisions pending: per-function matching only or full relink; obtaining licensed VC6
(with Processor Pack) and MASM 6.13.

## Never

Start `/gp4-lead` before the owner says so; change ledger states because of regress; push to
`main` (branches and PRs only); write inside `Grand-Prix-4/`.
