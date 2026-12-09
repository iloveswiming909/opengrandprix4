# Session 2026-12-09 (desktop, Windows PC): stranded session landed, phase 0

Branches `desktop/ingame-and-wave` (PR #19) and `desktop/phase0` (this PR). Machine: the Windows PC,
MSVC 19.44. Goal: behavioural (owner decision, 2026-12-08). The desktop holds the single ledger and
owns every region; the laptop writes proposals only. No worker wave was started.

## Part A: the stranded 2026-12-07 session (PR #19)

- `origin/main` (PRs #14-#18) merged into `desktop/ingame-and-wave` with no conflicts. In
  `docs/laptop/REQUESTS.md` every laptop line is as on `main`; the desktop's answers stay a separate
  section at the end; the one answer written under the R5 fence now points to the 2026-12-08 split.
  The session doc's header now says the fence was superseded.
- `docs/SESSION-2026-12-07-desktop.md` finished from Follow-up 3: t1r2, the smoke-test wave, the
  request answers, the end state. Committed with the wave's 23 accepted sources.
- `python -m unittest discover -s tests`: 181 tests OK (1 skipped).

## Phase 0

### 3. R5 fence undone

- Backup `state/backups/gp4re.20261209-145234.before-phase0.sqlite`.
- `gp4re goal fence` (now logs a `fence` event with old and new value): `meta fence` cleared. The
  mechanism (`work.fence_problem`) and `tests/test_fence.py` stay.
- `tools/goal_restore.py --match "laptop-owned (fence)" --also race` (backup
  `...145235.before-goal-restore.sqlite`): the 859 `goal_remove` events re-added to their goals
  (race-mark0 528, race-mark1 280, race-mark2 12, race-mark3 39) and to `race`, one `goal_add` event
  per row (1,718), each naming the event it undoes.
- Goals now: race-mark0 1,231; race-mark1 2,646; race-mark2 209; race-mark3 377; **`race` 4,463**
  (= the union of the four marks, checked), still the active goal; `desk` 8,094.

### 4. Single ledger

- `tools/import_ledger_jsonl.py docs/laptop/r5-ledger.jsonl` (backup
  `...145247.before-ledger-import.sqlite`). The desktop's R5 rows all still matched the split
  baseline, so nothing conflicted. 5 new starts registered first with `tools/add_starts.py`
  (`0x005b5b20`, `0x005b6bd0`, `0x005b7920`, `0x005cfef0`, `0x005da790`; extents equal to the
  export's; 5 tail edges and 3 stale edges handled by the tool). 251 rows changed (accepted 191,
  accepted-runtime 10, deferred 35, todo 11, excluded 4), 0 skipped, one `ledger_import` event each
  (old and new state, src, attempts, edge/import/name changes). The 4 rows not changed are new
  starts already `todo`. Every accepted row's source exists. 8 provisional names added (no
  conflicts).
- Regress of the 201 laptop accepts on 19.44 (`tools/regress_batch.py --jobs 4`, 103 s,
  `build/regress-win/r5-laptop.jsonl`): 191 pass, 10 pass-pending-runtime, **no verdict differs**
  from the ledger. No state changed because of regress.
- Ledger now: accepted 5,913, accepted-runtime 317, deferred 158, excluded 4,261, todo 2,133;
  32.796% of game code bytes. R5: accepted 779, accepted-runtime 29, deferred 35, todo 507.

### 5. Sweep and audit of the wave's 23 accepts

`work sweep --hours 48`: 23 passes, 57 fails, 4 build failures in the wave; no open name conflicts.
Regress of the 23 (`build/regress-win/wave23.jsonl`): all pass. Reading audit:

- `0x004fcee0`, `0x004fcf00` (and the 6 siblings `0x004fcf20`-`0x004fcfe0`): stdcall forwarders to
  `0x5b4bd0` returning `u8`. v1 returned i32 and differed in eax's upper bits (`0x005b4b00`); v2
  returns u8. The only caller (`0x0052c6be`) runs `popal` right after each call, so it reads nothing.
  The callee's fall-through into excluded `0x5b4bd6` runs the original bytes on both sides (calls go
  through the original address), so it cannot affect the verdict. **Pass.** The finding is a
  boundary one: `0x5b4bd6` (`test ecx,ecx; je; ...; call 0x5b7730`) is GP4 code excluded upstream
  "reason not exported", and `0x5b4bd0` stays deferred on it. For phase 1 (C4).
