# Plan, 19 December 2026: Devin first, headless, around the clock

Owner request (2026-12-19): SWE uses no plan usage (owner checked the meter), Fusion does even though it hands work
to SWE. Review how the split ran since `docs/SPEED-PLAN-2026-12-18.md` and change whatever speeds up the
decompilation. This note is the evidence and the plan. The rules are in `docs/WORKLOAD.md` section 8,
`docs/DEVIN-TASKS.md`, `prompts/lead.md`, `AGENTS.md` and `docs/HANDOFF.md`. The new tool is
`tools/laneb_driver.py`.

## 1. Summary

The 18 December split roughly tripled the pace: about 92 accepts a day over 17-19 Dec, against 31 a day before.
But the free pool did a small part of it. Devin's SWE workers accept more often than Claude's (84% against
80%), at no cost, and found no function their free ladder could not finish once the blockers were set aside.
**Yet lane B ran for only about 5 worker-hours in two days.** An interactive Devin session had to launch each
worker, and it stopped overnight after one connection error until the owner resumed it. Meanwhile Claude did
most of the accepts and stood still at its usage limit again.

So the plan is now:

1. **Run lane B headless, with no orchestrating session.** `tools/laneb_driver.py` launches each worker as its own
   `devin -p --model swe` process, keeps 6 in flight (2 to 8, by free memory and load), works through the
   claim order, gives each deferral one free `swe-2-1-max` pass, releases the claims of a worker that dies and
   retries it once, and stops by itself for in-game steps, the nightly and `state/STOP`. Nobody has to watch it.
2. **Devin takes every size.** The 49-256 pilot passed (16 of 17 attempted functions accepted; the threshold was
   70%). Claude workers become the escalation tier: Opus retries of what the free ladder defers. No more Claude
   waves.
3. **No paid model on the Devin side.** SWE and SWE Max only, in every Devin session (lane B, lane A, laptop).
   No Fusion, no frontier profiles, unless the owner asks for them for a named job.
4. **More free engineering.** Lane A splits into two sessions on disjoint lists, and a new lane C writes the
   specs and layouts that the weak passes, the zero-coverage functions and the accepted-runtime set need.
5. **Shorter nightly pauses.** Fingerprint-changing merges every second day, and a finer regress fingerprint (D14),
   so the nightly's 5.6-hour full regress, which stops lane B, stops happening every night.

With the pool running about 20 hours a day at the measured 3.1 accepts per worker-hour, the 1,693 functions to do
take roughly two weeks, even at half that rate (section 5).

## 2. What happened, 17-19 December

Ledger, export of 17 Dec against the export of 19 Dec 18:08 (`docs/STATE.md`):

| | 17 Dec | 19 Dec | Change |
|---|---|---|---|
| accepted | 6,161 | 6,344 | +183 |
| accepted-runtime | 324 | 320 | -4 |
| deferred | 161 | 175 | +14 |
| todo | 1,891 | 1,693 | -198 |
| game code bytes accepted | 35.9% | 39.1% | +3.2 points |

Todo by size now: 161 of 48 bytes or less, 297 of 49-128, 466 of 129-256, 322 of 257-512, 447 over 512.

### Claude: wave j (`docs/SESSION-2026-12-18-desktop-p6.md`, section 5)

126 functions accepted, all 256 bytes or less; Opus retries accepted 10 of 12. Cost: 13.95M priced tokens with
the lead, 139.5K per accept (Sonnet workers 90.8K, Opus retries 169.7K, lead 29.5K). The 5-hour usage limit stopped
the wave on 18 Dec at about 10:25, until the next day; seven workers ended without a summary.

### Devin lane B (`docs/devin/SESSION-2026-12-18-laneb.md`, `docs/SESSION-2026-12-19-desktop-p7.md`)

