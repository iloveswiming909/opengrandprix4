# Task: import names and notes from deoka31/gp4-decomp

Written 2026-12-20 (owner request). **Either Claude Code or Devin can run it, whichever plan has headroom
that day.** Every step below says what it needs, so it can also be split between them.

## Why

[deoka31/gp4-decomp](https://github.com/deoka31/gp4-decomp) (release 0.4.1, 21 Nov 2026) is an annotated,
byte-identical disassembly of the **same `GP4.exe`** (sha256 `2046f390...4a926b12`), with a Ghidra name export.
Its NOTICE puts names, notes and headers under the MIT License; the game's code stays its owners'. We take
names, types and comments, never its assembly. The licence text is in `docs/naming/GP4DECOMP-NOTICE.md`.

What it gives us, checked against our 20 Dec export:

| | Theirs | Matching ours | Use |
|---|---|---|---|
| Named functions | 5,325 | 5,275 start at one of our function addresses (4,317 accepted here, 579 todo, 98 deferred) | our export names about 260 functions, so these cover most of definition-of-done item 2 for R1 and R3 |
| Named globals | 5,613, with Ghidra types | - | the "named variables instead of raw addresses" part |
| Behaviour notes | 4,922 function headers with a confidence value (`[80 %]`) | the R1/R3 functions above | evidence for the names, and context for workers on the 677 todo and deferred ones |
| `src/include/gp4_car.h` | the 0x41C-byte car record at `0x0066fef0`, 169 of its fields still `Unk_`/`pad_` | our `CarDynamicData.h` (adopted 20 Dec, same size and array) | names for our unnamed fields, field by field, with evidence |
| `docs/formats/` | circuit `.dat`, `f1gstate.sav`, `f1system.txt`, `lang-3d`, savegame, `.wad`, and how track data is used | - | naming the loaders; the standalone build later |

Not used: their C++ trials (byte matching with VC6), and their 50 function starts that are not ours. All 50 are
dead lone-`ret` stubs inside our functions.

## Credit to the author (applies to every step)

gp4-decomp is the work of **deoka31** and the GP4-decomp contributors
([github.com/deoka31/gp4-decomp](https://github.com/deoka31/gp4-decomp)). Their licence (MIT) requires the
copyright notice to travel with the material. Beyond that, we want anyone reading our code to see where a name
or explanation came from. So whoever runs any step keeps every one of these in place:

| Where | What it must say | Who adds it |
|---|---|---|
| `docs/naming/GP4DECOMP-NOTICE.md` | their full MIT text, their copyright line, the commit imported | this pull request; update the commit line if the import is re-run from a newer commit |
| `README.md`, credits section | "gp4-decomp by deoka31 and the GP4-decomp contributors (MIT)", with the link | this pull request |
| Ledger evidence of every imported name | `gp4-decomp by deoka31 and the GP4-decomp contributors (MIT, github.com/deoka31/gp4-decomp)`, plus the note's confidence and file | `tools/import_gp4decomp.py` writes it into the TSV; `name_batch apply` copies it into the ledger. Do not shorten it when editing rows in step 2 |
| Each accepted source that takes an imported name (step 3) | one comment line directly above the function: `// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).` Add it once per function; for a global, once per file, listing the globals | `tools/rename_from_ledger.py` must emit it; its test checks the line |
| A source comment that draws on one of their notes (step 4 onwards) | end the comment with `(after gp4-decomp's note, deoka31)` | the worker or session that writes it; the worker protocol line in step 4 says so |
| Work packets (step 4) | the note's heading names the source: `community note (gp4-decomp by deoka31, MIT, [80 %])` | the packet code |
| `CarDynamicData.h` field names from their header (step 5) | the header's top comment credits them, as it already credits GP4PP: `Field names marked GP4D are from gp4-decomp's src/include/gp4_car.h by deoka31 (MIT)`, and each such field carries `GP4D` | the laptop's proposal; the lead keeps it at adoption |
| Commits and pull requests of this task | the title starts `gp4decomp-import: step N`, and the body says names or notes come from gp4-decomp by deoka31 | whoever opens them |
| The standalone build (later) | a `THIRD-PARTY-NOTICES` file in any distribution, with their MIT text next to the other licences | phase 5 |

Never:

- present their names or explanations as our own findings;
- turn an imported name from provisional into confirmed without our own evidence (the credit stays on the
  evidence line either way);
- remove a credit line when a function is re-accepted or reformatted.

If deoka31 asks for a different form of credit, or for something not to be used, the owner decides and this
section changes.

## Already done in this pull request (no model needed for any of it)

- `tools/import_gp4decomp.py`, with `tests/test_import_gp4decomp.py`. It reads a local clone plus our committed
  `progress/` export and writes:
  - `docs/naming/gp4decomp-functions.tsv`: 5,325 rows, 5,073 pre-approved;
  - `docs/naming/gp4decomp-globals.tsv`: 5,613 rows, 5,596 pre-approved;
  - `analysis/gp4decomp/notes.jsonl`: git-ignored, regenerated on the machine that needs it.

  Both TSVs are in `name_batch` format with a `kind` column.
- The approval rule: `y` where we have no real name, the name passes our style check, and the address is one of
  our game functions (or a global). Rows marked `n` carry a note:

  | Note | Rows |
  |---|---|
  | clash with a name we already have | 83 |
  | same name already | 7 |
  | confidence under 60 % | 63 |
  | library or excluded here | 63 |
  | excluded here, in a game region, with a game-style name: recheck | 3: `0x0051e4fb` (`GameFlow_RunMainMenuLoop_NoReturn`, upstream had it deferred), `0x0054d35d`, `0x0054d37f` |
  | not a function start here | 50 |
  | globals: clash with a name we already have | 17 |
- `tools/name_batch.py apply` now honours the `kind` column (`func` or `global`).
- The credit line in `README.md`.

## Status (2026-12-20, Claude lead on the desktop, import from commit `1ae0bec`)

| # | State | What happened |
|---|---|---|
| 1 | done | Re-run against the 20 Dec export: 4,939 function and 5,593 global names applied as provisional (one placeholder `FUN_00402038` row replaced by hand). Clashes had grown from 100 to 219 with wave l's names. |
| 2 | done (rule in the tool) | `tools/import_gp4decomp.py` now writes the review: a **confirmed** name of ours stays (36 functions, 15 globals); a **provisional** one is replaced when ours is a placeholder (`Class_<vtable>_`, `Unk...`, `Record<addr>`, `asm_`) or their note is 70 % or more (127 replaced, `name_batch apply --replace-provisional`; our old name and its evidence stay in the evidence line); otherwise ours stays (56). The 63 rows under 60 % stay `n`: the packets show their notes. The TSVs record this against the pre-apply snapshot. |
| 3 | tool done, pilot 2/2, batch pending (equivalence route from 21 Dec, below) | `tools/rename_from_ledger.py` writes `docs/types/rename-substitutions.tsv` (4,781 files, 15,272 rows: impl 9,490, credit 4,478, global 1,228, callee 78; 6 renames skipped as collisions). `phase6_apply.py --dry-run` applies all of them and lints clean. Pilot: `0x00401240` and `0x0040c6d8` re-accepted (all gates, T1r on real states). The first took 29 min (2,314 replayed states plus the whole-set link), so the 4,779 left are days of machine time at 4 at once: the owner decides when it runs. |
| 4 | done | `work show` / `claim --context` packets carry the note after the name line; the worker protocol line is in `.claude/agents/gp4-worker.md`. |
| 5 | open | the laptop (L10). |
| 6 | done | All three unexcluded and named (provisional): `0x0051e4fb` is `call GameFlow_MainMenuLoop; jmp $`, called from `GameMain_InitRunMenuLoopAndClosedown`; `0x0054d35d` / `0x0054d37f` are entries 14h / 15h of a jump table inside the menu-text code (dwords at `0x54d209` / `0x54d20d`), so the earlier "no xref of any kind" ruling missed a code-embedded table. |

Step 3's batch (lead, no model). **From 21 Dec it goes by object equivalence** (`tools/equiv_accept.py`,
`docs/REVIEW-2026-12-21-optimiser.md` section 2): a rename that compiles to the same object keeps its verdict,
the batch links once, and the nightly `regress --changed` re-runs the gates on every renamed file. Only the
files it lists as fallback go through `work try --accept` (at most 4 at once).

```
echo > state\INGAME
.venv\Scripts\python.exe tools\rename_from_ledger.py
.venv\Scripts\python.exe tools\phase6_apply.py --tsv docs\types\rename-substitutions.tsv --out build\phase6\rename
.venv\Scripts\python.exe tools\equiv_accept.py --tsv docs\types\rename-substitutions.tsv --cands build\phase6\rename --limit 500
.venv\Scripts\python.exe tools\equiv_accept.py --tsv docs\types\rename-substitutions.tsv --cands build\phase6\rename --limit 500 --commit
del state\INGAME
```

The first call only compares and prints the fallback list; read it before `--commit`. Re-run
`rename_from_ledger.py` before each batch of 500: it reads the live sources and ledger, so rows for files
already renamed drop out. The same route takes `docs/types/phase6-substitutions.tsv`.

## Steps

| # | Step | Needs | Model use | Who |
|---|---|---|---|---|
| 1 | Refresh and apply the names | the desktop ledger | none | the owner or the Claude lead, as plain commands |
| 2 | Review the rows marked `n` | anywhere | small (about 170 rows) | Claude, or Devin by pull request |
| 3 | Rename the accepted sources | the desktop ledger | none for the substitution; the re-accept batch is the lead's | Claude lead (tool by Devin or Claude) |
| 4 | Notes in the work packets | anywhere for the code; the desktop to run | medium | Devin lane A2 or Claude, by pull request |
| 5 | Car record field names | anywhere | small | the laptop (L10), on Devin CLI or Claude |
| 6 | The three exclusions | the desktop ledger | small | the Claude lead (a ruling) |

Steps 1 and 3 spend nothing from either plan, and step 1 alone names about 10,600 functions and globals.

### Step 1: refresh and apply (desktop, no model)

```
git clone https://github.com/deoka31/gp4-decomp ..\gp4-decomp-ext
.venv\Scripts\python.exe -m gp4re export
.venv\Scripts\python.exe tools\import_gp4decomp.py --src ..\gp4-decomp-ext
.venv\Scripts\python.exe tools\name_batch.py apply docs\naming\gp4decomp-functions.tsv
.venv\Scripts\python.exe tools\name_batch.py apply docs\naming\gp4decomp-globals.tsv
.venv\Scripts\python.exe -m gp4re export
```

- The export and re-run pick up names the ledger gained since 20 Dec. The re-run rewrites the TSVs, so commit
  them with the checkpoint.
- Every name goes in as **provisional** (AGENTS.md rule 8), with the full credit as its evidence (see "Credit
  to the author") plus the note's confidence and file.
- A clash with a newer ledger name becomes a `names_proposed` row, as for any worker name; nothing is
  overwritten.
- Names do not change regress fingerprints, so this can run at any time. Running it at a checkpoint keeps
  the export tidy.

### Step 2: review the `n` rows (any machine)

Work through the 170 rows marked `n` that are not library, excluded or not-a-start (153 functions, 17 globals). For each, read the note
(`analysis/gp4decomp/notes.jsonl`, or their `.asm` file named in the evidence), then:

- **Clashes:** keep ours, or take theirs when it is more specific. Example: theirs is
  `Session_ResetRaceStateForFreshStart` against our `Session_Start`. Taking theirs over a **confirmed** name is
  a lead decision (`work name --force`).
- **Under 60 %:** approve only if accepted code or a caller supports the name.

Mark `approve` y/n with a note in the TSV and apply it as in step 1. Devin does this as a pull request that
edits only the two TSVs; the lead applies them.

### Step 3: rename the accepted sources (desktop)

`name_batch` changes the ledger, not `src/`. Accepted files keep their `FUN_` names in `GP4_IMPL` and in callee
references until they are re-accepted (the phase 6 route).

The tool to write (Devin A2 or Claude) is `tools/rename_from_ledger.py`. It emits
`docs/types/phase6-substitutions.tsv`-style rows that replace:

- each accepted function's own `GP4_IMPL` name;
- the `FUN_<addr>` callee names;
- the `DAT_<addr>` global names;

with the ledger names. For each function that takes an imported name, it also adds the credit comment from
"Credit to the author". Then the lead runs:

1. `tools/phase6_apply.py`;
2. the re-accept batch (`work try --accept` as lead, at most 4 at once; no model).

Test: three functions, one callee rename, and the credit line present exactly once per function. Expect thousands of files, so run it in batches of 500 with the
driver paused.

### Step 4: notes in the work packets (code, by pull request)

In `gp4re/work.py::packet`, when `analysis/gp4decomp/notes.jsonl` has the address, add after the name line:

```
   community note (gp4-decomp by deoka31, MIT, [80 %]; a lead, not evidence of behaviour):
   <the note, first 1,200 characters>
```

- Load the file once per process.
- Print nothing when the file is missing, so packets on a machine without the clone are unchanged.

Test: a packet with and without the file. Since D14 it merges at any checkpoint.

Then add one line to `.claude/agents/gp4-worker.md` (the lead, at a checkpoint): "A community note describes
the routine; use it to understand and to name, never instead of the gates. A comment you base on it ends with
(after gp4-decomp's note, deoka31)."

### Step 5: car record field names (laptop)

Compare `src/include/gp4_car.h` (theirs) with `include/gp4/types/CarDynamicData.h`, offset by offset:

- Where ours is unnamed or GP4PP-provisional and theirs names the field, propose the name. Use their
  `.asm` comments that use the offset as evidence, plus our accepted code's accesses
  (`tools/laptop_field_usage.py`).
- Where the two disagree on width or meaning, list the offset for the lead.

Output: `include/gp4/types/proposed/CarDynamicData.h` and a conflicts list, by pull request, as for any L10
header. Each field name taken from theirs is marked `GP4D`, and the top comment credits deoka31 (see "Credit to
the author").

### Step 6: the three exclusions (lead)

For `0x0051e4fb`, `0x0054d35d` and `0x0054d37f`, read `work show` and their comments
(`ffb_rotation_matrices.asm`; the menu text control op table). If the code is GP4's own, unexclude it and let
the driver take it.

## Which plan should run what

| Situation | Run |
|---|---|
| Devin at its daily limit, Claude has headroom | step 1 (no model) now; Claude does steps 2, 4 and 6; the laptop does step 5 on Claude |
| Claude near its limit, Devin free | step 1 (no model) now; Devin does step 2 (a TSV pull request), step 3's tool and step 4 (lane A2), and step 5 on the laptop's Devin CLI; the lead only applies, re-verifies and rules |
| Both limited | step 1, and step 3's re-accept batch once the tool exists: neither uses a model |

Each step's pull request names its step number in the title (`gp4decomp-import: step N`), so the lead can tell
what has landed.
