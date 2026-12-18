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
| Functions of 48 bytes or less, with library/compiler triage | handoff | sonnet | Thief3's sonnet head band matched 93-97% at about 20-36K tokens per match; the laptop's 100% at 5.4K per accept |
| 49 to 256 bytes, C and asm tracks | handoff | sonnet | Thief3 main band 72-81% at about 71-105K; wave i 76.5K priced per accept at 256 or less |
| Over 256 bytes (Devin pool) | Devin session, `docs/DEVIN-TASKS.md` lane B | free SWE (cap 4 over 512, 8 at 257-512) -> free SWE at a higher reasoning level -> frontier on the Devin quota | SWE accepted 17 of 23 over 512 bytes (lane B, 2026-12-17); Claude cost 171.7K priced per accept at 257-512 and 436K over 512 (wave i) |
| Escalations up to 256 bytes, and Devin deferrals the lead lists | handoff | opus | one retry worker per function that failed its Sonnet cap or Devin's ladder |
| Input layouts, models, gate and tool fixes for deferred functions | Devin session, lane A | Fusion (frontier + swe) | layout and gate sub-agents cost 7.2M priced against 2.6M for wave g's 45 accepts (production 3) |
| Goals, names, audits, regress, export, commit, push | lead | opus | needs write access to `include/`, `specs/`, `prompts/` and git |

The Thief3 figures come from [docs/RESEARCH.md](RESEARCH.md); they are a guide, not a
promise for GP4.

## 2. Escalation ladder

Haiku is not used. Both trials of 48-byte-or-less functions favoured Sonnet: laptop
(`docs/laptop/SESSION-2026-12-07.md`) Haiku 11.2K tokens per accept at 60% against Sonnet
5.4K at 100%; desktop (`docs/SESSION-2026-12-07-desktop.md`, section 5) Haiku ~16.8K per accept
at 50% against Sonnet ~15.2K at 71%. The owner ruled Haiku out (`docs/OPTIMISATION-PLAN.md`).


1. **Twin script**, no tokens: `python tools/twin_retry.py --try`.
2. **sonnet**, upstream's caps: 5 head, 8 main and asm.
3. **opus**, cap 10.
4. **Defer** with blocker and needs. Layout authors act on the most-requested needs, then
   requeue to sonnet.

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

## 8. Three sessions (from 2026-12-17; split changed 2026-12-18)

History: from 2026-12-07 the laptop ran its own session on region R5; on 2026-12-08 `docs/OPTIMISATION-PLAN.md`
made the desktop compute and the laptop write proposals. On 2026-12-17 the owner added a Devin session on the
desktop. On 2026-12-18, after Devin's first pass, the split moved (`docs/SPEED-PLAN-2026-12-18.md`): Devin's own
SWE models are free in Devin Desktop and Devin CLI on the Pro, Max and Teams plans (Devin's model docs; the
owner checks the usage meter), and SWE accepted 17 of 23 functions over 512 bytes on its first run. So the
Devin pool now takes every function over 256 bytes, where 85% of the remaining code is and where Claude's cost
per accept is highest (wave i: 171.7K priced at 257-512 bytes, 436K over 512, against 76.5K at 256 or less).
The Claude limit is kept for the lead and the cheapest band. A Devin SWE worker costs only a slot on the PC.

| Session | Budget | Owns | Does not do |
|---|---|---|---|
| Desktop, Claude lead (`prompts/lead.md`) | Claude | the ledger and every lead-only command; wave freeze, sweeps, rulings, names, audits, export, checkpoints; Sonnet waves up to 256 bytes with one Opus retry; twins; Opus retries of Devin deferrals the lead chooses; the in-game steps with the owner | claims over 256 bytes; sub-agents for code fixes, models and layouts (they go on the list Devin reads) |
| Desktop, Devin (`docs/DEVIN-TASKS.md`) | Devin (SWE free; frontier models use the quota) | lane A: gate and tool fixes, stubs and COM models, layouts, adoption prep, phase 6 tooling, the phase 5 standalone build and the lifter (D5, D7, D8), each as a pull request from its own worktree; lane B: every function over 256 bytes as the second worker pool on the same ledger, plus addresses the lead lists | lead-only commands; edits to tracked files in the main checkout; claims of 256 bytes or less unless the lead lists them |
| Laptop (`docs/LAPTOP-TASKS.md`) | Devin CLI with SWE for model work; Claude only as a fallback | L7 scripts after each export; L10-L12 judgement lists and headers by pull request | the ledger, builds, workers; a Claude session unless a Devin result was rejected |

How the three run at the same time:

- **Ledger.** One, on the desktop. Claims are atomic and leased, and the two worker pools are disjoint by size
  (`--max-size 256` against `--min-size 257`), so they never want the same function. The laptop reads only the
  committed `progress/` export.
- **Files.** Each session writes its own paths: the lead the main checkout, Devin its worktree and
  `build/scratch/`, the laptop its fence. They meet in pull requests into `main`.
- **Frozen rules.** A wave's gates, headers, prompts and hooks do not change while it runs. Devin's and the
  laptop's pull requests may merge into `main` at any time, but the lead brings `main` into the main checkout
  only at a checkpoint, Devin's pull requests first.
- **The machine.** Budget by free memory and INCONCLUSIVE verdicts, not by a fixed count: Devin 4 workers and
  Claude up to 6 in flight normally, Devin 6 when no Claude wave runs, one fewer of each while free memory is
  under 3 GB or 2 or more INCONCLUSIVE verdicts came in the last hour; none during an in-game step
  (`state/INGAME`), a stop (`state/STOP`) or the nightly (`build/nightly/RUNNING`). Table in
  `docs/DEVIN-TASKS.md`.
- **The Claude limit.** It goes to the lead and to waves of 256 bytes or less. The laptop's model work runs on
  Devin CLI. When the limit stops the lead, Devin's lanes keep the desktop busy (6 workers), and the lead resumes
  with a sweep, which shows Devin's workers by their `dv` ids.
- **Measures.** `tools/token_report.py` counts the Claude transcripts: priced tokens per accept per band. Devin's
  SWE workers are measured in accepts per worker-hour, and its frontier workers in quota per accept
  (`docs/DEVIN-TASKS.md` D11). A band moves between the pools when the other accepts it for less of the scarce
  resource: the Claude limit first, then the PC's worker slots.
- **Pilot.** Devin takes one batch of 30 functions of 49-256 bytes from a list the lead writes under "For Devin".
  At 70% accepted or better, Devin takes those bands too and Claude workers become an escalation tier.
