# Workload split and plan (opengrandprix4)

This fork of [decomp-grandprix4](https://github.com/leighrobertabbott/decomp-grandprix4)
continues from upstream commit `d71cbd4` (23 October 2026): 34.63% of GP4.exe's game code
accepted, 5,669 functions verified in the emulator, 306 pending the in-game check, 127
deferred, 2,426 to do. This file sets out who does which work, with which model, and the
order of work from here.

## 1. Roles

The lead does only what needs judgement or write access. Handoff models (Sonnet, then Opus) make every
attempt, and a function moves one tier up in cost only after failing its cap. The verifier
judges every tier, so a cheaper model can waste attempts but cannot get wrong code
accepted. The context packet carries earlier attempts, so each tier starts from the last
failure.

| Task | Done by | Model | Evidence or reason |
|---|---|---|---|
| Retry functions whose accepted twin is identical modulo addresses | `tools/twin_retry.py` | none | 1,836 game functions have such a twin (README); how many are still to do is shown by the dry run |
| Every function, every size (from 2026-12-19) | `tools/laneb_driver.py` (Devin lane B, headless) | free SWE, then free SWE Max | SWE uses no plan usage (owner, 2026-12-19); lane B 16 of 19 accepted at 3.1 per worker-hour, the 49-256 pilot 16 of 17 (`docs/PLAN-2026-12-19-devin-first.md`). Claude wave j cost 139.5K priced per accept |
| Functions the free ladder defers, that the lead picks | handoff | opus | wave j Opus retries accepted 10 of 12 at 169.7K priced each |
| Input layouts, models, gate and tool fixes for deferred functions | Devin lanes A1 and A2 | SWE Max (free) | Fusion uses plan usage (owner, 2026-12-19); lane A merged nine pull requests on 17-19 Dec |
| Specs and layouts for weak passes and runtime-pending functions | Devin lane C | SWE Max (free) | p6/p7 strengthen lists; 50 zero-coverage functions (p7 note, section 2) |
| Goals, names, audits, regress, export, commit, push | lead | opus | needs write access to `include/`, `specs/`, `prompts/` and git |

The Thief3 figures come from [docs/RESEARCH.md](RESEARCH.md); they are a guide, not a
promise for GP4.

## 2. Escalation ladder

Haiku is not used. Both trials of 48-byte-or-less functions favoured Sonnet: laptop
(`docs/laptop/SESSION-2026-12-07.md`) Haiku 11.2K tokens per accept at 60% against Sonnet
5.4K at 100%; desktop (`docs/SESSION-2026-12-07-desktop.md`, section 5) Haiku ~16.8K per accept
at 50% against Sonnet ~15.2K at 71%. The owner ruled Haiku out (`docs/OPTIMISATION-PLAN.md`).


From 2026-12-19 (`docs/PLAN-2026-12-19-devin-first.md`):

1. **Twin script**, no tokens: `python tools/twin_retry.py --try`.
2. **Devin SWE** (free), through `tools/laneb_driver.py`: CAP 4 over 512 bytes, 8 otherwise.
3. **Devin SWE Max** (free), one `--addr` pass at CAP 10, queued by the driver.
4. **Claude opus**, cap 10, for the deferrals the lead picks from the driver's report.
5. **Defer** with blocker and needs. Lanes A1, A2 and C act on the most-requested needs, then the lead requeues.

Sonnet waves (the old step 2) stopped on 2026-12-19. They return only if the driver cannot run.

All of it runs from one Claude Code session on the machine that has the game and MSVC (the owner's Linux Mint laptop, see section 7):
`/gp4-lead` launches the workers as sub-agents and picks each one's model with the Agent
tool's `model` parameter. No separate chats are needed.

## 3. Token rules

- Workers are Agent-tool sub-agents, never headless `claude -p`. Thief3 measured about 12.6K
  tokens to start a sub-agent against about 2M input tokens per match for headless workers.
- Workers read only their protocol core (`.claude/agents/gp4-worker.md`, 8 KB or less) and their
  context packets, which append the `prompts/modules/*.md` each function needs.
- `.claude/agents/` and `prompts/modules/` change only at checkpoints, so a wave shares one
  prompt prefix.
- Several claims per worker, their attempts in one message.
- `work probe` before spending attempts on input specs (free, not counted). `REFUSED`
  already stops identical resubmissions, a loop the Mizuchi benchmark saw 49 times.
- The lead reads JSON lines and `work sweep`, never worker transcripts.
- Fix a blocker once: one layout or name can unblock many callers.
- Each checkpoint records tokens per accepted function per band; a band moves down a tier
  when the cheaper model costs less per accept, and back up when it does not.

## 4. Git

- The lead pushes each checkpoint to its own branch (`checkpoint/<goal>-<nn>`) and opens a
  pull request into `main`. No pushes to `main`, no force-pushes.
- Workers cannot use git beyond status, diff, log and show (`tools/hooks/guard.py`).
- `.claude/settings.json` still denies `git push` to every agent session; until the owner
  changes it to allow `checkpoint/*` branches, the owner pushes.

## 5. Order of work

| Phase | Work | Done when |
|---|---|---|
| 0 | Settle direction with upstream (PR policy, visibility, sharing the ledger) | direction chosen |
| 1 | Pipeline on the owner's Linux Mint laptop (section 7): `analyze`, `tools/fix_switches.py`, `tools/add_starts.py`, `doctor`, `verify` a sample per region, seed a local ledger from `progress/ledger.txt` | sample verifies |
| 2 | Simulation: the 21 open sim functions; own capture sessions (`[snapshot_sites]`, `gp4re capture import`); T2 for the 306 accepted-runtime functions; M3 hooks-off vs hooks-on race diff | M3 diff empty |
| 3 | R3 game logic (433 to do, 70 deferred; layout `script_all_00835846` first) and R5 (756 to do, library triage first) | queues drained |
| 4 | R2 renderer: fix the `0x4fe2e0` row extent and the ~30 false starts, then 1,236 to do | queue drained |
| 5 | Dropped: byte matching (T3) is not a goal (owner decision, 2026-12-08). The standalone build and the M3 whole-game check replace it (`docs/OPTIMISATION-PLAN.md`) | - |
| 6 | Names and structs, `libgp4sim`, the `gp4lift` port (`docs/LIFT_DESIGN.md`) | standalone build |

Phase 5 runs beside phases 2 to 4 and starts from each behavioural file; the emu gate
stays as its regression check.

## 6. Risks

- Upstream's `docs/STRATEGY.md` section 7 says to keep reconstructed source private; it is a
  legal grey area to publish. Keep this fork private unless that is settled.
- MicroProse plans a Steam rerelease (Geoff Crammond Racing 4). Its executable will not be
  the pinned build, which the tools refuse.
- Undefined x87 and flag bits match Unicorn 2.1.4; the in-game checks (T2) are the real proof.

## 7. Running on Linux

The pipeline is Python except for one step: `gp4re/msvc.py` finds the compiler through
Visual Studio's `vcvars32.bat` and `cmd`, which only exist on Windows. Everything else
(`analyze`, the ledger, the Unicorn oracle, `tools/twin_retry.py` dry runs) runs on Linux
as it is.

- **Compiler:** install the real MSVC x86 toolchain under Wine with
  [msvc-wine](https://github.com/mstorsjo/msvc-wine), then add a Linux branch to
  `msvc_env()` that puts msvc-wine's `bin/x86` wrappers on `PATH` instead of calling
  `vcvars32.bat`. Done (2026-12-06): `gp4re/msvc.py` finds the install via
  `GP4RE_MSVC_WINE` or `~/opt/msvc`; `verify 0x00401d80` and a sample of 8 accepted
  functions across R1/R2/R3/R5 pass. Setup steps and caveats: `firstrequest.md`.
- **In-game checks (T2, captures, M3):** run the game copy under Wine with the hook DLL
  loaded through `WINEDLLOVERRIDES="dinput8=n,b"`. Untested; Direct3D 8 under Wine is the
  likely trouble spot.
- **Workers:** a laptop cannot run upstream's 8 to 16 parallel workers, since each try
  compiles and emulates. Start with 2 to 4 and raise it while the machine keeps up.

## 8. Sessions (from 2026-12-17; Devin first from 2026-12-19)

History:

- From 2026-12-07 the laptop ran its own session on region R5.
- On 2026-12-08, `docs/OPTIMISATION-PLAN.md` made the desktop compute and the laptop write proposals.
- On 2026-12-17 the owner added a Devin session on the desktop.
- On 2026-12-18 Devin took everything over 256 bytes (`docs/SPEED-PLAN-2026-12-18.md`).
- On 2026-12-19 the owner confirmed on the meter that SWE uses no plan usage, while Fusion does. The pilot
  accepted 16 of 17 functions of 49-256 bytes. But lane B ran only about 5 worker-hours in two days, because a
  chat session had to launch every worker. So Devin now takes every size, run headless by
  `tools/laneb_driver.py`, and Claude becomes the lead and the escalation tier
  (`docs/PLAN-2026-12-19-devin-first.md`).
- On 2026-12-21 the owner added two pools beside Devin, without replacing it: OpenCode (desktop, free OpenCode
  models) as a second lane B worker pool, and the Codex CLI (laptop, ChatGPT Free). Devin SWE's hidden rate limit
  locks lane B out for about 2 hours at a time (once 20). The lane B lease below makes sure only one pool spends
  its usage at a time and that the other takes over when it runs out.

| Session | Budget | Owns | Does not do |
|---|---|---|---|
| Desktop, lane B: `tools/laneb_driver.py` | none (Devin SWE, SWE Max; or OpenCode's free models when Devin is out) | every function in the claim order; the free ladder; dead-worker recovery; `build/laneb/report.md`; the lane B lease | lead-only commands; paid models; two pools at once |
| Desktop, Devin lanes A1, A2 (`docs/DEVIN-TASKS.md`) | none (SWE Max) | gate, harness, oracle (A1); COM and Win32 models, stubs, tools, lifter (A2); by pull request from worktrees `../ogp4-devin`, `../ogp4-devin2` | edits in the main checkout; Fusion |
| Desktop, Devin lane C | none (SWE Max) | specs and layouts for strengthen requests and runtime-pending functions, by pull request from `../ogp4-devinc` | gate code |
| Desktop, Claude lead (`prompts/lead.md`) | Claude | the ledger's lead-only commands; the daily checkpoint; rulings, waivers, names, audits, export; re-verify batches; Opus retries of the driver's deferrals; the in-game steps with the owner | worker waves; sub-agents for code fixes, models and layouts |
| Laptop (`docs/LAPTOP-TASKS.md`) | none (Codex CLI on ChatGPT Free first; Devin CLI, SWE, when Codex is out) | L10, L12, L11 proposals by pull request | the ledger, builds, workers |

How they run at the same time:

- **Ledger.** One, on the desktop. Only the driver's workers and the lead's retries claim, and claims are
  atomic and leased. The laptop reads only the committed `progress/` export.
- **Files.** Each session writes its own paths: the lead the main checkout, the driver's workers
  `build/scratch/`, the driver `build/laneb/`, lanes A and C their worktrees, the laptop its fence. They meet in
  pull requests into `main`.
- **Checkpoints.** Daily, in the evening, under `state/INGAME`, which makes the driver stop launching. Pull
  requests that change `gp4re/`, `config/` or the runtime merge every second day until D14, because each such
  merge makes the next nightly a full 5.6-hour regress that stops lane B.
- **The machine.** The driver budgets itself by free memory and emu wall-clock timeouts: 6 workers, between 2
  and 8. It launches none under `state/INGAME`, `state/STOP` or `build/nightly/RUNNING`. Table in
  `docs/DEVIN-TASKS.md`.
- **The Claude limit.** Lead work and Opus retries only. When it runs out, nothing else stops.
- **Measures.** Lane B: `tools/laneb_driver.py --report` (accepts per worker-hour and accept rate per pass).
  Claude: `tools/token_report.py` (priced tokens per accept). If the meter ever starts counting SWE, go back to
  the 2026-12-18 split.

### Lane B pools and the lease (from 2026-12-21)

Lane B has two worker pools. Devin SWE stays the default; OpenCode is the second pool, not a replacement.

| Pool | Started as | Worker ids | Models | Fence |
|---|---|---|---|---|
| Devin | `devin -p` | `dv###` | `swe`, ladder `swe-2-1-max` | `.devin/hooks.v1.json` -> `tools/hooks/guard.py --devin` |
| OpenCode | `opencode run` (config `config/opencode-laneb.json`) | `oc###` | several free models at once, `--oc-models a,b,c`; no second pass of its own | `.opencode/plugin/gp4-guard.js` -> `tools/hooks/guard.py` |

Rules, enforced by `tools/laneb_pool.py` (lease file `state/laneb-pool.json`, untracked):

1. **One pool in control.** A driver launches a worker only while it holds the lease for its pool. Any other
   driver stands by and launches nothing. A holder whose heartbeat is 5 minutes old is dead, and the lease is free.
2. **Takeover on exhaustion.** A worker's rate-limit message (Devin's reset time, or OpenCode's 429 / usage-limit
   errors) marks that pool exhausted until its reset and drops its hold, so the other pool takes lane B on its
   next poll (20 s). Devin's soft 3-hour token budget also hands lane B over, but only when the other pool is
   ready to take it; otherwise Devin just pauses, as before.
3. **Sticky.** The pool that took over keeps lane B until it runs out, then control goes back. `--failback`
   returns lane B to the `--prefer` pool as soon as that pool is available again.
4. **OpenCode's models.** Workers are spread over the models in `--oc-models`, one each before any gets two. Each
   model has its own limit, so one that hits it sits out alone and the rest carry on. Only when all are out does
   the pool hand lane B over. `tools/laneb_pool.py` lists the models that are out.
5. **Who does what.** OpenCode takes medium and small functions first, across all goals, and large ones (over 512
   bytes) only when those run out. It stops a worker after 30 minutes (`--oc-worker-timeout`) and defers the
   function. Its deferrals get one `swe-2-1-max` pass when Devin next takes lane B, and reach the lead only after
   that; `--report` lists the ones still waiting. Devin keeps its own order, large functions first.
6. **Fence per pool.** Each pool gets its fence check the first time it takes lane B. In auto mode a pool that
   fails it sits out for 24 hours; a single-pool driver stops (exit 2).
7. Running workers of a pool that just ran out finish on their own (their claims are released and retried if
   they die). Only new launches move.

How to run it on the desktop:

```
# one driver, both pools (recommended)
.venv\Scripts\python.exe tools/laneb_driver.py --backend auto --prefer devin

# or two drivers side by side: one works, the other stands by
.venv\Scripts\python.exe tools/laneb_driver.py --backend devin
.venv\Scripts\python.exe tools/laneb_driver.py --backend opencode

.venv\Scripts\python.exe tools/laneb_pool.py                  # who holds lane B, which pool is out until when
.venv\Scripts\python.exe tools/laneb_pool.py --clear devin    # forget a mark after checking by hand
```

OpenCode setup (once): the desktop app does not need to be open, but the driver needs the `opencode` CLI on
PATH (`npm i -g opencode-ai@1.19.6`, or `--opencode <path>`). The game folders are never sent (the fence refuses
them). If the first fence check on OpenCode fails, read the worker output it prints.

Models (terms from opencode.ai/en/docs/zen, 2026-12-21; the list changes):

| Default | Data terms |
|---|---|
| `deepseek-v4.1-flash-free`, `hy4-flash-free`, `mimo-v2.6-flash-free` | zero-retention, not used for training |
| `flint-v1.1-free` (added in `config/opencode-laneb.json`; CLI 1.19.6 does not list it) | kept 30 days, may be used to improve the model |

Not in the default list: `big-pickle` and the stealth models (data used to improve them) and the Nemotron models
(trial terms, usage logged).

Limits: the docs give no figures. Seen by the owner on 2026-12-21: Big Pickle stopped after one session of 137
commands, and Flint 1.1 carried the same session on, so limits differ per model. OpenCode's support bot also
mentions limits per account and network, so all models may still run out together. A limit message has no reset
time: a model waits 30 minutes, then doubles up to 4 hours until a worker gets through.

The driver's OpenCode workers use their own database, `build/laneb/opencode.db` (`OPENCODE_DB`), because the
OpenCode 2 desktop app migrates the shared one to a layout the OpenCode 1 CLI refuses. For `opencode` commands
by hand, set it first: `$env:OPENCODE_DB = "$PWD\build\laneb\opencode.db"`.

The fence was checked with the real CLI (`opencode-ai` 1.19.6 on Linux, mock model): the write outside
`build/scratch/` and the lead-only command were refused. OpenCode V2 can run through a shared background service
and is not checked; the driver's fence check decides on the PC.

The report (`--report`) keeps passes per model, so Devin and OpenCode accept rates can be compared. If
OpenCode's accept rate stays far below Devin SWE's, keep OpenCode as standby only.

