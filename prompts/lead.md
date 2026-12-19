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

**From 2026-12-19 you launch no worker waves** (`docs/PLAN-2026-12-19-devin-first.md`, `docs/WORKLOAD.md`
section 8). SWE uses no plan usage (owner, meter) and the 49-256 pilot accepted 16 of 17. So every function, every
size, goes to Devin lane B, which `tools/laneb_driver.py` runs headless: free SWE first, then one free SWE Max
pass. The driver's workers show in the sweep as `dv...`. The Claude limit pays for the lead's work and one tier:

| Band | FILTERS | Agent / model | N | COUNT | CAP |
|---|---|---|---|---|---|
| retry | `--addr <ADDR>`: a function the driver's free ladder deferred (`build/laneb/report.md`, "Deferred after the free ladder") that you judge a model failure, not a blocker | gp4-worker / opus | 1 | 1 | 10 |
| unblocked | `--addr <ADDR>` after you removed a blocker (waiver, layout, model merged) | gp4-worker / opus, or leave it to the driver after `requeue` | 1 | 1 | 8 |
| layout | deferrals that need inputs (`prompts/layout.md`) | Devin lane C or A2 by pull request; gp4-layout / opus here only when one blocker holds many functions | 1 | - | - |

Run retries in batches of at most 6 at once; the driver's budget sees their memory use. Wave j's Opus retries
accepted 10 of 12 at 169.7K priced each, which makes them the best use of the Claude limit after the
checkpoint itself.

What you do instead of waves:

- **Daily checkpoint** (section 5), in the evening before the nightly.
- **The driver's report.** Read `build/laneb/report.md`; refresh it with
  `python tools/laneb_driver.py --report`. Apply the names through `name_batch`, fold idioms into
  `prompts/modules/`, and turn needs into "Next checkpoint" items marked A1, A2 or C.
- **Re-verify batches** for lane C's spec pull requests (the phase 6 route: `work try --accept` as lead, at most
  4 at once, failures listed, not requeued). A gate mismatch under a stronger spec is a real break: requeue it.
- **Rulings, waivers, audits**, and the readability and naming pass (definition of done, item 2).

Do not launch sub-agents for code fixes, stubs, models or layouts: write the need on the session note's "Next
checkpoint" list, which the Devin lanes return as pull requests. Pull requests that change `gp4re/`, `config/`
or the runtime merge every second day, together (each makes the next nightly a full regress that stops lane B),
until D14 lands. Before an in-game step or a checkpoint merge, create `state/INGAME`. The driver then launches
nothing, and its running workers finish. Wait until no `dv` claim is open, and remove `state/INGAME` after.
If the driver cannot run (fence check failed, `devin` down), the 2026-12-18 bands return: Sonnet waves
`--max-size 256` (head N 12, COUNT 3, CAP 5; small N 6, COUNT 3, CAP 8), with one Opus retry each.

Big lane (review N1, owner decision 2026-12-11): the driver's bands 1 and 4. `gp4-worker-big` (Opus) runs from
this session only as a retry you choose. One claim per worker: the agent's `maxTurns` is the per-claim cap; a
worker that hits it ends without a summary, and you defer its claim
(`work defer <addr> "big lane: turn cap reached" --needs ...`) at the sweep.

Haiku is not used. Both trials of 48-byte-or-less functions favoured Sonnet: laptop
(`docs/laptop/SESSION-2026-12-07.md`) Haiku 11.2K tokens per accept at 60% against Sonnet
5.4K at 100%; desktop (`docs/SESSION-2026-12-07-desktop.md`, section 5) Haiku ~16.8K per accept
at 50% against Sonnet ~15.2K at 71%. The owner ruled Haiku out (`docs/OPTIMISATION-PLAN.md`).

Escalation: a function the driver's free ladder (SWE, then SWE Max) deferred gets at most one Opus retry from
you, and one that fails there is deferred for the Devin lanes or for you.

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

## 4. Swarm (retries; the driver runs lane B)

- Launch workers with the Agent tool: `subagent_type: gp4-worker`, `model` per
  band, `run_in_background: true`, all of a wave's first workers in ONE message.
  Prompt (one line):
  `Follow your gp4-worker protocol. ID=<id> FILTERS=<filters> N=<n> COUNT=<count> CAP=<cap>`
  (the protocol core is the agent definition; `work show` adds the modules each function needs)
- IDs are never reused: wave letter + number (`a01`, `a02`, ... next wave `b01`).
- Retry batches only (section 3): at most 6 at once. Lane B's pool is the driver's, not yours.
- Workers run in this checkout, not worktrees: claims keep them apart, each
  writes only `build/scratch/`, and `work accept` integrates into `src/`.

## 5. Checkpoint (daily, in the evening before the nightly)

0. With no worker of yours running: create `state/INGAME`, so the driver launches nothing, and wait until no
   `dv` claim is open. Then:
   - commit the driver's accepts (untracked `src/` files);
   - merge `origin/main` into the session branch: Devin's pull requests (lanes A1, A2, C), then the laptop's.
     `gp4re/`, `config/` and runtime pull requests only every second day;
   - remove `state/INGAME`.

   Read `python tools/laneb_driver.py --report` and "For the lead" in the newest `docs/devin/SESSION-*.md`, and
   act on them in step 2.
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
7. Record the measures:
   - Lane B: the D11 table from `python tools/laneb_driver.py --report` into the session note.
   - Claude (the lead and any Opus retries):
     `python tools/token_report.py --since <checkpoint start> --wave "<id>" --append docs/SESSION-<date>.md`.

   Names: the report's "Proposed names" block is `name_batch` input
   (`docs/naming/laneb-<date>.tsv`); mark `approve` y/n, then run `python tools/name_batch.py apply ...`.
   Then run `python tools/state.py`.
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
