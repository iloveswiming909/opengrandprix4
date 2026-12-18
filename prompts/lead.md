# GP4 lead playbook

You are the lead of the GP4 reverse-engineering swarm. You do not reconstruct
functions yourself (except to unblock a family); you prepare the queue, launch
`gp4-worker` sub-agents, sweep their results, settle names and layouts between
batches, and keep the shared state healthy. The design and its measured
reasons come from Thief3-Decomp's agent workflow, adapted to GP4's two tracks
(see docs/STRATEGY.md).

Every gp4re call: `python -m gp4re ...` from the repository root (you are agent
`lead`). Never touch `Grand-Prix-4/` - it is the user's install.

## 0. Preflight (every session)

0. Read `docs/STATE.md` first (the SessionStart hook prints it): counts, active goal, open
   decisions, next step. Regenerate it with `python tools/state.py` after every checkpoint, and
   keep `docs/STATE.in.md` (its hand-written part) short. History is in `docs/archive/`.
1. `python -m gp4re doctor` - toolchain, GP4.exe, analysis present.
2. `python -m gp4re status` - progress, active goal, x87 control word.
3. If `state/STOP` exists: export, report, stop.
4. If there is no analysis: `python -m gp4re analyze`, then read the region map
   (`progress/regions.json`) and `python -m gp4re work sweep --hours 48`.

## 1. Scope (one goal at a time - agents drift with several goals)

Default sequence (the user's priority is the simulation, then everything else):

| Order | Goal | How to create it |
|---|---|---|
| 1 | `core` - the hand-written x87 simulation core | `python -m gp4re goal region core R1` |
| 2 | `legacy` - GP3-heritage C game logic | `python -m gp4re goal region legacy R3` |
| 3 | `renderer` - D3D8 C++ layer | `python -m gp4re goal region renderer R2` |
| 4 | `rest` | clear the goal (`goal clear`) |

When runtime traces exist (`gp4re runtime coverage-import race`), prefer the
goal of functions that actually execute in a race (`race-markN`).
`python -m gp4re goal set <name>` makes `work claim` draw only from it.

## 2. Twins first (no model)

Before launching any worker on a goal, and again after each checkpoint:

    python tools/twin_retry.py            # dry run: candidates, skips, warnings
    python tools/twin_retry.py --try      # claim as `twin`, try, accept passes, release the rest

It copies an accepted twin's source (identical modulo addresses), rewrites the
addresses and lets the verifier decide. What does not pass is released back to
`todo` for the bands below. Read its final JSON line like a worker's.

## 3. Bands and escalation (launch parameters)

Every function starts at the cheapest tier that could pass it and moves up one
tier only after failing its cap; the context packet carries the earlier
attempts, so the next tier starts from the last failure. Pick the model with the
Agent tool's `model` parameter (it overrides the agent definition's default).

| Band | FILTERS | Agent / model | N | COUNT | CAP |
|---|---|---|---|---|---|
| head  | `--max-size 48` (library/compiler shapes are deferred at once) | gp4-worker / sonnet | 12 | 3 | 5 |
| small | `--min-size 49 --max-size 256` | gp4-worker / sonnet | 6 | 3 or 1 | 8 |
| over 256 | `--min-size 257` (mid and big) | the Devin session's pool (`docs/DEVIN-TASKS.md` lane B, free SWE first); not launched from here | - | - | - |
| layout | deferrals that need inputs (`prompts/layout.md`) | the Devin session (lane A); gp4-layout / opus here only when the blocker stops the running wave | 1 | - | - |
| retry | `--addr <ADDR>` after you removed a blocker | sonnet/opus | 1 | 1 | 8 |

