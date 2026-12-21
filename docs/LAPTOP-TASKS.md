# Laptop tasks (handoff for the laptop's chat and model sessions)

Rewritten 2026-12-10 (session 24) around the list L6-L9 from `docs/OpenGP4 Workflow Review (10 Dec 2026).md`
("Laptop (new list L6-L9)", "Community sources revisited"). L0-L5, their status blocks and the history are in
`docs/laptop/HISTORY.md`, which nobody reads at session start. The desktop computes (ledger, builds, tries,
waves); the laptop judges (types, names, evidence, lists) and delivers proposals in new files by pull request.
The laptop and the desktop lead share one Claude plan: spend laptop tokens where one piece of work helps many
functions. From 2026-12-17 a Devin session on the desktop (`docs/DEVIN-TASKS.md`, its own budget) tests and
adopts what the laptop proposes; the laptop never waits on it and never edits its paths (`docs/devin/`,
`docs/DEVIN-TASKS.md`, `.devin/`). List L10-L12 added 2026-12-17 (owner request, `docs/WORKLOAD.md` section 8).

## File ownership (the fence)

| The laptop may write | The laptop never writes |
|---|---|
| `include/gp4/types/proposed/` (new type headers) | `src/`, `specs/`, `gp4re/`, existing files in `include/gp4/` |
| `docs/names/`, `docs/types/`, `docs/laptop/`, `docs/t3/` | `prompts/`, `.claude/`, `config/`, `AGENTS.md`, `README.md` |
| `tools/laptop_*.py`, `tools/t3/` | existing files in `tools/` (use them, do not edit them) |
| this file | `progress/`, `docs/HANDOFF.md`, `docs/WORKLOAD.md`, `docs/OPTIMISATION-PLAN.md`, `docs/SESSION-*.md` |

- The laptop's ledger is frozen (since L0): no `work claim`, `try`, `accept`, `defer`, `name`, `requeue`,
  `exclude`, `goal` or analysis repairs. Read-only means only two routes: (a) the frozen backup
  `state/backups/gp4re.20261208-laptop-frozen.sqlite` opened from Python with `?immutable=1` (or `?mode=ro`), or
  (b) `gp4re asm|xref|find|status` through `tools/laptop_ro.py`, which works on a throwaway copy of it.
  **`state/gp4re.sqlite` is never opened**, not even for reading (owner ruling 2026-12-09).
- Never run `gp4re export`, `/gp4-lead` or worker agents. Reading GP4.exe and the repo is fine.
- Git: branches `checkpoint/laptop-<topic>-<nn>`, pull requests into `main`, never push to `main`, never
  force-push. Pull `main` before each branch.
- Needs for shared code go in `docs/laptop/REQUESTS.md` (date, address, need, evidence), at the end of the
  laptop's list above `## Desktop answers`. The laptop never edits that section or anything below it.

### Where the L6-L9 outputs go (inside the fence)

| Task | Output |
|---|---|
| L6 names | `docs/names/proposed-community.tsv` (append); evidence carries the source URL and licence |
| L8 drafts | `docs/laptop/models/<topic>.md`: a behaviour description plus a Python sketch, not wired into `gp4re/` |
| L9 lists | `docs/types/phase6-substitutions.tsv` (addr, file, line, old, new, evidence) |
| scripts | `tools/laptop_community_*.py` (L6); other tasks `tools/laptop_*.py` |

Third-party code, data and exes are cloned or downloaded outside the repo and never committed; only derived
rows are. Modded exes are owner-gated: list them, do not fetch or diff them without the owner's go.

## Standing rules for every session (owner, 2026-12-10)

A session prompt may be just "carry on": these rules apply to each session without being repeated.

1. **A session runs only when an item is pending** (see the task lists below). L7 and every script run at any
   time: they cost no model tokens. Model work (L10-L12) runs on **the Codex CLI first, and Devin CLI with the
   free SWE model when Codex is out** (section "Running the laptop on the Codex CLI"; Devin from a worktree as
   below), so sessions go back to back: start the next item as soon as its
   pull request is open, still one session at a time on this machine. If more than three of the laptop's pull
   requests sit unadopted, slow down: finish the current item and wait for a checkpoint. The same rules, fence
   and branch names apply. Start Devin from a linked worktree (`git worktree add ../ogp4-laptop -b <branch>
   origin/main`): in an ordinary checkout the repository's Devin hook fences writes to `build/scratch/`.
   End a session when its subtask is done, not when the list is.
2. **No subagents.** The laptop session does all of its work itself (no Agent tool, workers or forks).
3. **One branch per session.** Pull `main`, branch `checkpoint/laptop-<topic>-<nn>` from it. Before opening the
   pull request, merge `origin/main` into the branch (a merge, never a rebase or force-push).
