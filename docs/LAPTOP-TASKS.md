# Laptop tasks (handoff for the laptop's chat and Claude Code session)

Written 2026-12-07. This file is the laptop side's brief. A separate chat writes the prompts for
the laptop's Claude Code session from it; the desktop side is prompted elsewhere and owns
`docs/HANDOFF.md`. From now on the laptop side owns this file and keeps it up to date.

## Why two machines

To decompile two unrelated parts of GP4.exe at once. The two sides must never wait on each
other: the laptop owns its own region and its own files, and when it needs something that only
shared code could provide, it records the need and moves on (see "When you need shared code").
Conflicts that still happen are reconciled later by the owner, not designed around now.

## What the laptop owns

1. **Region R5 (`R5-cpp-mixed`, `0x005a4000`-`0x005da800`)**: GP4's own C++ for audio, menus,
   Bink video and front-end glue. Mostly C track, mostly small `thiscall` methods, little or no
   dependence on the simulation. About 720 functions still to do and an unknown share of
   untriaged library code (upstream found ~2,488 untriaged functions across R5 and R6). Upstream
   had accepted 562 here (12.1% of the region's code).
2. **T3 groundwork that needs no shared code**: read-only studies of GP4.exe for a future
   byte-matching (matching) decompilation, written as new files only (task L5).

The desktop owns everything else: R1 (simulation core), R2 (renderer), R3 (legacy game logic),
every in-game step (T2, captures, coverage), the gates and the rest of `gp4re/`, and the
committed snapshots in `progress/`.

## File ownership (the fence)

| The laptop may write | The laptop never writes |
|---|---|
| `src/gp4/{c,asm}/005a/`..`005d/` files for addresses in R5, only through `work accept` | `gp4re/` (gates, emulator, analysis, CLI) |
| new files in `specs/layouts/` for R5 data only | existing files in `specs/`, `include/gp4/*.h`, `src/gp4/runtime/` |
| new files in `include/gp4/types/` for R5 classes only | `prompts/`, `.claude/`, `config/`, `AGENTS.md` |
| new tools: `tools/laptop_*.py`, `tools/t3/` | existing files in `tools/` (use them, do not edit them) |
| `docs/laptop/`, `docs/t3/`, this file | `progress/`, `README.md`, `docs/HANDOFF.md`, `docs/WORKLOAD.md`, `docs/SESSION-*.md` |

- Never run `gp4re export` (it rewrites `progress/`, which the desktop owns).
- Names: record R5 names with evidence in the local ledger (`work name ... --evidence`) and in
  `docs/laptop/names-r5.txt` (one line: address, name, evidence). Do not edit
  `progress/symbols.txt`.
- Exclusions, requeues, goals and analysis repairs are ledger-local, so they are allowed, but
  only for R5 addresses.
- Git: branches named `checkpoint/laptop-<topic>-<nn>` (the repo's settings allow pushes to
  `checkpoint/*`), pull requests into `main`, never push to `main`, never force-push. Pull `main`
  before starting a branch; a pull is never a reason to wait for the desktop.

## When you need shared code

If an R5 function needs a gate fix, a new runtime primitive, an edit to a shared header or
layout, or a callee outside R5 to be reconstructed first: do not make the change and do not wait.

1. Defer the function: `python -m gp4re work defer <addr> "<blocker>" --needs "<what>"`.
2. Add a line to `docs/laptop/REQUESTS.md`: date, address, what is needed, evidence.
3. Carry on with other R5 work.

The desktop side may read `REQUESTS.md` and act on it; a later laptop session can then
requeue the deferral. Nothing on the laptop depends on that happening.

## Machine and setup

Linux Mint 22.3, 4 cores, 3.7 GB RAM, MSVC 19.52 under Wine (msvc-wine, `~/opt/msvc`), Python
venv at `~/opengrandprix4/.venv`. One worker at a time; regress at `--jobs 1`, batches of 50 at
most; keep `wineserver -p` running; zram swap on (`swapon --show` lists `/dev/zram0`). The
desktop's MSVC 19.44 is the project's reference compiler; a function that passes here but fails
on 19.44 (or the reverse) is a compiler difference to note, not a reason to hold back.

**Baseline (once, at the start of the split).** Copy the desktop's `state/gp4re.sqlite` (with its
`-wal`/`-shm` files, Claude Code closed on both machines) to the laptop's `state/`, after backing
up the laptop's own copy. It carries the desktop's analysis fixes (42 restored starts, tail edges,
absorbed-code cleanup) and names. After this one copy the two ledgers are never synced again;
each records only its own side's work, and the owner reconciles them later.

## Tasks, in order

**L0. Check the baseline.** `doctor`, `status`, `verify 0x00401d80`, then verify 5 accepted R5
functions. Create the fence goal and set it:

    python -m gp4re goal region r5 R5-cpp-mixed
    python -m gp4re goal set r5

Every `work claim` on the laptop must stay inside this goal (or pass `--region R5-cpp-mixed`).

