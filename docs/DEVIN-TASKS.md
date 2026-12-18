# Devin tasks (the desktop's second session)

Written 2026-12-17 (owner request); lanes widened 2026-12-18 (`docs/SPEED-PLAN-2026-12-18.md`). The Devin
session runs on the Windows PC beside the Claude lead. It has its own plan, separate from the Claude plan the
desktop lead shares, and Devin's own SWE models are free in Devin Desktop and Devin CLI on the Pro, Max and
Teams plans. So it takes the work that costs the most per result: engineering between checkpoints (lane A) and
every function over 256 bytes (lane B), 85% of the code still to do. A SWE worker's only cost is a slot on the
PC, so lane B runs whenever the machine budget below allows. It never takes the lead's authority: one ledger,
one lead.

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
| D6 | Replaced by D11 (SWE is free, so tokens are not the measure) | - |
| D7 | Lifter evaluation, two days at most (`docs/SPEED-PLAN-2026-12-18.md` section 5), before `LIFT_DESIGN.md` items 5-6: run pcrecomp's `lift32` (MIT, github.com/sp00nznet/pcrecomp) on 20 accepted R1 and R3 functions, wrap each lifted body in the try harness, run the emu gate, and check it against invariants I1-I6. x86-recomp-lifter (GPL-3.0) may be run as an outside tool or read, never copied in | a note with the pass count and a decision: adopt pcrecomp's decoder and CFG under gp4lift's emitter, or carry on as designed |
| D8 | Lifted reference in context packets: once the lifter passes the emu gate on a function, `work show` appends its lifted C for functions over 256 bytes beside the Ghidra pseudocode (exact flags and x87 order) | test on 5 functions; packet size reported |
| D9 | Nightly: full regress on Sundays or with `--full`, `regress --changed` on other nights; `build/nightly/RUNNING` while it runs (`tools/nightly.py`, done in the 2026-12-18 pull request) | the first Monday night's `summary.json` shows the `--changed` run; lane B pauses only while `RUNNING` exists |
| D10 | Profiles: confirm at session start that `gp4-worker` and `gp4-worker-big` are in the subagent list (they register only at session start, from the checkout the session opened). Find the exact model strings Devin accepts for SWE at its highest reasoning level and for a GPT frontier model, and add `gp4-worker-max` (free SWE, highest level, `--addr`, CAP 6) and `gp4-worker-big-gpt` | the three profiles listed by a fresh session; one smoke worker each |
| D11 | Measures per lane B batch: accepts per worker-hour for SWE profiles, quota used per accept for frontier profiles, INCONCLUSIVE count, peak free memory | a line per batch in the session note; a band moves between the pools on these numbers |
| D12 | A laptop role for the guard: `tools/hooks/guard.py --devin` reads `GP4_ROLE=laptop` from the environment and applies the laptop's fence table (`docs/LAPTOP-TASKS.md`) instead of the worker fence, so the laptop's Devin CLI can run from an ordinary checkout | test: a laptop write to `include/gp4/types/proposed/` passes, one to `src/` is blocked |

## Lane B: workers on the shared ledger (main checkout)

Claims are atomic and leased (`gp4re/work.py`), so two pools can claim at once. The lanes are disjoint by
size, so they also never compete for a function:

| Pool | Claims | Never |
|---|---|---|
| Claude waves (lead) | `--max-size 256` (head and small bands), twins, cluster waves up to 256 | `--min-size 257` |
| Devin | `--min-size 257`, in the order below; `--addr <ADDR>` for addresses the lead lists for Devin (the 49-256 pilot, retries) | anything of 256 bytes or less without that list |

Claim order for Devin: take the first filter that does not return `"empty": true`:

1. `--min-size 257 --callees-done --capture-first`
2. `--min-size 257 --callees-done`
3. `--min-size 257` (callees not yet done are called through their original addresses, AGENTS.md rule 6)
4. the same three with `--goal ''` once the active goal has none left

Caps: `CAP=4` for functions over 512 bytes, `CAP=8` for 257-512 (pass the band with `--max-size 512` or
`--min-size 513` when a batch should keep to one cap).

