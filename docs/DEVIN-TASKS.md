# Devin tasks (the desktop's second session)

Written 2026-12-17 (owner request). The Devin session runs on the Windows PC beside the Claude lead. It has
its own plan budget, separate from the Claude plan the desktop lead and the laptop share, so it takes the
work that costs the most tokens per result: engineering between checkpoints (lane A) and the functions over
512 bytes (lane B). It never takes the lead's authority: one ledger, one lead.

Session start: read `docs/STATE.md` in the main checkout (read only), this file, `AGENTS.md`. Nothing else.

## Two places

| Place | Used for | Rules |
|---|---|---|
| Worktree `..\ogp4-devin` (a `git worktree` of this repo) | every tracked file Devin edits (lane A, its notes) | branches `devin/<topic>-<nn>` from `origin/main`; merge `origin/main` before the pull request; never push `main`, never force-push |
| Main checkout `opengrandprix4` | lane B workers only | no edit to any tracked file, no git command that changes state; only `build/scratch/` and the worker commands of `gp4re work` |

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

- Lane A main session: **Fusion** (frontier lead + SWE sidekick).
- Lane B main session: plain **`swe`**, not Fusion. Run it as its own session (or switch with `/model`) so
  its context stays short: it only launches workers and reads one JSON line each.
- Workers launch as `gp4-worker` / `gp4-worker-big` background subagents, never the built-in
  `subagent_general`, which inherits the main session's model.

## Lane A: engineering (worktree, pull requests)

The lead merges Devin's pull requests **only at a checkpoint**: `gp4re/`, `config/`, `include/gp4/`, `specs/`
and the hooks are frozen for the length of a wave (`tools/wave_freeze.py`), and a pull request that lands in
the main checkout mid-wave breaks the freeze. Each item ships with a test, as the checkpoint sub-agents did.

| Item | Work | Done when |
|---|---|---|
| D0 | Fence for Devin workers: port `tools/hooks/guard.py` to a Devin `PreToolUse` hook (`.devin/hooks.v1.json`; tool names `exec`, `write`, `edit`), applied to workers only, not to this session's own worktree edits | a background `gp4-worker` is shown blocked on a write outside `build/scratch/` and on a lead-only command. Until then lane B runs at most 2 workers and `git status` of the main checkout is read after each one returns |
| D1 | Test and adopt the laptop's models as they arrive (first: `docs/laptop/models/directsound-lock.md`, PR #72) | stub or COM model plus test; the blocked functions listed for the lead to requeue |
| D2 | "Next checkpoint" lists of the desktop session notes, and every blocker that three or more deferrals share (AGENTS.md rule 10): gate fixes, stubs, COM models, layouts | one pull request per checkpoint, the lead's list answered line by line |
| D3 | Adoption prep for the laptop's proposed headers: `check_types`, the adopted copy, regenerated layouts | pull request with `check_types` PASS; ledger-writing steps left to the lead |
| D4 | Phase 6: a tool that applies `docs/types/phase6-substitutions.tsv` (1,310 rows, 143 files; the laptop showed every patched object compiles identical) to a candidate per file | tool plus test; the lead rules how the re-accepts enter the ledger, then the batch runs with no model tokens |
| D5 | Phase 5, the standalone build (`docs/OPTIMISATION-PLAN.md` roadmap, `docs/LIFT_DESIGN.md`): link every `src/gp4/**` file by symbol, extract the data tables | runs whenever D1-D4 are empty; it touches nothing a wave reads |
| D6 | Devin token accounting: cost per accept per band, in the plan's own unit | a line per lane B batch in the session note |

## Lane B: workers on the shared ledger (main checkout)

Claims are atomic and leased (`gp4re/work.py`), so two pools can claim at once. The lanes are disjoint by
size, so they also never compete for a function:

| Pool | Claims | Never |
|---|---|---|
| Claude waves (lead) | `--max-size 512` (head, small, mid bands), twins, cluster waves up to 512 | `--min-size 513` |
| Devin | `--min-size 513 --callees-done --capture-first` (big lane); `--addr <ADDR>` only for addresses the lead lists for Devin | anything of 512 bytes or less without that list |

- Profiles: `.devin/agents/gp4-worker.md` (`model: swe`) runs both the big lane's first pass
  (`--min-size 513 --callees-done --capture-first`, `N=1 COUNT=1 CAP=4`) and the lead's listed `--addr`
  retries of 512 bytes or less (`CAP=8`). `.devin/agents/gp4-worker-big.md` (`model: opus`) is the frontier
  escalation for a big function that deferred at cap 4: `--addr <ADDR>`, `N=1 COUNT=1 CAP=10`
  (`work claim --addr` claims `deferred` rows directly, so no lead `requeue` is needed). Both read the
  protocol core in `.claude/agents/gp4-worker.md`, so the two pools follow one frozen text. Launch as
  background subagents with the lead's prompt line:
  `Follow your gp4-worker protocol. ID=<id> FILTERS=<filters> N=<n> COUNT=<count> CAP=<cap>`.
- IDs: `dv001`, `dv002`, ... never reused, never a wave letter of the lead's.
- Goal: the active goal first (no `--goal`); `--goal ''` only when the active goal has no big function with
  its callees done.
- The gates decide, as for every worker. A worker that ends without a summary: its claim's lease runs out
  after 2 h, or the lead defers it at the sweep.
- Model ladder: cheap first, frontier only on failure. A big function starts on `gp4-worker` (`swe`,
  `N=1 COUNT=1 CAP=4`); only a deferral at that cap moves it to one `gp4-worker-big` (`opus`, `--addr <ADDR>`
  `N=1 COUNT=1 CAP=10`). Pilot: 5 big functions through `swe` -> `opus` and 5 through `swe` -> `gpt`; also
  check whether the `swe` first pass beats straight-to-frontier on cost per accept (D6), drop it if it does
  not, keep whichever frontier family is cheaper, and re-measure every 30 accepts. A function that failed
  its cap on one frontier family gets one retry on the other before it is deferred for a layout or model.

## Machine budget (Ryzen 5 2600, 16 GB)

A try compiles and emulates; under load the emu gate's 300 s wall turns passes into INCONCLUSIVE.

| Situation | Devin workers |
|---|---|
| A Claude wave is running | at most 2, and only with 4 GB or more free |
| The Claude session is at its usage limit or closed | up to 4, with 3 GB or more free |
| `state/INGAME` exists (the owner is at the PC for an in-game step, or the lead is merging at a checkpoint; the lead or the owner creates and removes it) | none; check before every launch and every 10 minutes; running ones finish their try and stop |
| 02:45 to the end of the nightly (`build/nightly/`, started 03:00, about 4.75 h at 4 jobs) | none |
| `state/STOP` exists | none |

Lane A never needs the budget beyond its own unit tests; a regress or a build of the whole set is the
lead's or the nightly's.

## Notes and accounting

One note per session in the worktree, `docs/devin/SESSION-<date>[-n].md`: lane A items with their tests, lane B
ids with accepts and defers (from each worker's JSON line), cost per accept (D6), "For the lead" (requeues,
names, rulings wanted), "Next" (at most five lines). The lead reads only "For the lead".

## Never

Edit a tracked file in the main checkout; run a lead-only command; open a pull request that mixes lane A
items of two checkpoints; claim 512 bytes or less without the lead's list; run workers during an in-game
step or the nightly; write inside `Grand-Prix-4/`; push to `main` or force-push; commit third-party code,
data, exes or original bytes.
