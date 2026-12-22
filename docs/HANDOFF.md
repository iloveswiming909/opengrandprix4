# Handoff (current state only)

Start from `docs/STATE.md` (printed at session start; counts, goal, open decisions, next step).
Then `AGENTS.md`; the lead also `prompts/lead.md`. Dated history, landed PRs and finished items:
`docs/archive/HANDOFF-history.md`. Read session notes one section at a time, only when a step needs one.

## Machines

| Machine | Role | Toolchain | Limits |
|---|---|---|---|
| Windows PC: Ryzen 5 2600, 16 GB, Windows 11 | main; holds the single ledger, runs every build, try, regress, lane B worker and in-game step | MSVC 19.44 (reference); tools with `.venv\Scripts\python.exe` | regress `--jobs 4` |
| Same PC, Devin lane B: `tools/laneb_driver.py` | every function, every size: headless `devin -p` workers on free SWE, then SWE Max (`docs/DEVIN-TASKS.md`) | the main checkout's toolchain | 6 workers, 2-8 by free memory and emu timeouts; none in-game, at a checkpoint merge, or while the nightly runs |
| Same PC, Devin lanes A1, A2, C | engineering and specs by pull request from worktrees `../ogp4-devin`, `../ogp4-devin2`, `../ogp4-devinc`, on SWE Max (no Fusion) | each worktree's own | unit tests and probes only |
| Linux Mint laptop, 4 GB | proposals only (types, names, boundary evidence) by PR; no workers; model work on Devin CLI (free SWE), Claude only as a fallback | MSVC 19.52 under Wine | `--jobs 1`, batches of 50 |

`state/gp4re.sqlite` is not in git; copy it with its `-wal`/`-shm` (Claude Code closed) when
switching machines. Backups: `state/backups/`.

## Standing rules

- Desktop never edits the laptop's paths (`include/gp4/types/proposed/`, `docs/names/`, `docs/types/`,
  `docs/laptop/`, `docs/t3/`, `tools/t3/`, `tools/laptop_*.py`, `docs/LAPTOP-TASKS.md`); it adopts them
  into its own paths at checkpoints, and answers laptop requests only under `## Desktop answers` in
  `docs/laptop/REQUESTS.md`.
- The Claude usage limit is the scarce budget: count tokens with `tools/token_report.py` (N2). The lead spends it
  on checkpoints, rulings, audits and Opus retries of the driver's deferrals. Every function, and every code fix,
  model, layout and spec, is Devin's, on SWE models that use no plan usage (`docs/WORKLOAD.md` section 8,
  `docs/PLAN-2026-12-19-devin-first.md`). No Devin session uses Fusion or a frontier model without the owner's go.
- The lead's lists for Devin are two sections of the session note: "Next checkpoint" (fixes, models, layouts)
  and "For Devin" (addresses it may claim with `--addr`). Devin's requests are "For the lead" in
  `docs/devin/SESSION-*.md` (lanes A and C) and in `build/laneb/report.md` (lane B, from
  `tools/laneb_driver.py --report`). Neither session edits the other's files.
- At a checkpoint the lead merges `origin/main` into its branch first (Devin's pull requests, then the
  laptop's), then freezes the next wave. Never mid-wave: it breaks the freeze.
- `state/INGAME` exists while the owner runs an in-game step and while the lead merges at a checkpoint: the
  lead creates it before and removes it after; Devin's workers stop while it is there.
- Gates, lint and prompts are frozen for the length of a wave (N3): record `tools/wave_freeze.py`'s
  fingerprint at the start; rules found mid-wave go on the session note's "next checkpoint" list.
- Lead calls are made by written rule and recorded (rulings tsv files, STATE.md "for weekly review");
  the owner is asked only about steps that cannot be undone. Deleting anything in `build/captures/` needs the owner.
- Goal (2026-12-08): behaviourally exact, readable source; byte matching (T3) dropped. Function ID
  databases not wanted.
- Nightly: Windows task "GP4RE nightly", 03:00, `tools/nightly.cmd` (regress: full on Sundays or with `--full`,
  `--changed` on other nights, oldest check first, stopping after 4 h; Ghidra re-export; probe). `build/nightly/RUNNING` exists while it runs.
- Regress: `tools/regress_batch.py` (resumable, `--rss`); 4 jobs safe (one R3 function near
  `0x5378xx`-`0x5384xx` peaks at 4.3 GB).

## Open gaps

1. **GP4 needs a CD drive** (`0x004d17c0` looks for `sound\PC\tk1.st1` on D: onward). Every in-game step
   needs it; a mounted image of the owner's CD is the plan (checklist in STATE.md).
2. **Sound crash in capture runs** at `0x005ad79a`/`0x005ad919` (DirectSound buffer used after its slot was
   cleared; follows snapshot cost). Plan: sound off for capture runs (`runtime launch --no-sound`).
3. Game froze on pause in c1c_3 (snapshots off, no fault). Unexplained.
4. Disk: about 14 GB free on C: (floor 5 GB). `build/captures/` holds t1r1, t1r2, c1b, c1b_2, c1c, c1c_2, c1d.
5. Derive times out on some parents (`0x40ce15` at tick 0, the `0x44054e` chain).
6. 90 older accepts break today's readability rules: the phase 6 list.
7. M3 (hooks-off vs hooks-on AI race) not run: needs the owner at the PC; walkthrough in
   `docs/SESSION-2026-12-10-desktop.md` Q7.
8. `0x005acad0` inconclusive (1 of 185 cases faults in the original at `0x5dc535`): bound its spec.
9. `0x0054defe` needs a runtime primitive that pushes the caller's frame, or a shared-epilogue ruling.
10. Ask upstream for its ledger's replay records (`best` field) and `build/captures/`.

## Never

Change ledger states because of regress alone (rulings go through a written rule); push to `main`
(branches and PRs only); write inside `Grand-Prix-4/`.
