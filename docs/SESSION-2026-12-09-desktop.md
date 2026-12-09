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