**L1. Triage R5.** Before any reconstruction, classify R5's untriaged functions: library or
compiler code (CRT, D3DX, zlib, libpng, dxerr, Bink import thunks, compiler helpers) is
excluded, not reconstructed (AGENTS.md rule 9). Cheapest tier: Haiku, or the existing
classifiers. Record counts in the session notes.

**L2. Twins in R5.** `python tools/twin_retry.py` (dry run), then `--try` with `--addr` for R5
candidates only, never a full run (it would claim outside R5).

**L3. R5 waves.** The lead playbook (`/gp4-lead`, `prompts/lead.md`) with goal `r5` and at most 1
worker at a time (2 if memory allows; measure first). Model tiers and token rules as in
`docs/WORKLOAD.md`: Haiku for 48 bytes or less (trial: compare its tokens per accept against
Sonnet on 20 functions each), Sonnet for 49 to 400 bytes, Opus above 400 bytes and for
escalations. Commit accepts at each checkpoint on a `checkpoint/laptop-r5-<nn>` branch and open a
pull request.

**L4. R5 layouts and names.** Between waves, write the layouts the most-requested R5 deferrals
need (new files only, `prompts/layout.md`), requeue those functions, and record names with
evidence (`docs/laptop/names-r5.txt`). Class names from RTTI or strings in R5 are the main lead.

**L5. T3 groundwork (read-only, new files only).** Useful while a long wave runs or when R5 work
is blocked; needs no VC6:

- An object-boundary map of `.text`: alignment, padding, string-pool and import-thunk changes
  that mark where one compiled object ends and the next begins (`tools/t3/objects.py`,
  `docs/t3/objects.md`). The region fingerprints in `docs/STRATEGY.md` are the starting point.
- Which Rich-header tool built which part: VC6 C++ builds 8047, 8168, 8569, 8966; VC6 SP5 +
  Processor Pack 9044 (193 objects); MASM 6.13 (39), 6.14 (1). Evidence: prologue/epilogue
  idioms, `/G6`-style scheduling, Processor Pack instructions, padding bytes.
- Whether the ~3,000 asm-track functions (R1 and much of R3) came from MASM objects or inline
  `__asm` in C files (only 39 MASM objects exist). Read-only: report evidence, change nothing in
  R1 or R3.

If the owner supplies licensed VC6 (SP5 + Processor Pack) and MASM 6.13 in `toolchain/msvc6`:
find R5's compiler flags by compiling small accepted R5 functions until their bytes match, and
prototype a byte-comparison tool in `tools/t3/` (not in `gp4re/`).

## Reporting

- One file per session: `docs/laptop/SESSION-<date>.md` (what ran, counts, accepts, deferrals
  with reasons, open questions), in the branch's pull request.
- Keep this file's task list current: tick what is done, add what was found.
- Shared limit: both machines' Claude Code sessions draw on the owner's same Claude plan usage
  limits. Prefer the cheap tiers and the twin script, and say in the session notes roughly what
  each wave cost.

## Never

Claim, accept, exclude or name outside R5; edit the files in the right-hand column above; run
`gp4re export`; push to `main` or force-push; write inside `Grand-Prix-4/`; wait on the desktop.

## Status (laptop, updated 2026-12-07, after session 2)

- [x] **L0** baseline on the desktop ledger; goal `r5` set.
- [x] **L1** triage: R5 todo is all game code; 3 compiler thunks excluded, no library code found.
- [x] **L2** twins: 1 of 17 R5 candidates accepted; the rest needed fitting specs (workers have
  since accepted several).
- [~] **L3** waves: 200 accepted over two sessions (33 + 167). R5 is now 808 accepted, 35
  deferred, 507 todo.
  - The head band (48 bytes or less) is done; 6 hard cases remain.
  - The 49-100 band is under way: 38 of 44 accepted, 78 left.
  - Still to do: 101-400 bytes (328) and over 400 bytes (95, Opus).
  - Sonnet only (owner decision), 2 workers (about 1 GB stays free), about 10K worker tokens per
    accept.
  - Workers read `docs/laptop/worker-notes.md` after `prompts/worker.md`.
- [~] **L4** 7 R5 layouts in `specs/layouts/`, 8 names in `docs/laptop/names-r5.txt`, 3 missing
  starts registered (0x5da790, 0x5b6bd0, 0x5b7920). Next layouts: the font manager 0x00b2ec28,
  the resource cache 0x00b2e5b0, the voice manager (vtable 0x5f9c4c).
- [~] **L5** object-boundary map v2 (vtable spans, `tools/t3/boundaries.py`) and tool attribution
  (`docs/t3/attribution.md`: R1/R3 are MASM or naked asm, not inline `__asm`). Open: counting
  the MASM objects in R1/R3.

Found:
- 16 R5 functions have an extent cut short at a start the seed excluded; they wait on the
  desktop (`docs/laptop/REQUESTS.md`).
- 6 more wait on oracle or COM changes (stack-dependent flags and `ecx`, `IKsPropertySet`,
  vertex-buffer length, one coverage exemption).
- The guard hook blocks the layout author from `specs/layouts/`; the lead installs its drafts.

Session notes: `docs/laptop/SESSION-2026-12-07.md`, `docs/laptop/SESSION-2026-12-07-2.md`.
