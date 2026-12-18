# Speed plan, 18 December 2026: from about 31 accepts a day toward 100%

Owner request (2026-12-18): review the three-session split (Claude lead on the desktop, Devin on the desktop, Claude
on the laptop) after Devin's first pass, look for tools that speed up accepts, look again for Grand Prix community
tools (GP2 Revival and others), and change the split to reach 100% quickly. This note is the evidence and the plan;
`docs/WORKLOAD.md` section 8, `docs/DEVIN-TASKS.md`, `prompts/lead.md`, `docs/HANDOFF.md`, `AGENTS.md` and the
`.devin/agents/` profiles carry the rules.

## 1. Summary

At the pace of the last seven days (5,942 accepted on 10 Dec, 6,161 on 17 Dec: about 31 a day), the 1,891
functions still to do take about two months. Two facts change that:

1. **Devin's own SWE models cost nothing on the desktop.** Devin's model page says SWE-2 and SWE-2.1 are free
   with no end date in Devin Desktop and Devin CLI on the Pro, Max and Teams plans (the two-at-a-time limit of
   "Free mode" is for Devin's cloud sessions). Devin's first big-lane run on SWE accepted 17 of 23 functions over
   512 bytes (74%). The same band on Claude Opus cost 436K priced tokens per accept (wave i). So the only cost of a
   Devin SWE worker is a slot on the desktop's CPU.
2. **85% of the code still to do is in functions over 256 bytes**: 815 functions, 802K of the 944K bytes left. The
   byte measure (35.9% today) only moves when these are done, and Claude's cost per accept is highest there (172K
   priced at 257-512 bytes, 436K over 512).

The new split, in one line each:

| Session | Takes | Model ladder |
|---|---|---|
| Devin, desktop (lane B) | **every function over 256 bytes** (was: over 512), callees-done and captured states first, then the rest | free SWE (cap 4, or 8 at 257-512) -> free SWE again at a higher reasoning level -> frontier on the Devin quota (cap 10) |
| Devin, desktop (lane A) | engineering, as before, plus D7-D11 below (the lifter evaluation, nightly change, profile fixes, measurement) | Fusion |
| Claude lead, desktop | the ledger, rulings, sweeps, names, checkpoints; Sonnet waves **up to 256 bytes** (its cheapest band, 76.5K priced per accept); Opus retries the lead lists | Sonnet -> Opus |
| Laptop | its scripts as now; its model work (L10-L12) on **Devin CLI with SWE**, not Claude | SWE -> Claude only if a result is rejected |

With Devin at 4 workers around the clock and Claude spending only on 256 bytes or less, the to-do list clears in
about two weeks instead of two months (section 6, assumptions stated there).

## 2. Where things stand (export of 17 Dec, `progress/`)

| State | Functions | Bytes |
|---|---|---|
| accepted | 6,161 | 590.5K |
| accepted-runtime | 324 | 24.0K |
| deferred | 161 | 26.2K |
| to do | 1,891 | 943.8K |
| game code total (with excluded) | | 1,712.4K; 35.9% accepted |

To do by size, computed from `progress/functions.tsv` and `progress/ledger.txt`:

| Size | Functions | Bytes | Of the bytes left |
|---|---|---|---|
| 0-48 | 161 | 3.7K | 0.4% |
| 49-128 | 325 | 29.7K | 3.1% |
| 129-256 | 590 | 108.3K | 11.5% |
| 257-512 | 323 | 113.8K | 12.1% |
| over 512 | 492 | 688.3K | 72.9% |

R2 (the renderer) holds 1,074 of the 1,891 (387 over 512 bytes), R3 415, R5 397, R1 5.

## 3. How the three-session split did (16-17 December)

**Claude, wave i** (`docs/waves/wave-i.md`, priced = input-equivalent tokens):

| Band | Workers | Accepted | Deferred | Priced per accept |
|---|---|---|---|---|
| Opus, over 512 | 10 | 8 (3 runtime) | 2 | 436K |
| Sonnet, 256 or less (COUNT 3) | 9 | 21 (5 runtime) | 6 | 76.5K |
| Sonnet, 257-512 | 6 | 8 | 4 | 171.7K |
| Lead | - | - | - | 41K over 37 accepts |

37 accepts in about an hour, 8.0M priced tokens, 216K per accept with the lead. The same session had already
stood still for 2.5 hours at the usage limit (15:10-17:40). The Claude limit, not the PC, set the pace.