- Profiles: `.devin/agents/gp4-worker.md` (`model: swe`, free) runs the first pass of everything over 256
  bytes (`N=1 COUNT=1`, caps above) and the lead's listed `--addr` functions (`CAP=8`).
  `.devin/agents/gp4-worker-big.md` (`model: opus`, Devin quota) is the frontier escalation for a function that
  deferred on the free ladder: `--addr <ADDR>`, `N=1 COUNT=1 CAP=10`
  (`work claim --addr` claims `deferred` rows directly, so no lead `requeue` is needed). Both read the
  protocol core in `.claude/agents/gp4-worker.md`, so the two pools follow one frozen text. Launch as
  background subagents with the lead's prompt line:
  `Follow your gp4-worker protocol. ID=<id> FILTERS=<filters> N=<n> COUNT=<count> CAP=<cap>`.
- IDs: `dv001`, `dv002`, ... never reused, never a wave letter of the lead's.
- Goal: the active goal first (no `--goal`); `--goal ''` only when the claim order above is empty for it.
- The gates decide, as for every worker. A worker that ends without a summary: its claim's lease runs out
  after 2 h, or the lead defers it at the sweep.
- Model ladder: free first, paid only on failure. (1) `gp4-worker` (free SWE) at the caps above. (2) A
  deferral gets one `gp4-worker-max` pass (free SWE at its highest reasoning level, `--addr`, CAP 6) once D10
  adds it; until then one more `gp4-worker` pass with `--addr`, whose packet carries the first pass's attempts.
  (3) One frontier pass on the Devin quota: `gp4-worker-big` (`opus`) or `gp4-worker-big-gpt`, `--addr`, CAP 10;
  measure both families on the first 10 and keep the one that accepts more per unit of quota. (4) Then "For the
  lead": a Claude Opus retry, a layout or model (lane A), or a ruling. Drop step 3 if step 2 accepts as often
  (D11), and re-measure every 30 accepts.
- Pilot on 256 bytes or less: when the lead lists 30 functions of 49-256 bytes under "For Devin", run them
  through steps 1-2 (`CAP=8`). At 70% accepted or better the lead moves those bands to this pool.

## Machine budget (Ryzen 5 2600, 16 GB)

A try compiles and emulates; under load the emu gate's 300 s wall turns passes into INCONCLUSIVE.

Lane B is the critical path (it holds 85% of the remaining bytes), so it keeps its slots and Claude waves fit
around it. Check before every launch:

| Situation | Devin workers |
|---|---|
| A Claude wave is running | 4 (the lead keeps at most 6 of its own in flight) |
| The Claude session is at its usage limit or closed | 6 |
| Free memory under 3 GB, or 2 or more INCONCLUSIVE verdicts in the last hour | one fewer per check, down to 2; back up one per clean hour |
| `state/INGAME` exists (the owner is at the PC for an in-game step, or the lead is merging at a checkpoint; the lead or the owner creates and removes it) | none; check before every launch and every 10 minutes; running ones finish their try and stop |
| `build/nightly/RUNNING` exists (the nightly is running; a full regress on Sundays takes about 4.75 h at 4 jobs, other nights only what changed) | none |
| `state/STOP` exists | none |

Lane A never needs the budget beyond its own unit tests; a regress or a build of the whole set is the
lead's or the nightly's.

## Notes and accounting

One note per session in the worktree, `docs/devin/SESSION-<date>[-n].md`: lane A items with their tests, lane B
ids with accepts and defers (from each worker's JSON line), the D11 measures, "For the lead" (requeues,
names, rulings wanted), "Next" (at most five lines). The lead reads only "For the lead".

## Never

Edit a tracked file in the main checkout; run a lead-only command; open a pull request that mixes lane A
items of two checkpoints; claim 256 bytes or less without the lead's list; run workers during an in-game
step or the nightly; write inside `Grand-Prix-4/`; push to `main` or force-push; commit third-party code,
data, exes or original bytes.
