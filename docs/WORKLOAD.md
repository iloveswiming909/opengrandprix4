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
- On 2026-12-26 the owner decided that until the deferrals are cleared, the Claude lead also does the lane A and
  lane C work that holds up accepts, with `gp4-layout` and Opus workers. Before it starts an item, the lead sets
  that row's lane in `docs/ITEMS.tsv` to `lead`, so Devin does not take it too. Devin's lanes A1, A2 and C skip
  rows marked `lead` and keep every other row.

| Session | Budget | Owns | Does not do |
|---|---|---|---|
| Desktop, lane B: `tools/laneb_driver.py` | none (Devin SWE, SWE Max; or OpenCode's free models when Devin is out) | every function in the claim order; the free ladder; dead-worker recovery; `build/laneb/report.md`; the lane B lease | lead-only commands; paid models; two pools at once |
| Desktop, Devin lanes A1, A2 (`docs/DEVIN-TASKS.md`) | none (SWE Max) | gate, harness, oracle (A1); COM and Win32 models, stubs, tools, lifter (A2); by pull request from worktrees `../ogp4-devin`, `../ogp4-devin2` | edits in the main checkout; Fusion |
| Desktop, Devin lane C | none (SWE Max) | specs and layouts for strengthen requests and runtime-pending functions, by pull request from `../ogp4-devinc` | gate code |
| Desktop, Claude lead (`prompts/lead.md`) | Claude | the ledger's lead-only commands; the daily checkpoint; rulings, waivers, names, audits, export; re-verify batches; Opus retries of the driver's deferrals; until the deferrals are cleared, the lane A and C items marked `lead` (2026-12-26); the in-game steps with the owner | worker waves; items whose row in `docs/ITEMS.tsv` is not marked `lead` |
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

Lane B has three worker-pool implementations. Devin SWE and OpenCode are the automatic rotation; Vibe is a
manual single pool only (owner, 2026-12-24: its rapid no-summary worker exits churned lane B). All obey the same
lane lease.

| Pool | Started as | Worker ids | Models | Fence |
|---|---|---|---|---|
| Devin | `devin -p` | `dv###` | `swe`, ladder `swe-2-1-max` | `.devin/hooks.v1.json` -> `tools/hooks/guard.py --devin` |
| OpenCode | `opencode run` (config `config/opencode-laneb.json`) | `oc###` | several models at once, `--oc-models a,b,c`; no second pass of its own | `.opencode/plugin/gp4-guard.js` -> `tools/hooks/guard.py` |
| Vibe | `vibe --prompt-file ...` (programmatic mode, Mistral account sign-in) | `vb###` | Vibe account's included allowance; one configured/default Vibe model | `.vibe/hooks.toml` -> `tools/hooks/guard.py` |

Rules, enforced by `tools/laneb_pool.py` (lease file `state/laneb-pool.json`, untracked):

1. **One pool in control.** A driver launches a worker only while it holds the lease for its pool. Any other
   driver stands by and launches nothing. A holder whose heartbeat is 5 minutes old is dead, and the lease is free.
2. **Takeover on exhaustion.** A worker's rate-limit message (Devin's reset time, or OpenCode's 429 / usage-limit
   errors) marks that pool exhausted until its reset and drops its hold, so the other pool takes lane B on its
   next poll (20 s). Devin's soft 3-hour token budget also hands lane B over, but only when the other pool is
   ready to take it; otherwise Devin just pauses, as before.
3. **Sticky.** The pool that took over keeps lane B until it runs out, then control goes back. `--failback`
   returns lane B to the `--prefer` pool as soon as that pool is available again.
4. **OpenCode's models.** Each worker gets the available model with the fewest workers, then the best ranked (table
   below). A model that hits its own limit sits out alone; one that hits an account limit takes that provider's
   models with it. Second choices (MiMo, Flint) run only while no first choice can take another worker, but before
   Devin takes over. Reserve models run only while every ranked model and Devin are out. When only reserve and
   one-worker accounts (OpenRouter, Cerebras, NVIDIA) are left and Devin is available, lane B goes to Devin. `tools/laneb_pool.py` lists what is out and until when.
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
# one driver, both automatic pools (owner, 2026-12-22: OpenCode does the worker runs; Devin steps in only while
# no OpenCode model can, and hands back; Claude and Devin's sessions do the engineering; 2026-12-24: no Vibe here)
.venv\Scripts\python.exe tools/laneb_driver.py --backend auto --prefer opencode --failback --workers 8 --max-workers 8