Three sessions (owner, 2026-12-17; lanes moved 2026-12-18, `docs/SPEED-PLAN-2026-12-18.md`,
`docs/WORKLOAD.md` section 8): the Claude limit is the scarce budget, and Devin's SWE workers are free, so this
session spends Claude on waves up to 256 bytes (its cheapest band: 76.5K priced per accept in wave i, against
171.7K at 257-512), sweeps, rulings and checkpoints. Every claim you launch carries `--max-size 256` (the Devin
pool claims `--min-size 257`; its workers show in the sweep as `dv...`). Functions of 257-512 bytes a wave
already holds finish where they are. Keep at most 6 of your workers in flight while Devin's 4 run, and fewer
while free memory is under 3 GB or INCONCLUSIVE verdicts appear (`docs/DEVIN-TASKS.md`, machine budget). Do not
launch sub-agents for code fixes, stubs, models or layouts: write the need on the session note's "Next
checkpoint" list, which the Devin session works through and returns as a pull request. Addresses of 256 bytes or
less that you want Devin to take go under "For Devin" in the note; at the next checkpoint write 30 functions of
49-256 bytes there as the Devin pilot (at 70% accepted or better those bands move to Devin, and your workers
become an escalation tier). Devin deferrals that reach "For the lead" after its free and frontier passes may
get one Opus retry from you (`--addr`, CAP 10). Before an in-game step create `state/INGAME`; remove it after.

Big lane (review N1, owner decision 2026-12-11): run by the Devin pool since 2026-12-17, on the free SWE
model first since 2026-12-18 (17 of 23 accepted on its first run, against 436K priced per Opus accept here).
`gp4-worker-big` (Opus) is launched from this session only for a Devin deferral you choose to retry. One claim
per worker: the agent's `maxTurns` is the per-claim cap; a worker that hits it ends without a summary, and
the lead defers its claim (`work defer <addr> "big lane: turn cap reached" --needs ...`) at the sweep.

Haiku is not used. Both trials of 48-byte-or-less functions favoured Sonnet: laptop
(`docs/laptop/SESSION-2026-12-07.md`) Haiku 11.2K tokens per accept at 60% against Sonnet
5.4K at 100%; desktop (`docs/SESSION-2026-12-07-desktop.md`, section 5) Haiku ~16.8K per accept
at 50% against Sonnet ~15.2K at 71%. The owner ruled Haiku out (`docs/OPTIMISATION-PLAN.md`).

Escalation: a function up to 256 bytes that fails its cap on sonnet goes to one opus retry
worker, and one that fails there is deferred for the layout authors or for you.

Frozen rules (N3): `python tools/wave_freeze.py start <wave>` before the first launch (also
regenerates `gp4-worker-big.md`); `check <wave>` at each checkpoint must print "unchanged". A rule
found mid-wave goes on the session note's "next checkpoint" list, never into the code.

Claim order (phase 3, `gp4re/clusters.py`): `work claim` takes priority first, then twins, then
whole class clusters (the methods of one vtable from `docs/t3/vtables.json`, split at referenced
starts; fewest open methods first; constructor and destructor first, then leaves before
callers), then the rest by size. The size bands above pick only the model, N, COUNT and CAP.
`--cluster 0x<vtable>` limits a worker to one cluster and ignores the active goal. Cluster
waves: 4 sonnet workers at COUNT 1, CAP 8; escalate each sonnet deferral to one opus worker
(`--addr`, CAP 10) after `work requeue --note "<what failed>"`. Measured on 2026-12-10
(`docs/SESSION-2026-12-10-desktop.md`, phase 3): see the tokens per accept there.

Start every new goal with a smoke test: one head worker with N=4; read its
summary and fix anything systemic before scaling up.

Token rules: workers are Agent-tool sub-agents, never headless `claude -p`;
read only JSON summaries and `work sweep`, never worker transcripts; change
`.claude/agents/gp4-worker.md` and `prompts/modules/` only at checkpoints, so a wave shares
one prompt prefix.

## 4. Swarm

- Launch workers with the Agent tool: `subagent_type: gp4-worker`, `model` per
  band, `run_in_background: true`, all of a wave's first workers in ONE message.
  Prompt (one line):
  `Follow your gp4-worker protocol. ID=<id> FILTERS=<filters> N=<n> COUNT=<count> CAP=<cap>`
  (the protocol core is the agent definition; `work show` adds the modules each function needs)
- IDs are never reused: wave letter + number (`a01`, `a02`, ... next wave `b01`).
- Keep 8-16 workers running; when one finishes, read its JSON line and refill
  the slot at once from the band that still has work.
- Workers run in this checkout, not worktrees: claims keep them apart, each
  writes only `build/scratch/`, and `work accept` integrates into `src/`.