| Measure | Value |
|---|---|
| Workers that completed (dv024-dv043, one function each) | 19 |
| Accepted | 16 (one accepted-runtime), 84% |
| Deferred | 3, all blockers rather than model failures: a coverage waiver, an input layout, a harness limit (more than 6 stack arguments) |
| Accepts per worker-hour | about 3.1 (3.0 on 18 Dec, 3.4 on 19 Dec) |
| Worker wall time | 1.5 to 56 minutes, most under 20 |
| INCONCLUSIVE verdicts | 0 |
| Frontier escalations needed | 0 (both ladder retries accepted on free SWE) |
| Total worker time over two days | about 5.2 hours |
| 49-256 pilot (dv044-dv049) | of the 30 listed: 15 accepted, 1 accepted-runtime, 1 deferred, 13 not yet tried |

Lane B lost most of the two days to things around the workers rather than to the workers:

- The 18 Dec 03:00 full regress ran until 08:39 (20,205 s), and it predated the `RUNNING` marker.
- A connection error on dv038 stopped the interactive session, which waited overnight for the owner.
- Every launch, replacement and recovery went through the session's own model turns, and it ran 4 to 6 workers
  only while someone was there.

### Devin lane A and the laptop

Lane A merged nine pull requests in two days (#88, #90, #91, #93, #97-#100, #102), for example:

- the uninitialised-stack gate fix, the texture lock model and the DirectPlay model;
- library-call liveness;
- the D10 profiles and the D12 laptop guard role.

It also found a real bug in an accepted function (0x005d42c0 never advanced its cursor). Its list is still long:
items 1-23 of the p6 and p7 notes.

The laptop ran sessions 29-33, and 12 of its class headers were adopted at checkpoint 9. The phase 6 batch then
re-accepted 111 of 143 functions with the adopted types.

## 3. The new split

| Session | Model | Does |
|---|---|---|
| Desktop, lane B: `tools/laneb_driver.py` (no chat session) | SWE, then SWE Max (free) | every function, every size, in the claim order below; about 6 workers in flight around the clock |
| Desktop, lane A1 (Devin, worktree `../ogp4-devin`) | SWE Max (free) | gate, harness and oracle items |
| Desktop, lane A2 (Devin, worktree `../ogp4-devin2`) | SWE Max (free) | COM and Win32 models, stubs, `layout_gen`, tooling |
| Desktop, lane C (Devin, worktree `../ogp4-devinc`) | SWE Max (free) | specs and layouts by pull request: strengthen requests, the 50 zero-coverage functions, accepted-runtime functions that could run at T1 |
| Desktop, Claude lead | Opus | daily checkpoint, rulings and waivers, names, audits, re-verify batches, and Opus retries of functions the free ladder deferred |
| Laptop (Devin CLI) | SWE (free) | L10, L12, L11 as now, one session after another |

### Lane B claim order (`tools/laneb_driver.py`, `bands()`)

Functions whose callees are all done come first, so each worker verifies against accepted callees:

1. `--min-size 513 --callees-done --capture-first`, CAP 4
2. `--min-size 257 --max-size 512 --callees-done`, CAP 8
3. `--max-size 256 --callees-done`, N 3, COUNT 3, CAP 8
4. The same three without `--callees-done` (bands 4-6)
5. Bands 1-6 again with `--goal ''` once the active goal is empty for them

A band whose worker finds nothing to claim rests for 30 minutes.

### Ladder

All of it is free except the last step:

1. First pass on SWE at the band's cap.
2. One SWE Max pass (`--addr`, CAP 10), queued by the driver as soon as the first pass defers. It holds at most a
   third of the slots.
3. "For the lead" in `build/laneb/report.md`. The lead picks a Claude Opus retry (wave j: 10 of 12 accepted),
   writes the need on the lane A or lane C list, or rules.

`gp4-worker-big` (Opus) and `gp4-worker-big-gpt` stay in `.devin/agents/`, but no lane uses them: they spend Devin
quota and found nothing to do.

### The machine (Ryzen 5 2600, 16 GB)

The driver starts at 6 workers and checks every 10 minutes. It goes one lower when free memory is under 3 GB or
two emu wall-clock timeouts came in the last hour, and one higher (up to 8) when memory is at 4.5 GB or more and
there were no timeouts. It never launches with under 2.5 GB free. The lane A and C sessions' probes and the lead's
re-verify batches use the same memory, so the driver adapts to them without its own rule. Under `state/INGAME`,
`build/nightly/RUNNING` or `state/STOP` it launches nothing, and running workers finish.

### Checkpoints

Once a day, in the evening, before the nightly:

- the driver's accepts, which sit untracked in the main checkout, are committed;
- lane A, lane C and laptop pull requests are merged;
- names come from the driver's report (`name_batch`);
- one Opus retry batch runs.

Pull requests that change `gp4re/`, `config/` or the runtime move every regress fingerprint, which makes the next
nightly a full 5.6-hour regress with lane B stopped. They merge every second day, together, until D14 lands.

## 4. Changes in this pull request

- `tools/laneb_driver.py` (new) with `tests/test_laneb_driver.py` (9 tests against a fake `devin`):
  - claim order and band rests;
  - the free ladder;
  - crash recovery with `work release`;
  - the fence check (stops if the hooks do not run under `devin -p`, or if `devin` returns nothing);
  - the markers and the memory budget;
  - `--report`, which gives the D11 measures, the "For the lead" list, names as `name_batch` input, and idioms.
- `docs/WORKLOAD.md` (sections 1, 2 and 8), `docs/DEVIN-TASKS.md` (lane B by the driver, lane A1/A2, lane C,
  D13-D17, the budget), `prompts/lead.md` (no waves; escalation and checkpoint duties), `AGENTS.md`,
  `docs/HANDOFF.md`, the `.devin/agents` descriptions, and the "Now" lines of `docs/STATE.in.md`/`STATE.md`
  (the p6/p7 items split into A1, A2 and C).
- The laptop's files are not touched (they are its own). It already runs on Devin CLI, and its rules stand.

## 5. Projection, and what could stop it

Measured: 3.1 accepts per worker-hour on functions over 256 bytes, with 4-6 workers. Smaller functions run three
to a worker. At 6 workers for 20 hours a day (full nightlies every second day), the pool has about 120 worker-hours
a day, which gives:

- about 370 accepts a day at the measured rate;
- about 185 at half that rate (contention, harder leftovers);
- 1,693 todo in about 9 days at half rate.

The real ceiling is the share that defers on blockers rather than on the model (3 of 19 in lane B). Those go to
lane A and lane C, which are free, but they need the lead to merge and re-verify. Expect a tail of a few hundred
functions to take longer: deferred, accepted-runtime (they need T1 models or the in-game T2 run), and the
renderer's COM-heavy code.

Things that would change the plan:

- **The fence check fails.** The PreToolUse hook may not run under `devin -p`, which the docs do not say. Then run
  the driver with `--permission-mode normal` and a Devin `permissions` allow-list (only
  `gp4re work claim|show|probe|try|defer`, and writes under `build/scratch/`). Under `-p`, a denied call is
  skipped and the run continues. Item D13 tests this either way.
- **The meter starts counting SWE.** Then go back to the 18 Dec split, with Claude for 256 bytes or less.
- **Workers contend for CPU or memory.** The driver backs off by itself. If emu timeouts still appear, lower
  `--max-workers`.

## 6. For the owner

1. Merge this pull request at the next checkpoint (it changes no gate code, so the regress fingerprints stay).
2. On the desktop, in a terminal in the main checkout: `devin auth status` (log in if needed), then
   `.venv\Scripts\python.exe tools\laneb_driver.py`. Leave it running; `state\STOP` ends it after the running
   workers. Close the interactive lane B Devin session first, or give it `state\STOP`, so two pools do not run.
3. Set every Devin session's model to SWE-2.1 (lane A sessions at Max). Do not choose Fusion.
4. In the model picker, check whether SWE-2.1 Ultrafast is also free. If it is, D16 tries it as the first-pass
   model (`--model <id>`), because a faster model shortens every worker's wall time.

## 7. grandprixgames.org

No new source is needed for speed now. The work is limited by worker hours and harness blockers, not by
information, and GP4 Memory Access, its patch database and the mod DLLs were already mined (L6). Please do not
put your password in a chat or a file. If a renderer or file-format question later needs the forum, sign in to
the site in your own Chrome and ask for a look through Claude in Chrome. The session stays yours.
