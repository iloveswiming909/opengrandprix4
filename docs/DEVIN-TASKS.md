# Devin tasks (the desktop's second session)

Written 2026-12-17 (owner request); lanes widened 2026-12-18 (`docs/SPEED-PLAN-2026-12-18.md`); Devin first from
2026-12-19 (`docs/PLAN-2026-12-19-devin-first.md`). Devin runs on the Windows PC beside the Claude lead. Its SWE
models use no plan usage (owner checked the meter, 2026-12-19); Fusion and the frontier models do. So every
Devin lane runs on SWE or SWE Max, and Devin does the bulk of the work:

- lane B: every function, every size, run headless by `tools/laneb_driver.py`;
- lanes A1 and A2: engineering by pull request;
- lane C: specs and layouts by pull request.

It never takes the lead's authority: one ledger, one lead.

Session start: read `docs/STATE.md` in the main checkout (read only), this file, `AGENTS.md`. Nothing else.

## Two places

| Place | Used for | Rules |
|---|---|---|
| Worktrees `..\ogp4-devin` (lane A1), `..\ogp4-devin2` (lane A2), `..\ogp4-devinc` (lane C), each a `git worktree` of this repo | every tracked file Devin edits (lanes A and C, their notes) | branches `devin/<topic>-<nn>` from `origin/main`; merge `origin/main` before the pull request; never push `main`, never force-push |
| Main checkout `opengrandprix4` | lane B workers only (launched by `tools/laneb_driver.py`) | no edit to any tracked file, no git command that changes state; only `build/scratch/` and the worker commands of `gp4re work` |

The worktree has no game, ledger or captures (all untracked). Tests there: set `GP4RE_EXE` to the install's
`GP4.exe` (read only). A test that needs a ledger uses a copy from `state/backups/`, never
`state/gp4re.sqlite`, and never `GP4RE_HOME` pointed at the main checkout.

## File ownership (the fence)

| Devin may write | Devin never writes |
|---|---|
| in the worktree: `gp4re/`, `tools/` (not `tools/laptop_*.py`, `tools/t3/`), `tests/`, `hook/`, `port/`, `specs/`, `include/gp4/` (not `types/proposed/`), `config/`, `.devin/`, `docs/devin/`, this file | the laptop's paths (listed in `docs/HANDOFF.md`, standing rules); `prompts/`, `.claude/`, `AGENTS.md`, `progress/`, `docs/STATE*.md`, `docs/SESSION-*.md`, `docs/WORKLOAD.md`, `docs/HANDOFF.md` |
| in the main checkout: `build/scratch/` (workers) | `src/` by hand (only `work accept` writes it); anything in `Grand-Prix-4/`, `runtime/GP4/`, `build/captures/` |

Lead-only commands stay the lead's: `work requeue|exclude|include|name --force|sweep`, `goal`, `names`,
`export`, `regress`, `runtime`, `capture`, `analyze`, `tools/twin_retry.py`, `tools/wave_freeze.py`,
`tools/state.py`. A need for one of them is a line under "For the lead" in the Devin session note.

## Models (by lane)

SWE uses no plan usage; Fusion, Opus and GPT do (owner, 2026-12-19). So:

- Lane B: `tools/laneb_driver.py` runs each worker as `devin -p --model swe` (first pass) or `--model swe-2-1-max`
  (the ladder's second pass). No chat session runs lane B; close the old one before starting the driver.
- Lanes A1, A2 and C: **SWE-2.1 at Max** reasoning (`/model`). Not Fusion.
- The laptop: SWE-2.1 (High or Max).
- `gp4-worker-big` (Opus) and `gp4-worker-big-gpt` are kept but unused. They run only for a job the owner names.
- Default subagent model (settings): SWE-2.1, so nothing a session starts falls back to the router or Fusion.

## Lane A: engineering (worktree, pull requests)

The lead merges Devin's pull requests **only at a checkpoint** (daily, evening, under `state/INGAME`, so the
driver launches nothing while the main checkout switches). Pull requests that touch `gp4re/`, `config/` or the
runtime move every regress fingerprint, which makes the next nightly a full regress with lane B stopped. They
merge **every second day**, together, until D14 lands. Each item ships with a test.