- `0x00502e90`: walks 12-byte records from `0x66b188` until `Field00 == 0`, calling the original
  `0x503f70` on each. Its own logic reads only `Field00`, which the spec varies over three slots
  (empty, one, two records). The unvaried bytes (+4, +8) are read only by the original callee,
  identical on both sides. **Pass**; the weak data is `0x503f70`'s to cover when it is done.
- The other 15: no register transliteration, no invented names, no re-implemented callees; tail
  jumps are calls (`0x004c9540` into `0x004d4990`). `0x004ddbe0` is a regs routine because its
  callers read edx and flags. **Pass.**

None requeued.

### 6. Plumbing

- **`cand.cpp`.** Workers write `build/scratch/<addr>/cand.cpp`; `work try` archives it as the next
  free `vN.cpp` (`work.archive_candidate`), records the attempt under that name, prints "archived
  as ...", and `--accept` commits that file. The guard refuses worker writes to `vN.cpp`.
  `tests/test_scratch_archive.py`; guard test updated.
- **Worker protocol: an 8 KB core plus modules.** `.claude/agents/gp4-worker.md` holds the core
  (8,135 bytes including frontmatter; limit 8,192). `prompts/modules/`: regs, x87, win32, com,
  specs, sim, cpp, r3, r5 (25.7 KB in all; copied from `prompts/worker.md` and, for R5 idioms, from
  `docs/laptop/worker-notes.md`, which is unchanged). `work show` / `claim --context` append only the
  modules a function needs (`work.modules_for`: track and style, registers in, flags/x87 in, x87,
  imports, indirect calls, globals, pointer arguments, region, jump tables), each once per command.
  On the 2,291 open functions a worker now reads 8.1 KB of core plus 8.6 KB of modules on average
  (19.3 KB at most), against 43.7 KB before. `prompts/worker.md` is now a pointer.
- **Haiku removed** from `prompts/lead.md`, `docs/WORKLOAD.md` and `AGENTS.md`, citing both trials
  (laptop: Haiku 11.2K tokens per accept at 60% vs Sonnet 5.4K at 100%; desktop: Haiku ~16.8K at 50%
  vs Sonnet ~15.2K at 71%).
- **Dependency fingerprint and incremental regress.** `verify.dep_fingerprint`: the source; its
  headers, transitively; the gate version (gp4re modules except cli/work/runtime/ghidra/preserve/
  classify, config, runtime sources, the shared range specs); the layouts its spec names,
  transitively; its own entries in the per-address spec files; its analysis rows; the x87 control
  word; its replay sessions. Callees are not inputs (calls go through original addresses).
  Verdicts and fingerprints go to a new `regress_fp` table (not ledger state).
  `gp4re regress --changed` and `tools/regress_batch.py --changed` run only the functions whose
  fingerprint changed or whose last verdict did not pass; `regress_batch.py --all` is the nightly
  full run. Fingerprinting all 6,230 accepted functions takes 29 s. `tests/test_dep_fingerprint.py`.
- **T3 removed:** the byte-matching placeholder from `README.md` and `docs/STRATEGY.md`, the empty
  `[compiler.msvc6]` slot from `config/project.toml` (and its default in `gp4re/config.py`).
- `gp4re status` lists states per region and the fence.

### 7. Known gaps

Recorded in `docs/HANDOFF.md` ("Known gaps"), not fixed: ecx/edx for C conventions in the emu gate
(phase 4), `FUN_00531f9c` untried in game since the adapter fixes, the telemetry tap inside the
hooked `FUN_0040f943` (blocks M3), the CD-drive requirement, the capture settings and the heap
block the snapshots miss.

### 8. Acceptance check

| Check | Result |
|---|---|
| `python -m unittest discover -s tests` | 184 tests OK (1 skipped), on the final tree |
| 20-function regress sample, before and after phase 0 code | same 20 verdicts (19 pass, 1 pass-pending-runtime); `build/regress-win/sample20-{before,after}.jsonl`; a `--changed` run right after skipped all 20 |
| One scratch try shows `cand.cpp` archived | `0x004fcf20`: `cand.cpp` (its accepted source plus a comment) became `build/scratch/004fcf20/v3.cpp`, attempt recorded as v3 (pass; the ledger row stays accepted, its attempt count went 2 to 3) |
| Worker core 8 KB or less | 8,135 bytes |
| `status` shows R5 in the single ledger | `region R5: accepted=779, accepted-runtime=29, deferred=35, excluded=382, todo=507`; `fenced regions: none (single ledger)` |

### 9. Tokens per accept