# or two drivers side by side: one works, the other stands by
.venv\Scripts\python.exe tools/laneb_driver.py --backend devin
.venv\Scripts\python.exe tools/laneb_driver.py --backend opencode
.venv\Scripts\python.exe tools/laneb_driver.py --backend vibe --workers 4 --max-workers 4

.venv\Scripts\python.exe tools/laneb_pool.py                  # who holds lane B, which pool is out until when
.venv\Scripts\python.exe tools/laneb_pool.py --clear vibe     # forget a mark after checking by hand
```

OpenCode setup (once): the desktop app does not need to be open, but the driver needs the `opencode` CLI on
PATH (`npm i -g opencode-ai@1.19.6`, or `--opencode <path>`). The game folders are never sent (the fence refuses
them). If the first fence check on OpenCode fails, read the worker output it prints.

Vibe setup (once): install the Vibe Code CLI, sign in with the Mistral account that has the included Vibe
allowance, and trust this checkout in Vibe once so its project hook can load. No Mistral API key is needed for
Mistral-provider Vibe sessions. The lane B driver uses Vibe's documented `--prompt-file` programmatic mode and
starts independent Vibe processes, all drawing from that account allowance. `--backend vibe --workers 4
--max-workers 4` starts up to four workers, subject to the driver's memory adjustment and Mistral's account limits.
The hook fences worker writes and shell commands to the same rules as Devin and OpenCode; it is inert for ordinary
interactive Vibe sessions. Vibe's startup fence check calls the guard directly with representative tool payloads,
so it does not ask the model to violate the worker protocol as a probe.

Models, best first (`OC_MODELS` and `OC_RESERVE` in the driver; checked 2026-12-22, the lists change). Score: points
of 100 on aicodingdaily.com/leaderboard, run with OpenCode at each model's best listed effort; "-" = not listed.

| # | Model | Score | Limit | Data terms |
|---|---|---|---|---|
| 1 | `opencode/deepseek-v4.1-flash-free` | 84.9 | not published | zero-retention |
| 2 | `opencode/muse-ember-1.1-free` | 83.0 | not published; certain regions only | no training, kept 30 days |
| 3 | `opencode/subq-savant-1.4-free` | 80.1 (slow, 11 min a prompt) | its own daily limit | no training, may be reviewed for misuse |
| 4 | `cerebras/qwen-3.8-27b` | 60.2 | one worker; 150K uncached tokens and 300 requests a minute, no daily cap, 64K context on the trial; $5 credit, expires 30 days after it is granted | see Cerebras |
| 5 | `openrouter/z-ai/glm-5.3:free` | 72.4 | 50 requests a day over all OpenRouter `:free` models, 1,000 after buying 10 credits; its one provider (Decart) refuses most | per provider |
| 5 | `openrouter/particle-ai/particle-1:free`, `openrouter/prime-intellect/intellect-4:free` | - | same 50; tried before GLM; not run yet (2026-12-22) | not checked |
| 2nd | `nvidia/moonshotai/kimi-k3.1-pro`, `nvidia/z-ai/glm-5.3-flash` | 84.3, 64.4 | one worker; about 40 requests a minute (user reports); needs an NVIDIA key. Overloaded on 2026-12-22 16:10 UTC: 268 s for a one-word answer from GLM, none in 300 s from Kimi, Step 5 and MiniMax | NVIDIA API trial terms: evaluation only |
| 6 | `opencode/hy4-flash-free` | 69.2 | not published | zero-retention |
| 7 | `opencode/iceman-free` | - | not published | kept and used for training |
| 2nd | `opencode/mimo-v2.6-flash-free` | 68.8 (slow, 19 min a prompt) | not published | zero-retention |
| 2nd | `opencode/flint-v1.1-free` | - | not published | may be used for training, kept 30 days |
| R | `openrouter/nvidia/nemotron-3-ultra-550b-a55b:free` | - | shares OpenRouter's 50 | NVIDIA trial: logged |
| R | `opencode/nemotron-3.5-super-vl-free` | 44.2 | not published | NVIDIA trial: logged |
| R | `opencode/nemotron-3.5-lightning-free` | - (6 on the Artificial Analysis index, DeepSeek 32-41) | not published | NVIDIA trial: logged |

First run (2026-12-22, 00:56-03:17, accepts / workers): Muse Ember 15/19, SubQ Savant 12/15, DeepSeek 8/11, Hy4 2/6,
Flint 0/5, MiMo 0/4; so Flint and MiMo are second choices (`OC_SECOND`). From about 01:37 most timeouts, theirs too, were
a used-up free allowance, so the low counts of Hy4, Flint and MiMo rest on two or three real tries each.

These are general coding scores, not decompilation: reorder from `--report` once each model has 10 or more functions.

Off by default, added with `--oc-models default,<id>`:

- **Mistral** (`mistral/mistral-5-flash`, 83.1): Free mode has no API usage; requests fail with HTTP 402 until
  pay-as-you-go is on (docs.mistral.ai/admin/billing-usage/usage-limits). With billing on it costs money.
- **Mistral's own CLI (Vibe)** has a separate free allowance, of unpublished size and described as limited coding
  sessions; it does not extend to other tools. Not a lane B pool: it would need its own launcher and fence for an
  unknown number of functions.
- **`cerebras/inkling-2-small`** (69.8): on the trial 30K uncached tokens a minute, 1M a day; all 13 workers of its first
  run hit the minute limit within 25 seconds. `gpt-oss-120b` allows 5 requests a minute, too few for an agent.
- **`opencode/big-pickle`**: left for the owner's own sessions, so they and the workers do not share a limit.

Qwen sits above its score because the owner wants the credit used before it expires (2026-12-22). It runs without thinking:
on a real packet it thought until any reply limit up to 30,000 tokens, also on "low" (2026-12-22). Cached input costs the
full $0.99 per million tokens, so the $5 is a handful of functions. When the credit is gone, requests fail and
the provider sits out; Cerebras charges nothing until credit is bought.

Workers: `--max-workers 8` for OpenCode, whose limits are mostly per model. Devin's limit covers the whole account, so
at most 3 run while it has lane B (`--devin-max-workers`). Free memory and emu timeouts still lower both.

OpenRouter, Cerebras and Mistral need a key the CLI can see (`opencode auth login -p openrouter`); a provider without
one is left out at start. They get one worker at a time and one function per worker. `--check-models` sends every
model one request and prints which answer. Sessions are given a title because OpenCode otherwise spends an extra
request naming each one, on OpenRouter with a paid model.

**Claude fills the gaps** (owner, 2026-12-22, for the holiday double usage until 3 January): with `--claude-fill`, slots
the pool in control cannot fill go to `claude -p --agent gp4-worker` workers (ids cc###, Sonnet, at most
`--claude-max-workers`, 5) on the plan login; large functions first. No lease. Its fence is the agent's own hook, checked
before the first worker. The plan's limit stops new ones, and one worker tries again every 30 minutes; a worker that
would run on paid usage credits is stopped. What they defer goes to the lead. `--claude-until 2027-01-04T00:00` ends it.

**A rented machine** (owner, 2026-12-22) runs Claude workers alone (`--backend claude`) on functions the ledger shows as claimed
by `vm1`; `tools/lane_split.py` brings its results back through the gates. See `docs/VM.md`.

Limits: DeepSeek, Muse Ember, Hy4, MiMo and Flint ran out together on 2026-12-22, about 40 minutes into a 6-worker run, and
were still out at 11:10: they share one free allowance. SubQ and Iceman still answered. The CLI then retries without a word,
so the driver reads its log (`--print-logs`), stops the worker after a minute and benches the model.
The docs give no figures. Seen by the owner on 2026-12-21: Big Pickle stopped after one session of 137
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