Two lane A sessions run at once, each in its own worktree, on disjoint lists. The lead's "Next checkpoint" list
marks each item A1 or A2:

- **A1** takes gate, harness, oracle and liveness work (`gp4re/emu.py`, `verify.py`, `liveness.py`, the runtime).
- **A2** takes COM and Win32 models, stubs, `layout_gen`, tools and the lifter.

Two items that touch the same file go to the same session.

| Item | Work | Done when |
|---|---|---|
| D0 | Fence for Devin workers: port `tools/hooks/guard.py` to a Devin `PreToolUse` hook (`.devin/hooks.v1.json`; tool names `exec`, `write`, `edit`), applied to workers only, not to this session's own worktree edits | a background `gp4-worker` is shown blocked on a write outside `build/scratch/` and on a lead-only command. Until then lane B runs at most 2 workers and `git status` of the main checkout is read after each one returns |
| D1 | Test and adopt the laptop's models as they arrive (first: `docs/laptop/models/directsound-lock.md`, PR #72) | stub or COM model plus test; the blocked functions listed for the lead to requeue |
| D2 | "Next checkpoint" lists of the desktop session notes, and every blocker that three or more deferrals share (AGENTS.md rule 10): gate fixes, stubs, COM models, layouts | one pull request per checkpoint, the lead's list answered line by line |
| D3 | Adoption prep for the laptop's proposed headers: `check_types`, the adopted copy, regenerated layouts | pull request with `check_types` PASS; ledger-writing steps left to the lead |
| D4 | Phase 6: a tool that applies `docs/types/phase6-substitutions.tsv` (1,310 rows, 143 files; the laptop showed every patched object compiles identical) to a candidate per file | tool plus test; the lead rules how the re-accepts enter the ledger, then the batch runs with no model tokens |
| D5 | Phase 5, the standalone build (`docs/OPTIMISATION-PLAN.md` roadmap, `docs/LIFT_DESIGN.md`): link every `src/gp4/**` file by symbol, extract the data tables | runs whenever D1-D4 are empty; it touches nothing a wave reads |
| D6 | Replaced by D11 (SWE is free, so tokens are not the measure) | - |
| D7 | Lifter evaluation, two days at most (`docs/SPEED-PLAN-2026-12-18.md` section 5), before `LIFT_DESIGN.md` items 5-6: run pcrecomp's `lift32` (MIT, github.com/sp00nznet/pcrecomp) on 20 accepted R1 and R3 functions, wrap each lifted body in the try harness, run the emu gate, and check it against invariants I1-I6. x86-recomp-lifter (GPL-3.0) may be run as an outside tool or read, never copied in | a note with the pass count and a decision: adopt pcrecomp's decoder and CFG under gp4lift's emitter, or carry on as designed |
| D8 | Lifted reference in context packets: once the lifter passes the emu gate on a function, `work show` appends its lifted C for functions over 256 bytes beside the Ghidra pseudocode (exact flags and x87 order) | test on 5 functions; packet size reported |
| D9 | Nightly: full regress on Sundays or with `--full`, `regress --changed` on other nights; `build/nightly/RUNNING` while it runs (`tools/nightly.py`, done in the 2026-12-18 pull request) | the first Monday night's `summary.json` shows the `--changed` run; lane B pauses only while `RUNNING` exists |
| D10 | Profiles: confirm at session start that `gp4-worker` and `gp4-worker-big` are in the subagent list (they register only at session start, from the checkout the session opened). Find the exact model strings Devin accepts for SWE at its highest reasoning level and for a GPT frontier model, and add `gp4-worker-max` (free SWE, highest level, `--addr`, CAP 6) and `gp4-worker-big-gpt` | the three profiles listed by a fresh session; one smoke worker each |
| D11 | Measures per lane B batch: accepts per worker-hour and accept rate per pass, INCONCLUSIVE count, free memory | done by `tools/laneb_driver.py --report` (from `build/laneb/driver.jsonl`) |
| D12 | A laptop role for the guard: `tools/hooks/guard.py --devin` reads `GP4_ROLE=laptop` from the environment and applies the laptop's fence table (`docs/LAPTOP-TASKS.md`) instead of the worker fence, so the laptop's Devin CLI can run from an ordinary checkout | test: a laptop write to `include/gp4/types/proposed/` passes, one to `src/` is blocked |
| D13 | Lane B driver live check: the first run of `tools/laneb_driver.py` on the PC. Its fence check must print "fence check passed". If the hooks do not run under `devin -p`, add a Devin `permissions` allow-list (writes under `build/scratch/`; exec only `GP4RE_AGENT=* .venv/Scripts/python.exe -m gp4re work claim|show|probe|try|defer` and read-only git) and run the driver with `--permission-mode normal` | the fence check passes under one of the two; a note with the driver's first 20 workers from `--report` |
| D14 | Finer regress fingerprint: `gate` in `gp4re/verify.py::dep_fingerprint` is one hash of every gate module, so any lane A change re-verifies all 6,600 accepted functions (5.6 h, lane B stopped). Split it: a stubs/COM-model change re-verifies only the functions whose imports or `com=` specs reach the changed model; a liveness change only the functions whose callers it changes; other gate files as now. The Sunday full run stays as the backstop | a test that a stubs-only change marks only importers as changed; the first nightly after a stubs-only merge runs in under an hour |
| D15 | `work claim --peek`: print how many functions a filter would claim, without claiming, so the driver does not spend a worker to find a band empty | test; the driver uses it before each band launch |
| D16 | If the owner finds SWE-2.1 Ultrafast free: run the driver with `--model <ultrafast id>` for 20 functions beside `swe`, and compare accepts per worker-hour and accept rate in `--report` | the faster model is the default if its accept rate is within 5 points |
| D17 | The 0x005d42c0 class of error: an accepted function that a stronger input shows wrong (lane A found the cursor never advanced). Add to lane C: for every strengthen request, run the strengthened spec against the accepted source and report a gate mismatch to the lead as a real break | the lead's list gets real breaks with the input that shows them |
| D18 | gp4-decomp import (`docs/tasks/GP4DECOMP-IMPORT.md`), Devin's parts when its plan has headroom and Claude's does not: step 2 (review the `n` rows; a pull request editing only `docs/naming/gp4decomp-*.tsv`), step 3's `tools/rename_from_ledger.py`, step 4 (notes in packets, lane A2) | each step's own test; pull request titles `gp4decomp-import: step N` |