4. **Commit and push after every subtask**, so nothing is lost if the session ends early.
5. **Ignore the untracked `state(laptop backup)/` folder.** Never add, read, move or delete it.
6. **Start checks**, written at the top of the session note:
   - `sha256sum` both ledger files (never open them): the frozen copy must be `fde2dcaf…00ff40` (stop if it
     differs); the live `state/gp4re.sqlite` should be `698c365f…a68e1` (note any difference);
   - if `progress/` changed since the commit named in `docs/laptop/freshness.md`, re-run
     `python tools/laptop_freshness.py --write` and report the deltas;
   - read `## Desktop answers` in `docs/laptop/REQUESTS.md` and note what is new since the last session.
7. **Fewer owner questions.** Apply the written rules (this file, `docs/types/README.md`, `rulings.json`,
   AGENTS.md rule 8), record each judgement in the session note under **"Calls made"**, and ask the owner
   directly only when a step cannot be undone.
8. **Re-adoption line at the end of every session** that changed `include/gp4/types/proposed/`: run
   `python tools/laptop_readopt.py` and add one line to `docs/laptop/REQUESTS.md` (end of the laptop's list)
   naming the new and changed headers, with the evidence.
9. **Status lives only in the session note**, `docs/laptop/SESSION-<date>[-n].md`: start checks, results per
   subtask with counts, calls made, remaining work with an estimate in sessions, URLs or items for the owner,
   token cost and run times. This file gets one line per task: its state and the latest note's name.

## Tasks L6-L9

**L6. Community mining (N5).** Clone GP4 Memory Access and Folder Extender, fetch the patch database, collect
`patch.ini` and `.g3p` files from mods, and diff modded exes (owner-gated). Map every patch or hook site to its
containing function (`progress/functions.tsv`) and append `docs/names/proposed-community.tsv` rows with the
source as evidence. Scripted; a model only reads mod readmes. Order: GitHub sources first
(GP4-Memory-Access-Public, GP4-Folder-Extender, Öggo's GP4++ repos for R2 renderer hooks), then the patch
database and mod archives, then the Physics Editor `.g3p` data, the GPxPatch tracker and the GP4Builder `.dat`
notes. Sources that need a browser or login (Mediafire, forum downloads) are listed for the owner.

**L7. Type stewardship after each desktop wave.** Run the standing read-only tools
(`laptop_field_usage.py --groups`, `laptop_trace_bases.py`, the generators, `laptop_adoption.py`,
`laptop_readopt.py`) on the new export and open one pull request. Mostly no model tokens.

**L8. Blocker models.** From the deferral notes, draft the models and layouts that block several functions each:
the wall clock (`GetSystemTimeAsFileTime`), DirectSound enumeration and `IKsPropertySet`, DirectSound `Lock`,
and the font manager at `0xb2ec28`. The desktop tests and adopts them.

**L9. Phase 6 lists.** For each of the 90 older accepts that break today's readability rules, list the exact
substitutions (type, field and name) from the adoption lists, so the desktop's rewrite is mechanical.

| Task | State | Latest note |
|---|---|---|
| L6 | GitHub sources, offset database and the owner's mod downloads done; CSM `.cuh` unpacked with seb3773/uharc and compared with the non-CSM version (all 24 CSM sites also in it); the Rust unpackers untimed (no toolchain) | `docs/laptop/SESSION-2026-12-17-2.md` |
| L7 | done for the post-p8 main (aee7cd5): standing chain re-run with the fixed const-strip scanner per the desktop's request; readopt 0 new / 42 changed — the declined rows are gone (CarDynamicData unk_1b0/unk_268, TrackSector unk_020/unk_050/unk_084; straddles 7->0 car, 5->0 sector); new re-adoption line in REQUESTS.md; next run after the next desktop wave | `docs/laptop/SESSION-2026-12-20-4.md` |
| L8 | done: four models in `docs/laptop/models/` (font manager adopted; wall clock, DirectSound enumeration / `IKsPropertySet`, `Lock` for the desktop to test) | `docs/laptop/SESSION-2026-12-17-2.md` |
| L9 | done for 0c82750: 245 flagged files (not 90), 121 fully mechanical; `docs/types/phase6-substitutions.tsv` (1,310 rows, every patched object compiles identical); 124 not-mechanical items listed in the note | `docs/laptop/SESSION-2026-12-17-3.md` |

## Tasks L10-L12 (from 2026-12-17)

The lane B driver (`tools/laneb_driver.py`, `docs/PLAN-2026-12-19-devin-first.md`) works every size headless,
so far more accepts land each day than any wave produced — most still named `FUN_`, and names are half the
definition of done. Order: **L12, L10, L11**.

**L10. Renderer class headers ahead of the driver.** Rank the R2 class clusters by what is still **todo in
`progress/ledger.txt`** (`tools/laptop_r2_rank.py` and `docs/t3/vtables.json`): open methods and bytes, so a
header is adopted before the driver reaches that family's functions, not after. **Skip a family whose
functions are all accepted.** For each, in that order, write the proposed header
(`include/gp4/types/proposed/`) from constructor, destructor and field-usage evidence with the standing
tools, so a worker starts from a shared type and not a per-file `Unknown_<addr>` struct. One cluster family
per session; the re-adoption line as in rule 8.

**L11. Phase 6, the items that are not mechanical.** For the 124 items session 28 listed, propose the edit and
say why behaviour is unchanged (signedness, pointer type, partial field), or mark the header field for
correction. Output `docs/types/phase6-judgement.tsv` (addr, file, line, old, new, rule, evidence, risk). The
desktop's gates decide each one; nothing is claimed from reading.

**L12. Names for the `FUN_` accepts — the first task.** Two inputs:
(a) the driver's proposals: the "Proposed names" block of `build/laneb/report.md` when the desktop commits
it, or the rows of `docs/naming/laneb-*.tsv`. Check each name's evidence (disassembly, strings, callers,
vtable class, community sites; AGENTS.md rule 8) and mark it **confirmable, provisional or rejected** in
`docs/names/laneb-review.tsv` (addr, name, verdict, evidence, note).
(b) the rest of the new accepts still named `FUN_` after each export: propose a name with its evidence
(strings, callers, vtable class, community sites; AGENTS.md rule 8), confirmed or provisional, in
`docs/names/proposed-wave.tsv` (append). Scripted first (`tools/laptop_*.py`); a model reads only what the
scripts cannot settle.

| Task | State | Latest note |
|---|---|---|
| L10 | the sample-bank cluster done — `SampleBank.h` (0x10, name medium on the file's own "Sample Bank" title), `Class_005f9e74.h` (0x8, the HIAS/"samb" codec — a stack local of GPAudio slot 1) and `Class_005f9c08.h` (0xb0, the `voice_005aaf70` voice; secondary 0x005f9c00 covered). Session 16's 0x005f9c08 deferral lifted (ctor 0x005aa160 accepted). Coverage 91/195, 17 game vtables left — **every family with open methods now has a header**; what remains uncovered is fully accepted (type completeness only) | `docs/laptop/SESSION-2026-12-19-6.md` |
| L11 | done; closed by the desktop 2026-12-19: the 37 `header-correct` rows applied as anonymous-union views, 30/30 blocked files and 129/130 overall compile object-identical (`0x004d2980` store-order caveat). `docs/types/phase6-judgement.tsv` (2,080 rows) generated by `tools/laptop_phase6_judge.py` | `docs/laptop/SESSION-2026-12-19-8.md` |
| L12 | in progress, steady-state: the 14 lane-B p8 names reviewed into `laneb-review.tsv` (62 rows; 3 adopted, 9 covered, 2 review-only); 8 wave rows for p8's `FUN_` accepts (CSkyDome_Render, CGP4Font_DrawText high); backlog pass 2 named all 70 import-anchored + 9 leftover vtable-anchored accepts (`proposed-wave.tsv` 905 rows); coverage-set fixed to union all name tables — 5,693 `FUN_` accepts remain (5,600+ bare) — the next slice is named-neighbour | `docs/laptop/SESSION-2026-12-20-4.md` |

## Running the laptop on the Codex CLI (from 2026-12-21)

The laptop has two free model pools: the Codex CLI (signed in with ChatGPT Free) and the Devin CLI (SWE).
**Use Codex first.** The Devin CLI draws on the same Devin account as the desktop's lane B, so every laptop
Devin session eats into the SWE rate limit that lane B depends on. Switch to the Devin CLI only when Codex
reports its usage limit, and go back to Codex when it resets. (The desktop's lease in `tools/laneb_pool.py`
covers lane B only; the laptop cannot see it, so this rule is how the laptop keeps to one pool.)

- Codex reads `AGENTS.md` by itself. Start it at the checkout's root with writes limited to the checkout:
  `codex --sandbox workspace-write --ask-for-approval on-request`, then give it the usual session line
  ("carry on with the next tasks in docs/LAPTOP-TASKS.md").
- Codex has no PreToolUse hook here, so the fence table above is enforced by the session itself and by
  pull-request review: Codex writes only the paths in the left-hand column, never runs `gp4re` ledger
  commands, never pushes to `main`. Before each commit, `git status` must list only fenced paths.
- Free Codex runs only locally (no Codex Cloud); it shares one allowance with ChatGPT chats on the same
  account, so keep laptop sessions to one focused task each.
- Session notes go in `docs/laptop/SESSION-<date>-<n>.md` as before; add `(codex)` to the title line so the
  desktop can compare the two pools.

## Never

Write `src/`, `specs/` or `gp4re/`; use the ledger for anything but reads; open `state/gp4re.sqlite`; run
workers, `/gp4-lead` or `gp4re export`; push to `main` or force-push; write inside `Grand-Prix-4/`; wait on the
desktop; edit or append below `## Desktop answers` in `REQUESTS.md`; commit third-party code, data or exes.