This session made **no accepts** (no worker wave, by instruction), so tokens per accept for
phase 0 is not defined. Lead-session tokens are not visible to the session itself; take them from
the owner's usage report. The latest measured figures, for the next wave's baseline:

| Wave | Model | Accepted | Tokens per accept |
|---|---|---|---|
| desktop 2026-12-07 | Sonnet | 12 of 17 | ~15,200 |
| desktop 2026-12-07 | Haiku | 11 of 22 | ~16,800 |
| laptop 2026-12-07 (trial) | Sonnet | 20 of 20 | 5,400 |
| laptop 2026-12-07 (session 2) | Sonnet | 167 | 9,600 |

What phase 0 should change: each worker starts with about 16.8 KB of protocol instead of 43.7 KB
(roughly 4K tokens instead of 11K, and the core is cached in the shared prefix), and no attempt is
lost to an overwritten scratch file. Measure it in the next wave.

Disk: C: had 7.5 GB free at the end (floor 5 GB). Nothing under `build/captures/` was touched.

## Phase 1 (branch `desktop/phase1`): function boundaries (C4) and Ghidra

Time: about 15:15 to 16:50 (1 h 35 min wall clock, most of it Ghidra analysis, the whole-set
build of the re-verify and the unit tests). Tokens: the lead session cannot see its own count;
take it from the owner's usage report. No worker ran, so there are no accepts and no tokens per
accept. Disk: C: 8.8 GB free at the end (floor 5 GB).

### 1. Ghidra as the second source