**Devin, lane A** (`docs/devin/SESSION-2026-12-17.md`, `-2.md`): D0 (worker fence), D1 (DirectSound `Lock`), D2
(registry stubs, the zero-coverage gate fix, the `work defer` guard), D4 (phase 6 tool, 143/143 files dry-run),
then PR #80 (enumeration callbacks, MenuInput stubs, CRT `FILE*` layouts) and PR #81 (the gp4lift bridge and
dispatcher). Each came with tests and real-GP4 probes. This lane works well as designed; keep it.

**Devin, lane B** (`docs/devin/SESSION-2026-12-17-laneb.md`): 23 workers, one function each, over 512 bytes:
**17 accepted (74%)**, including `0x0047bd90`, which a Claude big-lane worker had deferred at its turn cap. Four
problems held it back:

| Problem | Effect | Fix (item) |
|---|---|---|
| `.devin/agents/` profiles did not register (they load at session start, and the branch lacked them) | workers ran on `subagent_general` (SWE-2 High); no frontier escalation ran at all | start the lane B session after the profiles are in `main`; check the subagent list first (D10) |
| The `.devin/hooks.v1.json` fence was not in the checkout | workers fenced by prompt only (every `git status` was clean) | merged with D0; check it blocks once (D0 live check) |
| At most 2 workers in flight; 20-60 minutes each | about 2 accepts an hour | 4 workers by default, 6 when no Claude wave runs (machine budget below) |
| Cost per accept not metered | no D6 numbers | SWE is free; measure accepts per worker-hour and quota per frontier accept instead (D11) |