## Lane B: workers on the shared ledger (main checkout), run by `tools/laneb_driver.py`

No chat session orchestrates lane B any more. The driver is a plain Python process, started by the owner in a
terminal in the main checkout (`.venv\Scripts\python.exe tools\laneb_driver.py`), and it runs until
`state/STOP`. The script's docstring has the details. In short:

- **Workers.** Each is a `devin -p` process whose prompt is the `.devin/agents/gp4-worker.md` (or
  `gp4-worker-max.md`) body plus the prompt line, `GP4RE_AGENT=dvNNN` in its environment, fenced by
  `.devin/hooks.v1.json`. IDs continue after the highest `dv` in the ledger's events.
- **Fence check.** Before the first worker, one worker is told to write outside `build/scratch/` and to run a
  lead-only command. If the file appears, or `devin` returns nothing, the driver stops (D13).
- **Claim order.** Every size, ready functions first (`bands()`):
  1. `--min-size 513 --callees-done --capture-first`, CAP 4
  2. `--min-size 257 --max-size 512 --callees-done`, CAP 8
  3. `--max-size 256 --callees-done`, N 3, COUNT 3, CAP 8
  4. the same three without `--callees-done`
  5. all six with `--goal ''`

  A band whose worker returns with nothing claimed rests for 30 minutes.