- **Deviation:** Ghidra 12.2 (`toolchain/ghidra_12.2_PUBLIC`) refuses JDK 21 ("JDK 25+ could not
  be found"). The Temurin 21 JDK is installed (winget) but unused. The winget install of Temurin 25
  hung on a UAC prompt, so the portable Temurin 25 zip is in `toolchain/jdk-25.0.5.1+2` (sha256
  checked). `gp4re/ghidra.py` picks the newest JDK it finds there or under Eclipse Adoptium.
- `gp4re ghidra analyze`: auto-analysis took 111 s. New `gp4re ghidra functions`
  (`tools/ghidra/ExportFunctions.java`) writes Ghidra's own function list:
  `analysis/ghidra_functions.jsonl`, 8,543 functions with body ranges, thunks, calling convention
  and Function ID matches. Both exports run `-readOnly`, so the functions `ExportDecomp` creates
  at gp4re starts are never saved into the project.
- `gp4re ghidra export` puts the live functions still to reconstruct first. After the boundary
  changes it decompiled **8,586 functions with 0 failures; all 2,199 todo and 157 deferred
  functions have pseudocode** (the first run, before the rulings: 2,118 of 2,133 todo; the 15
  failures were false starts that are now data). `work show 0x5b4bd6` shows it.

### 2. Reconciliation report

`tools/reconcile_starts.py` (deterministic, no tokens) merges the ledger (every non-data start,
explored again with the Analyzer), Ghidra's list and the laptop's `docs/t3/starts-scan.tsv`. It
also reads upstream's snapshot. It writes `docs/boundaries/reconcile.{md,tsv}` with counts by
region and category, and joins the rulings. Its categories differ from the laptop's on purpose:
here `missing` means Ghidra **and** the scan have it, and scan-only or Ghidra-only starts are
their own categories. First run, before any ruling: 3,718 rows (fallthrough 612, stale-extent 110,
inside 259, scan-only 764, ghidra-only 13, missing 53, ledger-only 1,706, upstream-only 201).
Two categories were added while ruling: `string-start` (a live start whose bytes are an inline
text string) and `added` (a start this phase added, re-checked on every pass).

### 3. Rulings

`tools/boundary_rulings.py` rules on every row by rule. The rules and their reasons are in its
docstring; `docs/boundaries/rulings-manual.tsv` holds the 3 manual rulings.
`tools/apply_rulings.py` applies them: a backup first (`state/backups/gp4re.*.rulings.sqlite`),
then `add_starts.py` / `reextent.py`, and one event per change. It was run to a fixed point (9
passes; chains of false starts inside one function are absorbed one per pass).
`docs/boundaries/applied.tsv` (`apply_rulings.py --history`) is the record of the 158 applied
changes:

| Change | Count | What |
|---|---|---|
| add-start | 73 | 41 shared tails (jumped from two or more live functions), 29 tail-called functions absorbed as chunks (Ghidra function or 16-byte aligned), 2 from pass 2, 1 call-table handler (`0x532ed4`, fix_switches) |
| data (undo) | 8 | starts added in pass 1 whose only evidence was jumps decoded from inline strings; they lie mid-instruction |
| data (string) | 13 | todo "functions" that are inline debug strings (`"Bad mouse event"`, `"Unknown menu type"` x3, ...), each jumped over by the code before it |
| data (manual) | 2 | `0x539a71` (string `"Unknown menu type"`), `0x54524f` (mid-instruction inside `call 0x546293`) |
| reinclude | 14 | real second entries excluded upstream "reason not exported", each with a call or ledger edge from outside |
| absorb | 48 | false starts reached only by the fall-through of their parent (kind data, excluded, parent re-extended) |

The laptop's 14: 9 real second entries (10 starts, `0x5cd420` has two), 4 false starts
absorbed, and `0x5d4910`, which ends in `ret` and is not a fall-through. **`0x5b4bd6`:** a
second entry, re-included (called from `0x501294`). Final report: 3,580 rows, **0 without a
ruling**; every remaining row is "leave" with its reason (fall-throughs from excluded
fragments, including the 98 into the laptop's proved no-return `0x44f099`; jump-table cases;
internal labels; library code; ledger-only accepted functions; upstream-only rows kept on
record). Re-run on the laptop's regenerated scan (session 6, after merging `main`): nothing new.

### 4. Jump tables

`0x546838` and `0x54d7ac` are sound: `add eax,TABLE; call [eax]; jmp past` in code, with 5 entries
each, all executable starts (todo and accepted respectively); the table rows are already excluded.
`fix_switches.py` was first applied over its whole default range, then **rolled back from its
backup**. It excluded the case bodies of the menu-interpreter switches `0x511810` / `0x512240`, which
are shared by accepted-runtime case-label functions, so those functions' bodies stretched over the
whole switch, and the shared-tail rule wanted the bodies back (`--closure` would add 21 more
starts). It was re-applied with `--lo 0x513000`: 0 exclusions, case-body edges merged into 85
parents, 1 handler start.

### 5. Re-verify

A snapshot of every live function's analysis rows was taken before the first change
(`build/phase1/pre.json`) and compared with the end state: **109 accepted functions changed**
(94 accepted, 15 accepted-runtime; extent in all of them, plus edges in 27 and jump tables in
14). All 109 were regressed (`build/phase1/reverify.jsonl`, MSVC 19.44, `--jobs 4`): 70 pass,
12 pass pending runtime, **27 fail**. Against their last full-regress verdicts
(`build/regress-win/combined.jsonl`): **27 new failures, 0 fixed**, 82 unchanged.

Every new failure is the shape gate, tier C, and for the same reason: a start this phase added
now splits the function, and the accepted source inlines the code of what is now a separate
function. So the new start is a "missing callee", and that code's callees are "extra". Example:
`0x5b45c0` is `call 0x5b45d0; jmp 0x5b45e0`; its source inlines `0x5b45e0` (the atexit of
`0x5b45f0`). The fix is mechanical: tail-call the new start at its original address (rule 6),
then `work try --accept`. No ledger state was changed because of regress.

| addr | state | missing callee (new start) | extra |
|---|---|---|---|
| `0x0042ff39` | accepted | 0x4302e7, 0x430329, 0x430335 | 0x42a0fb, 0x42a354, 0x42e322, 0x42ecbf, 0x42f05a |
| `0x0051243c` | accepted-runtime | 0x51245c | 0x51248c |
| `0x0052a538` | accepted | 0x52a544 | - |
| `0x005368c3` | accepted-runtime | 0x5368d5 | - |
| `0x005398c4` | accepted | 0x539942 | - |
| `0x00539944` | accepted | 0x5399a9 | - |
| `0x00539a13` | accepted | 0x539a8f | - |
| `0x00539a91` | accepted | 0x539ab9 | - |
| `0x00539aba` | accepted | 0x539acf, 0x539b07 | - |
| `0x0053daae` | accepted-runtime | 0x53db09, 0x53db4a, 0x53db51 | 0x53dbbc, 0x53dc57 |
| `0x0053dbbc` | accepted | 0x53dc52 | - |
| `0x0053ddbb` | accepted | 0x53dde9 | - |
| `0x0053de6f` | accepted | 0x53dea1 | - |
| `0x0053df39` | accepted | 0x53dfe7 | - |
| `0x005b45c0` | accepted | 0x5b45e0 | 0x5b45f0, 0x5daa79 |
| `0x005b4f50` | accepted | 0x5b4f70 | 0x5b4f80, 0x5daa79 |
| `0x005b4f90` | accepted | 0x5b4fb0 | 0x5b4fc0, 0x5daa79 |
| `0x005b4fd0` | accepted | 0x5b4ff0 | 0x5b5000, 0x5daa79 |
| `0x005b52c0` | accepted | 0x5b52e0 | 0x5b52f0, 0x5daa79 |
| `0x005b5340` | accepted | 0x5b5360 | 0x5b5370, 0x5daa79 |
| `0x005b5380` | accepted | 0x5b53a0 | 0x5b53b0, 0x5daa79 |
| `0x005b53c0` | accepted | 0x5b53e0 | 0x5b53f0, 0x5daa79 |
| `0x005b5400` | accepted | 0x5b5420 | 0x5b5430, 0x5daa79 |
| `0x005b54c0` | accepted | 0x5b54e0 | 0x5b54f0, 0x5daa79 |
| `0x005b5500` | accepted | 0x5b5520 | 0x5b5530, 0x5daa79 |
| `0x005b55c0` | accepted | 0x5b55e0 | 0x5b55f0, 0x5daa79 |
| `0x005c29e0` | accepted | 0x5c2a00 | 0x5c2a10, 0x5daa79 |

**Fingerprint.** Extents, edges, imports, globals and jump tables were already in
`dep_fingerprint` (phase 0). Phase 1 adds the starts inside a function's extent with their kind,
and the remaining summary columns (n_insn, invalid, indirect calls/jumps). So a start that is
added, excluded or absorbed inside a function marks it changed even before `reextent.py`
rewrites its extent. The 109 verdicts are recorded on the new fingerprints.

### 6. Export unfrozen

Upstream's snapshot is kept as `progress/ledger-upstream-d71cbd4.txt` (10,557 rows). Changes in
`progress/` against it:
- `ledger.txt`: 10,657 rows; 327 new (243 accepted, 11 accepted-runtime, 44 deferred, 29
  excluded); 227 gone.
  - 215 of the gone rows are upstream excluded rows this fork has no start for (the 201
    upstream-only, ruled "leave", plus the absorbed ones).
  - The other 12 gone rows are rows now in todo, which export omits: 10 deferred and
    `0x54defe` requeued in earlier sessions, and `0x5bb130` requeued today.
  - 3 rows changed state, all in earlier sessions.
- `report.json`: now has `by_region`; the goal is `race`; accepted bytes went from 547,434 to
  559,656.
- `symbols.txt`: 8 provisional names added.

### 7. Library signatures (report only)

Ghidra's bundled Function ID databases (`vs2012`..`vs2019`, `vsOlder`, x86 and x64) matched **46
functions**. 45 are VC runtime functions in R6 (`__ftol`, `_malloc`, `_strncpy`, `__alldiv`,
`__setjmp3`, ...), and one is the compiler helper `vector constructor iterator` at `0x55fbba`
(R3). All 43 of them that are ledger rows are already excluded; 3 are pieces Ghidra split that
have no ledger row. **Nothing matched zlib, libpng or D3DX8**: Ghidra ships databases only for MSVC
runtimes, and none for VC6.

Building GP4-specific databases would need:
- the exact static libraries: VC++ 6.0 `LIBC.LIB`/`LIBCMT.LIB` (GP4 links with linker 6.0) and
  the DirectX 8 SDK `d3dx8.lib`;
- zlib and libpng 1.0.5, compiled with VC6 at GP4's flags;
- each library's objects imported into a Ghidra project and analysed, then `CreateMultipleLibraries`
  or the Function ID plugin's "Populate FidDb" with `common_symbols_win32.txt`.

The SDK libraries are not redistributable, so the `.fidbf` files would stay local under
`toolchain/`. No exclusion was changed.

### 8. Laptop requests

Answered in the `## Desktop answers` section of `docs/laptop/REQUESTS.md`:
- the fall-through 14;
- the no-return proof;
- the read-only ledger for `asm|xref|find|status` (`gp4re/db.py`, `tests/test_db_readonly.py`),
  and an answer to the hash question;
- the HANDOFF fence rule;
- `0x5bb130`: requeued, because d01's v3 is not on the desktop;
- the 2 static-initializer comments, which wait for the next accept.

### 9. Acceptance check

| Check | Result |
|---|---|
| Report re-run leaves no row without a ruling | 3,580 rows, 0 unruled (an empty ruling now counts as unruled) |
| `python -m unittest discover -s tests` | 185 tests OK (1 skipped), on the final tree (including `tests/test_db_readonly.py`) |
| Every re-verified function reported | 109, section 5 (27 new failures listed) |
| Export has run | yes, section 6 |
| A todo packet shows Ghidra pseudocode | `work show 0x5b4bd6`; all 2,199 todo have it |

Not done, by instruction: no scheduled task added (the nightly Ghidra re-export and full regress
need the owner's yes), no worker wave.

## Phase 1 finished (2026-12-10, branch `desktop/phase1-finish`)

Tokens: the lead's own count is not visible to it. The one Sonnet retry worker used 34k tokens
for 1 accept (`0x42ff39`, first try). The other 26 needed no model.

### 1. The 27 shape failures: all pass again

| Fix | Functions | How |
|---|---|---|
| tail call, lead | `0x5b45c0`, `0x5b4f50`, `0x5b4f90`, `0x5b4fd0`, `0x5b52c0`, `0x5b5340`, `0x5b5380`, `0x5b53c0`, `0x5b5400`, `0x5b54c0`, `0x5b5500`, `0x5b55c0`, `0x5c29e0` | static initializers: `return gp4::cdecl_<NEW, int>()` instead of the inlined atexit; all accepted |
| tail call, lead | `0x51243c` | `call_regs(0x51245c)` for the fall-through, each tail call in its own noinline helper (MSVC merged two `call_regs` into one computed call); accepted-runtime |
| tail call, Sonnet worker | `0x42ff39` | the three shared tails `0x4302e7`, `0x430329`, `0x430335` (also entered from `0x43021c`) tail-called; first try, emu 2500/2500 |
| start undone | `0x5368c3`, `0x5398c4`, `0x539944`, `0x539a13`, `0x539a91`, `0x539aba`, `0x53daae`, `0x53dbbc`, `0x53ddbb`, `0x53de6f`, `0x53df39`, `0x52a538` | the new start was not a function (see below); the accepted source is right again unchanged |

**Rule bug found and fixed.** Phase 1 re-checked added starts with "reached from two live
functions, or from one other than its container". An added start owns its own bytes, so it had
no container, and the second test was always true. Tails cut out of a single function were kept:
`ret`, `pop edx; ret`, loop heads. Now only two distinct live functions count. A lone `ret` shared
by its jumpers is never a function, because a caller cannot tail-call it and keep its return
value. 24 starts were undone (22 single-function tails, 2 lone `ret`s).

### 2. The laptop's proposed actions

`tools/review_proposed_actions.py` writes a decision and reason for each of the 1,953 rows to
`docs/boundaries/proposed-actions-review.tsv`. It applied them with a backup and one event each:

| action | apply | done | reject |
|---|---|---|---|
| exclude-compiler | 240 | | |
| merge-eh-block | 520 | | 9 |
| absorb-start | 79 | 38 | 154 |
| grow-extent | | 248 | 151 |
| register-second-entry | | 349 | 159 |
| add-start | 1 | | 3 |
| mark-noreturn | | 2 | |

Notes on the table:
- **register-second-entry:** 29 rows were applied and then reverted. Their one `call` reference
  lay inside an excluded misaligned fragment, and the "entry" was mid-instruction in a live
  function.
- **exclude-compiler:** all 240 verified from their bytes.
- **merge-eh-block:** recorded as "parent" in `why`. The state stays excluded.
- **absorb-start rejects:** live functions (4 of them with prologues are Ghidra functions that have
  call edges), owners already verified, and library rows.
- **0x5bffa4:** stays absorbed. It is the middle of an argument push sequence whose registers are
  loaded just before it, and nothing jumps to it. Evidence is in `docs/laptop/REQUESTS.md`.

The 17 deferrals blocked on the fall-through boundary went back to todo. The reconciliation
reached a fixed point: 3,502 rows, 0 unruled. `docs/boundaries/applied.tsv` holds 1,087 applied
changes.

### 4. Tests

`python -m unittest discover -s tests`: 185 OK (1 skipped).

### 3. Re-verify

Every accepted function whose analysis rows changed after phase 1 was regressed, together with
the 27: 28 functions in all. 27 passed and `0x52a538` failed. Its new start was a lone `ret`;
once that was undone, `0x52a538` passed. Final result: **all 28 pass, 0 new failures**
(`build/phase1/reverify2.jsonl`, `reverify3.jsonl`).

The ledger after export: accepted 5,913, accepted-runtime 317, deferred 140, excluded 4,295,
todo 2,198.