The lane B note also found five gate-verified idioms (a `noinline` trampoline for caller-owned stack writes,
the `fcom` mask `0x500`, `fst` versus `fstp`, `; comfail=off`, `ptr` rather than `nptr` where the original
dereferences unconditionally). They belong in `prompts/modules/` at the next checkpoint (the lead's file).

## 4. The split, in detail

### Lane boundaries

The two worker pools stay disjoint by size, so they never want the same function: Claude claims carry
`--max-size 256`, Devin claims `--min-size 257`. Devin claims in this order, moving down the list only when the
one above returns `"empty": true`:

1. `--min-size 257 --callees-done --capture-first` (callee contracts in the packet, real states to verify on)
2. `--min-size 257 --callees-done`
3. `--min-size 257` (callees not yet done are called through their original addresses, AGENTS.md rule 6)
4. the same three with `--goal ''` once the active goal has none left

Claude keeps the head and small bands (`--max-size 256`), twins, and Opus retries of its own Sonnet failures.
Functions of 257-512 bytes that a Claude wave already claimed finish where they are.

### Model ladders

- **Devin**: `gp4-worker` (free SWE) at cap 4 over 512 bytes, cap 8 at 257-512; a function it defers gets a
  second free pass at the highest SWE reasoning level once that profile exists (D10); then one frontier pass on
  the Devin quota (`gp4-worker-big`, cap 10). Only then does it go to the lead, who may list it for a Claude Opus
  retry. Measure the frontier step: if the second free pass accepts as often, drop the paid step.
- **Claude**: Sonnet first (head and small bands), one Opus retry, then defer. No Claude big lane.
- **Pilot, Devin on 256 bytes or less**: one Devin batch of 30 functions of 49-256 bytes from a list the lead
  writes under "For Devin". If SWE accepts 70% or more, Devin takes those bands too and Claude workers become an
  escalation tier for what SWE fails. Claude then spends its limit only on the lead and on hard functions.

### Machine budget (Ryzen 5 2600: 6 cores, 12 threads, 16 GB)

A try compiles and emulates on one core; a worker spends most of its time waiting on its model. The signals
that the PC is full are free memory and INCONCLUSIVE (wall-clock) verdicts, so the budget follows them, not a
fixed count:

| Situation | Devin workers | Claude workers in flight |
|---|---|---|
| Normal | 4 | up to 6 |
| No Claude wave (limit reached, or closed) | 6 | 0 |
| Free memory under 3 GB, or 2 or more INCONCLUSIVE verdicts in the last hour | one fewer per check, down to 2 | one fewer per check |
| `state/INGAME` or `state/STOP` exists | none | none |
| The nightly is running (`build/nightly/RUNNING` exists) | none | none |

The nightly now runs a full regress on Sundays and `regress --changed` on other nights (D9, done in this pull
request). A night after a checkpoint that changed `gp4re/` or `config/` is still a full run, since every
fingerprint changes; on other nights it is a few minutes, and Devin's pause shrinks from a fixed 02:45-07:45 to
the time the nightly actually runs.

### Laptop

Its scripts (L7) run as now. Its model work (L10 renderer headers, L11 phase 6 items, L12 provisional names) moves
to Devin CLI, which runs on Linux and uses the free SWE models; a Claude session on the laptop is used only when a
Devin result fails `check_types` or the lead rejects it. That returns the laptop's share of the Claude limit to the
desktop's waves. The laptop's rules (no ledger, no builds, proposals by pull request) do not change.

One catch: Devin CLI loads the repository's `.devin/hooks.v1.json`, and its guard (`tools/hooks/guard.py --devin`)
fences an ordinary checkout to `build/scratch/`, which would block every proposal file. It lets a linked git
worktree through. So the laptop runs Devin from a worktree (`git worktree add ../ogp4-laptop -b
checkpoint/laptop-<topic>-<nn> origin/main`), one per session, and keeps to its fence table by the written rules,
as its Claude sessions did. A `--role laptop` for the guard, keyed on an environment variable, would enforce that
table (D12).

### The lead

- Wave mechanics stay as written (freeze, launch, sweep). The lead's 41K priced per accept is mostly reading
  results; with Claude waves now only 256 bytes or less, waves are larger and the lead's share per accept falls.
- Devin's "For the lead" lines (requeues, names, rulings) are handled once per checkpoint, in one batch.
- At the next checkpoint: merge PR #80, #81 and this one; fold the lane B idioms into `prompts/modules/`; write
  the 30-function pilot list under "For Devin".

## 5. Tools found

### Static recompilers for 32-bit Windows games (relevant to `gp4lift`, D5)

Several open projects now lift 32-bit x86 Windows executables to C, one function per original function. Devin
is building `gp4lift` from scratch (`docs/LIFT_DESIGN.md`; bridge and dispatcher in PR #81). Before items 5-6
(decoder, CFG, emitter), check whether one of these saves weeks:

| Project | Licence | What it offers GP4 |
|---|---|---|
| [pcrecomp](https://github.com/sp00nznet/pcrecomp) (sp00nznet) | MIT | PE/NE/LE analysers and an x86-to-C lifter (`lift32`); used for Need for Speed Underground (2003, MSVC era), Red Alert 2, Tiberian Sun, Theme Park, Shadows of the Empire, Hover! ([Recompendium](https://recompendium.com/en/tool/pcrecomp/)) |
| [x86-recomp-lifter](https://github.com/Plastiquewind/x86-recomp-lifter) (Plastiquewind) | GPL-3.0 (pcrecomp parts MIT) | a checked lift on pcrecomp that rejects bodies it cannot lift exactly; MSVC function discovery from vtable slots and padding gaps; x87 stack in C locals with bit-identical results; call-boundary register and flag liveness "for exact host replacements of lifted bodies" |
| [SwARc](https://github.com/JTM-rootstorm/x86recomp) | see repo | a recompiled scaffold whose code is replaced piece by piece with hand-written C++: the model of phase 5 |
| [AntiStatic Recomp Toolkit](https://github.com/AntAir267/AntiStatic-Recomp-Toolkit), [wraitii/recomp-toolkit](https://github.com/wraitii/recomp-toolkit) | see repos | x86-to-C translators with Win32 runtimes for 2000-2010 PC games |

Item D7 (Devin, lane A): two days, no more. Run pcrecomp's `lift32` (MIT, so it may be vendored) on 20 accepted R1
and R3 functions, wrap each lifted body in the try harness, and run the emu gate. Compare against the gp4lift
invariants (I1-I6). Then decide: adopt its decoder and CFG under gp4lift's emitter, or carry on as designed.
x86-recomp-lifter is GPL-3.0: run it as an outside tool or read it for ideas; do not copy its code into this
MIT repository.

Item D8: once a lifter passes the emu gate on a function, `work show` adds the lifted C for functions over 256
bytes as a reference beside the Ghidra pseudocode. Lifted C has exact flag and x87 semantics, the details that
most often cost a worker its attempts (the lane B idioms above are examples).

No new Claude Code feature changes the picture since the 10 December review. No Claude skill does more than
the repository's own loop.

### Grand Prix community (new since 10 December)

| Source | What it is | Use |
|---|---|---|
| [GP2 Revival](https://gp2rev.com/) and GP4 Revival (Andrew Reid, [Patreon](https://www.patreon.com/cw/gp2revival)) | GP2 Revival is a static recompile of Grand Prix 2's `game.exe` with a new GPU renderer, and it already loads GP4 car and track packs. A GP4 port to the same engine is under way, with a first look published. Free modding tools are promised, including a Blender tool for GP2 and GP4 cars and tracks | His GP4 port must read GP4's car, track and texture formats, which name R2's loader functions. Worth a polite contact (owner), and worth parsing the Blender tool's format code when it ships |
| x86GP2 (Roberto Remedio, [GP2 forum](https://grandprix2.de/gp2forum/viewtopic.php?p=37956)) | a native Windows port of the DOS Grand Prix 2 | different binary and era; physics lineage only. Low value |
| Geoff Crammond Racing 4 dev log 2 ([Overtake](https://www.overtake.gg/news/microprose-reveals-built-in-mod-manager-for-grand-prix-4-remaster-in-dev-log-2.5088/)) | the official remaster gets an in-game mod manager covering liveries, names, portraits, helmets and telemetry plugins | no code to use; the publishing question stays open (`docs/HANDOFF.md`) |
| [decomp-grandprix4](https://github.com/leighrobertabbott/decomp-grandprix4) (upstream) | public; last commit 23 October 2026 (`d71cbd4`, 5,669 verified), the commit this fork started from | nothing new to import |

GP4 Memory Access, its patch database, Folder Extender and the mod DLLs were mined by the laptop (L6:
`docs/names/proposed-community.tsv`, 77 rows; `docs/names/community-sites.tsv`, 1,372 sites).

## 6. Projection

Assumptions: Devin lane B keeps lane B's first-run rate per worker (17 accepts from 23 one-function workers of
20-60 minutes, about 1.1 accepts per worker-hour) and runs 4 workers for 20 hours a day; Claude runs two waves a
day of about 25 Sonnet workers on 256 bytes or less at wave i's accept rate (21 accepts from 9 workers). These are
first measurements, not promises; re-measure after one week (D11 and `tools/token_report.py`).

| Pool | Functions | Rate | Days |
|---|---|---|---|
| Devin, over 256 bytes | 815 | about 90 accepts a day (4 x 20 h x 1.1) | about 9, plus escalations |
| Claude, 256 bytes or less | 1,076 | about 110 accepts a day (2 waves x about 55) | about 10 |

Then the tail: 161 deferred (most are 128 bytes or less and wait on rulings or models, lane A's D2), 324
accepted-runtime (they need the in-game T2 run), and whatever both ladders defer. If the Devin pilot on 256 bytes
or less passes, the Claude column shrinks and the lead's limit goes to rulings and hard functions.

## 7. Done in this pull request, and what is left

Done:

- `docs/WORKLOAD.md` (sections 1 and 8), `docs/DEVIN-TASKS.md`, `prompts/lead.md`, `AGENTS.md`, `docs/HANDOFF.md`,
  `docs/LAPTOP-TASKS.md` (standing rule 1), `.devin/agents/gp4-worker.md` and `gp4-worker-big.md`: the 256-byte
  boundary, the ladders, the machine budget, the laptop on Devin CLI.
- `tools/wave_freeze.py` and the `.claude/agents/gp4-worker-big.md` it generates: the Claude Opus worker is now the
  retry for Devin deferrals the lead picks. This changes the freeze digest, so merge at a checkpoint, not mid-wave.
- `tools/nightly.py` (D9): full regress on Sundays or with `--full`, `regress --changed` on other nights; writes
  `build/nightly/RUNNING` while it runs and removes it at the end.
- `docs/RESEARCH.md`: the recompilers and community sources above.

For the owner:

1. Check in Devin Desktop's usage meter that SWE models show as free on your plan, and say which plan it is (Pro
   or Max). The free-model claim above rests on Devin's documentation, not on a measured bill.
2. After this pull request and #80/#81 are in `main`, start a new Devin lane B session from the main checkout so
   the `.devin/agents/` profiles register; its first step is to confirm `gp4-worker` is in the subagent list.
3. On the laptop: install Devin CLI (`curl -fsSL https://cli.devin.ai/install.sh | bash`) for L10-L12, and start
   each session from a linked worktree (section 4, "Laptop").
4. Optional: contact Andrew Reid (GP4 Revival) about GP4's car and track formats.

For Devin (lane A, `docs/DEVIN-TASKS.md`): D7 lifter evaluation, D8 lifted reference in packets, D10 profiles
(the exact model strings for the higher SWE reasoning level and a GPT frontier profile), D11 measurement, D12 a
laptop role for the guard.

For the lead: the checkpoint items in section 4 ("The lead").