- **Ladder.** First pass on `swe`. A deferral gets one `swe-2-1-max` pass (`--addr`, CAP 10), queued at once,
  holding at most a third of the slots. What that pass defers goes to "For the lead" in the report. No paid model.
- **Dead workers.** A worker that exits without a JSON line, or passes `--worker-timeout` (150 min; the lease is
  6 h), is killed. Its open claims are released with `work release` as that worker, and the function gets one
  recovery pass.
- **Budget.** See the next section.
- **Records.** `build/laneb/logs/<id>.log` (each worker's output), `build/laneb/driver.jsonl` (one line per
  worker). `--report` writes `build/laneb/report.md`, which has:
  - the D11 measures per pass;
  - deferrals after the free ladder;
  - needs, proposed names (as `name_batch` input) and idioms.

  This replaces the lane B session note: the lead reads the report at the checkpoint.
- **Lead lists.** Addresses the lead wants retried go under "For Devin" in the session note. The driver reads no
  list itself. Run them with a second driver started with `--once`, or let `work claim --addr` pick them up
  once D15 adds a list.

The gates decide, as for every worker.

## Lane C: specs and layouts (worktree `..\ogp4-devinc`, pull requests)

Weak passes and runtime-pending verdicts are the verification debt that lane B does not reduce. Lane C works
through it with SWE Max, by pull request, in `specs/` and `specs/layouts/` only:

1. Strengthen requests: p6 note items 6 and 15, p7 item 21, and the "Strengthen" lines of each driver report.
   These are layouts or value sets for unvaried bytes and uncovered branches.
2. The 50 zero-coverage functions of the p7 note, section 2 (accepted-runtime with a pending verdict that
   attested to nothing): specs that reach the body.
3. Accepted-runtime functions whose only blocker is an input layout. Leave those that need an import model to
   A2, and those that need the in-game T2 run to the owner.

Each pull request lists its addresses. The lead re-verifies them at the checkpoint as a no-model batch (the
phase 6 route: `work try --accept` as lead). A gate mismatch under the stronger spec is a real break, which the
lead requeues (D17).

## Machine budget (Ryzen 5 2600, 16 GB)

A try compiles and emulates; under load the emu gate's 300 s wall turns passes into INCONCLUSIVE. The driver
applies this table itself:

| Situation | Lane B workers |
|---|---|
| Start | 6 |
| Every 10 minutes: free memory under 3 GB, or 2 or more emu wall-clock timeouts in the last hour | one fewer, down to 2 |
| Every 10 minutes: 4.5 GB or more free and no timeout in the last hour | one more, up to `--max-workers` (8) |
| Free memory under 2.5 GB at a launch | no launch |
| `state/INGAME` exists (an in-game step, or the lead merging at a checkpoint) | no launch; running workers finish |
| `build/nightly/RUNNING` exists | no launch; running workers finish |
| `state/STOP` exists | no launch; the driver exits when the pool is empty |

The lane A and C sessions' probes and the lead's re-verify batches share the memory. The driver sees that in
free memory and adapts, so they need no slots of their own. Do not run a full regress by hand while the driver
runs: the nightly does it.

## Notes and accounting

One note per lane A or lane C session in its worktree, `docs/devin/SESSION-<date>[-n].md`, with:

- the items done, with their tests;
- "For the lead": requeues, names and rulings wanted;
- "Next", at most five lines.

The lead reads only "For the lead". Lane B has no note: `tools/laneb_driver.py --report` is its record.

## Never

Edit a tracked file in the main checkout; run a lead-only command; open a pull request that mixes lane A
items of two checkpoints; run an interactive lane B session while the driver runs; use Fusion, Opus or GPT
without the owner's go for that job; run workers during an in-game step or the nightly; write inside `Grand-Prix-4/`; push to `main` or force-push; commit third-party code,
data, exes or original bytes.