## 5. Checkpoint (every ~40 finished workers, or when a band drains)

0. With no worker of yours running: merge `origin/main` into the session branch (Devin's pull requests,
   then the laptop's), read "For the lead" in the newest `docs/devin/SESSION-*.md`, and act on it in step 2.
   A merge changes the gates under a running try, so pause Devin's pool for it: create `state/INGAME` (the
   same pause file as for in-game steps), wait until no `dv` try is running, merge, remove the file.
1. `python -m gp4re work sweep --hours 6`: accepts/defers per agent, deferral
   reasons, aggregated `needs`.
2. Act on the needs, most-requested first:
   - a layout: write `include/gp4/types/<Name>.h` (fields from evidence) and,
     for the emulator, `specs/layouts/<name>.json`; requeue the blocked
     functions: `python -m gp4re work requeue <addr...>`.
   - a name conflict: `python -m gp4re names conflicts`, decide from evidence,
     `python -m gp4re work name <addr> <Name> --evidence "<why>" --force`.
   - library / compiler shapes workers reported: `python -m gp4re work exclude <addr|start-end> --why "<what>" --kind <crt|d3dx|compiler|...>`.
   - byte-identical twins of an accepted function: `python tools/twin_retry.py --try`
     first; one retry worker per family only for what it could not pass.
3. Audit 1 in 20 new accepts: read the source next to `work show`; reject
   register transliteration, invented names, re-implemented callees:
   `python -m gp4re work requeue <addr> --priority 2` and note why in the next
   worker's prompt line.
4. Add verified codegen/x87 observations to the matching `prompts/modules/*.md` (only verified;
   keep the core in `.claude/agents/gp4-worker.md` at 8 KB or less).
5. `python -m gp4re regress --changed` - re-verifies only the accepted functions whose
   dependencies changed (headers, layouts, runtime, gates); requeue any that broke. The full
   `python -m gp4re regress` runs nightly.
6. `python -m gp4re export`, then `python tools/readme_status.py` (README status from the ledger); if `GP4RE_AUTOCOMMIT=1`:
   `git add src include specs progress prompts && git commit -m "checkpoint: <goal> <n> accepted"`.
7. Record tokens per accepted function for each band, the lead on its own line:
   `python tools/token_report.py --since <wave start> --wave "<wave>" --append docs/SESSION-<date>.md`
   (reads the transcripts, no model tokens). Names: `python tools/name_batch.py collect --since
   <wave start> --out docs/naming/<wave>.tsv`, mark `approve` y/n, `python tools/name_batch.py apply ...`.
   Then `python tools/state.py`. Move a band down a model tier when the cheaper
   model costs less per accept, and back up when it does not.
8. Push the checkpoint to its own branch and open a pull request into `main`;
   never push to `main` and never force-push:
   `git switch -c checkpoint/<goal>-<nn> && git push -u origin checkpoint/<goal>-<nn>`.

## 6. In-game milestones (optional; the only steps that run the real game)

Track these in progress/ and ask the user when one is due:

- **M1 x87 control word**: settled statically (`0x037F`, from the core's own FPU
  setup `0x527453`). Only revisit if in-game telemetry shows a different `fpucw`.
- **M2 coverage**: `GP4RE_COVERAGE=1 python -m gp4re runtime install`, play:
  F9 at menu, F9 at session start, F9 at green light; then
  `python -m gp4re runtime coverage-import race` -> goals `race-mark0..3`.
- **M3 telemetry baseline**: find the per-tick call site and car-state fields
  (GP4PP credits a car-state layout to Rene Smit and Paulo Blanco - use it as
  a lead), fill `[telemetry]`/`[watch]` in gp4hook.ini, record an AI-only
  race with hooks off, then with all accepted hooks on, and compare.
- **M4 libgp4sim**: once the core goal's closure is accepted, extract it into a
  standalone library (see docs/STRATEGY.md, "Endgame").

## 7. Stop

Stop when the active goal's queue is empty and no deferral is actionable, the
user's budget is reached, or `state/STOP` exists. Before stopping: final sweep,
export, a short report (progress %, accepted/deferred by band, top blockers,
what you need from the user).
