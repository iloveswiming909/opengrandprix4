# Laptop tasks (handoff for the laptop's chat and Claude Code session)

Rewritten 2026-12-08 for the role split in `docs/OPTIMISATION-PLAN.md` (C2, C3, C4, C9). A
separate chat writes the laptop's Claude Code prompts from this file; the desktop is prompted
elsewhere and owns `docs/HANDOFF.md`. The laptop side keeps this file up to date.

## What changed

The laptop stops building and verifying. Since the fork it produced every accept (R5: 622 to
808 over two sessions), but on 4 GB with 1-2 workers, on MSVC 19.52 rather than the reference
19.44, and with a second ledger that froze `gp4re export`. From now on:

- **The desktop computes**: the single ledger, every build, try, regress and in-game step, and all
  worker waves, R5 included.
- **The laptop judges**: low-CPU work that unblocks many functions at once: shared types, bulk
  names, function-boundary evidence and readability audits. Its output is proposals in new files,
  delivered by pull request. The desktop takes them up at its own checkpoints; nothing on either
  side waits for the other.

Both sessions share one Claude plan, so the laptop's session adds parallelism, not budget. Spend
it where one piece of work helps hundreds of functions.

## File ownership (the fence)

| The laptop may write | The laptop never writes |
|---|---|
| `include/gp4/types/proposed/` (new type headers) | `src/`, `specs/`, `gp4re/`, existing files in `include/gp4/` |
| `docs/names/`, `docs/types/`, `docs/laptop/`, `docs/t3/` | `prompts/`, `.claude/`, `config/`, `AGENTS.md`, `README.md` |
| `tools/laptop_*.py`, `tools/t3/` | existing files in `tools/` (use them, do not edit them) |
| this file | `progress/`, `docs/HANDOFF.md`, `docs/WORKLOAD.md`, `docs/OPTIMISATION-PLAN.md`, `docs/SESSION-*.md` |

- After task L0 the laptop's ledger is frozen: no `work claim`, `try`, `accept`, `defer`, `name`,
  `requeue`, `exclude`, `goal` or analysis repairs. Read-only queries are fine, and "read-only"
  means only two routes: (a) the frozen backup `state/backups/gp4re.20261208-laptop-frozen.sqlite`
  opened from Python with `?immutable=1` (or `?mode=ro`), or (b) `gp4re asm|xref|find|status` run
  through `tools/laptop_ro.py`, which works on a throwaway copy of the frozen backup.
  **`state/gp4re.sqlite` is never opened**, not even for reading: every `gp4re` command runs schema
  DDL on open (owner ruling 2026-12-09).
- Never run `gp4re export`, `/gp4-lead` or worker agents.
- Reading GP4.exe and the repo is fine (Python, capstone, pefile, `gp4re asm`, `gp4re xref`).
- Git: branches `checkpoint/laptop-<topic>-<nn>`, pull requests into `main`, never push to `main`,
  never force-push. Pull `main` before each branch.
- Needs for shared code still go in `docs/laptop/REQUESTS.md` (date, address, need, evidence).
- `docs/laptop/REQUESTS.md` has two parts. The request list above `## Desktop answers` is the
  laptop's: new requests are added at the end of that list, above the heading. The
  `## Desktop answers` section at the end of the file is the desktop's: the laptop never edits it
  or adds anything below it, and the desktop writes nothing above it.

## Standing rules for every session (owner, 2026-12-10)

A session prompt may be just "carry on": these rules apply to each session without being repeated.

1. **No subagents.** The laptop session does all of its work itself (no Agent tool, workers or forks).
2. **One branch per session.** Before starting, pull `main` and branch `checkpoint/laptop-<topic>-<nn>` from it.
   Before opening the pull request, merge `origin/main` into the branch (a merge, never a rebase or force-push).
3. **Commit and push after every subtask** (each owner answer, each family or cluster, each tool fix), so
   nothing is lost if the session ends early.
4. **Ignore the untracked `state(laptop backup)/` folder.** Never add it, read it, move it or delete it.
5. **Start checks**, written at the top of the session note:
   - `sha256sum` both ledger files (never open them): the frozen copy
     `state/backups/gp4re.20261208-laptop-frozen.sqlite` must be `fde2dcaf…00ff40` (stop if it differs),
     and the live `state/gp4re.sqlite` must be `698c365f…a68e1` (note any difference; still never open it);
   - if `progress/` (the export: `ledger.txt`, `functions.tsv`) changed since the commit named in
     `docs/laptop/freshness.md`, re-run `python tools/laptop_freshness.py --write` and report the deltas;
   - read the `## Desktop answers` section of `docs/laptop/REQUESTS.md` and note anything new since the last
     session (and the state of the open requests, such as 0x0043021c and 0x005aa160).
6. **Re-adoption line at the end of every session.** Run `python tools/laptop_readopt.py` and add one line
   to `docs/laptop/REQUESTS.md` (at the end of the laptop's list, above `## Desktop answers`) naming the
   new and the changed headers of `include/gp4/types/proposed/` since the last adoption, with the evidence.
7. **Session note**, `docs/laptop/SESSION-<date>[-n].md`, containing: the start checks; the results of each
   subtask with counts (statuses, files, coverage); the remaining work and an estimate in sessions; open
   questions for the owner; the token cost and run times. Then update "Remaining work" and "Status" here.

## Tasks, in order

**L0. Hand R5 over (once).** Push any accepts not yet in a pull request as a last
`checkpoint/laptop-r5-<nn>`. Then write `tools/laptop_export_r5.py` and commit its output,
`docs/laptop/r5-ledger.jsonl`: one line per R5 function (`0x005a4000`-`0x005da800`) whose state on
the laptop differs from the split baseline, with addr, state, src, why, needs, attempt count,
name and name evidence. The desktop imports it into the single ledger if and when it is there;
it can also rebuild R5 from `src/` without it. After this commit, freeze the ledger (above). The
MSVC-under-Wine toolchain is no longer needed.

**L1. Shared types (C3).** Draft readable structs for the types many functions share, one header
per type in `include/gp4/types/proposed/`, every field with its evidence (which functions read
or write that offset, strings, community source). Start where the payoff is largest:

- the car state: GP4PP's `CarDynamicData` (credited to René Smit and Paulo Blanco), checked
  against the offsets accepted R1 sources use through `GP4_FIELD`;
- the track: `TrackSegment` and friends from the GP4Builder `.dat` structure and the F1GP/GP2
  track documentation (see the plan's shortcuts table), checked against R3's loader;
- the R5 classes behind the 68 vtables `tools/t3/boundaries.py` maps (constructor, destructor,
  size, fields); the font manager `0x00b2ec28`, the resource cache `0x00b2e5b0` and the voice
  manager (vtable `0x5f9c4c`) were the next layouts on the laptop's list.

Mark each field confirmed (used by accepted code through a traced or class-tied base), probable
(used, base untraced), declared (declared by a per-file struct, never used: a declaration is not
a use), partial (another width) or provisional (community source only). Evidence rule of 2026-12-09.

**L2. Bulk names (C9).** Name proposals in `docs/names/proposed-<source>.tsv`: address, name,
kind (function or global), evidence, confidence. Sources in order: GP4PP addresses for this exact
build, strings and RTTI-like class names, vtable classes, then the community tool lists. Fold in
the 8 R5 names from `docs/laptop/names-r5.txt`. AGENTS.md rule 8 still applies: every name has
evidence; provisional is fine if marked.

**L3. Function-boundary evidence (C4, one of its three sources).** Produce
`docs/t3/starts-scan.tsv` from the vtable and call-target scans (start address, source, evidence)
and a disagreement list against the committed `progress/ledger.txt` and the repo's sources:
starts the scan finds that the ledger lacks, and extents that run into a scanned start. Classify
the 14 fall-through cases from `REQUESTS.md` as false start (absorb) or real second entry, with
evidence. The desktop makes the rulings and applies them.

**L4. Readability audit.** A read-only report, `docs/types/audit.md`: how many accepted sources
use `Unknown_<addr>` structs, `FUN_` names and raw `GP4_GLOBAL` addresses, and which per-file
structs describe the same type (same base, matching offsets), grouped into clusters that one
shared type from L1 would replace. This becomes the work list for the plan's phase 6.

**L5. T3 research: dropped.** The owner confirmed on 2026-12-08 that the goal is behavioural,
not byte matching. Do not extend `docs/t3/` or `tools/t3/` for byte matching. `tools/t3/boundaries.py`
and the object map stay in use for L3 and L1 (vtable spans, object boundaries).

## Remaining work (session 23, 2026-12-10): none, the task list is complete

**The laptop's task list is complete** (session 23). `docs/laptop/CLOSING.md` covers four things: what the laptop
produced, what still waits on the desktop, what the desktop needs to re-adopt, and which laptop tools are worth
keeping for re-runs.

| Task | In scope | State |
|---|---|---|
| **L1 classes** | families with 5 or more tied files | **done** (session 21) |
| **L1 clusters** | clusters with 3 or more files, except #1 and #2 | **done** (session 22; session 23 brought 0x0040cee7 and cluster #7 into TrackSector, owner answer 13.1) |
| **L1 GP4PP flag enums** | the flag fields of CarDynamicData and TrackSector | **done** (session 22; `pitLaneState` is a bit enum since session 23, 13.3) |
| **L1 trace sweep** | every R1 per-file member base, as a car and as a sector (owner answer 13.2, the standing rule) | **done** (session 23) |
| **L2 names** | the community tool lists | **done** (session 23). No public list exists beyond GP4PP. gp4nocd's patch sites give `proposed-community.tsv` (2 rows) |
| waiting on the desktop | 0x0043021c (4 car bases, CarDynamicData +0x0c8 and +0x250), class 0x005f9c08 (constructor 0x005aa160), the deferred derived classes | open, as re-runs only (`docs/laptop/CLOSING.md`) |

## Status (laptop, updated 2026-12-10, session 23: complete)

- [x] **L0** done 2026-12-08, PR #15. The baseline is method (a), the backup
  `state/backups/gp4re.20261207-191516.split-baseline.sqlite`: the desktop copy, taken before
  session 1's first write at 19:26:36, cross-checked against events and attempts. The export has
  255 rows (`docs/laptop/r5-ledger.jsonl`). Two hashes guard it:
  the **frozen copy** `state/backups/gp4re.20261208-laptop-frozen.sqlite`, sha256
  `fde2dcaf177f25d8103063eeaaaab0e5a5a1d8713ef79d7b74aa07fffe00ff40`, is the laptop's only read
  source (stop if it differs); the **live file** `state/gp4re.sqlite` is the reference, sha256
  `698c365f77af34389928fb770d4ec490393874c596d2f57bba4a13fba83a68e1`, accepted 2026-12-09
  (schema-only change: an empty `regress_fp` table created by a laptop read command; data
  identical, `docs/laptop/SESSION-2026-12-09-3.md`). Check both with `sha256sum` only; the live
  file is never opened. The MSVC/Wine toolchain is retired but not
  removed (about 5.5 GB: `~/opt/msvc` 4.2 GB, `~/.wine` 1.3 GB).
- [x] **L1** shared types: complete (session 23; `docs/laptop/CLOSING.md`). 2026-12-09 (PR #20): evidence fix, new status `declared`, counts in
  `docs/laptop/SESSION-2026-12-09.md`. CarDynamicData (187 confirmed, 26 probable, 4 partial, 69 provisional)
  and TrackSector (27/8/2/44), with the owner's rulings of 2026-12-08 applied
  (`docs/types/rulings.json`). "Confirmed" needs a traced base (`tools/laptop_trace_bases.py`).
  R5 classes: SlotTable, VoiceSlotTable, FontManager, ResourceCache and CAAudioDriverDX8EAX
  (`tools/laptop_class_scan.py`). Next: the seven 29-slot vtables (0x005fa374..0x005fa62c), then
  the 31-slot ones; GP4PP's flag enums; tying the R1 `record`/`rec`/`body` bases to the car with
  the tracer. Session notes: `docs/laptop/SESSION-2026-12-08-2.md`.
  Session 6 (PR #24): owner rulings of 2026-12-09 applied: nested-type chains, static-instance
  size (next original global), `Class_DeletingDestructor`; counts unchanged.
  Session 7 (PR #31): `CGP4Shader.h` (base of the 18 renderer shader classes, size 0x60, 10/10
  confirmed) from audit cluster 2; clusters 1 (Rec20/MenuItem) and 3 (Block) are not one type
  (`docs/types/README.md`). Layout-only ties are no longer evidence (PR #30). Still next: the
  29-slot vtable family (not started in session 7).
  Session 8 (PR #34): derived shader table (18 classes); one derived header,
  `CGP4CarShadowShader.h` (0x64, 1/1 confirmed); the others lack an accepted non-constructor user.
  The 29-slot family is still not started. States now come from `progress/ledger.txt` (PR #33,
  `tools/laptop_freshness.py`, `docs/laptop/freshness.md`: 77 addresses differ from the frozen copy).
  Session 9 (#38, types-08): the 29-slot family: `Class_005fa374` + six derived headers (27/27
  confirmed; names are vtable addresses, no string); 13 derived shader headers under the amended
  rule (constructor counts; 22/22 confirmed); MultiTexture/Null/Visor need none; WheelShader waits.
  Next: the 31-slot vtables (0x005fa6b0 ...), then the audit's next clusters (step D, not started).
- [x] **L2** bulk names: complete (session 23: community lists, `proposed-community.tsv`). `docs/names/proposed-{gp4pp,r5,classes,strings}.tsv` (67 + 8 + 49 + 39
  rows; session 7 added 22 shader class names). Not done yet: the community tool lists, and class names for the vtables still to come.
  Session 9 (#37): name files are only generated (`tools/laptop_names_common.py` writes `ident`;
  class decisions in `docs/names/classes.in.tsv`); `proposed-classes.tsv` now 67 rows.
- [x] **L3 closed** (session 10, `checkpoint/laptop-starts-06`): the desktop's review
  (`docs/boundaries/proposed-actions-review.tsv`) replaces the open list; filler rule, live-boundary calls and
  ledger edges added; agreement in `docs/t3/agreement.md`. Only re-runs the desktop asks for remain.
  Done 2026-12-09, PR #22: `tools/laptop_starts_scan.py`, `docs/t3/{starts-scan,disagreements}.tsv`,
  `fallthrough-14.md`, 201 upstream-only starts listed. The desktop rules.
  Session 6 (PR #25): holders (seh, cxx-eh, vtable, callback, unknown), missing split into
  missing-function / orphan-block / missing-undecided, scope column, `noreturn-candidates.tsv`,
  `upstream-only.tsv`.
  Session 7 (PR #30): owner answers of 2026-12-09 (2) applied (data lookalikes, EH blocks belong to
  the parent, eh stubs -> compiler, returning callees -> real fall-through) and
  `docs/t3/proposed-actions.tsv` (1,953 actions; game 1,600, library 353). Nothing applied. The
  desktop's phase 1 (PR #29) already ruled on 937 of those addresses.
  Session 8 (PR #32): internal labels and indirect-call ends (owner answers (3)); the 14 cases now
  match phase 1; `docs/t3/proposed-actions-open.tsv`: 1,005 unsettled actions, 0 moot.
  Session 9 (#36): moot absorbs dropped (17; start accepted or accepted-runtime): open list 988;
  0x004679e7 / 0x00495a66 checked byte by byte (`docs/t3/misdecode-candidates.md`, rows weak, request filed).
- [x] **L4** done 2026-12-09 (session 6, PR `checkpoint/laptop-audit-01`): `tools/laptop_audit.py`,
  `docs/types/audit.md` (counts, ties, clusters, top 20 candidates for the next headers).
  Next: the 29-slot vtable family (L1), then headers for the audit's top clusters.
  Session 7 (PR #30): clusters match a header only through a traced or class tie; layout-only
  matches are counted as possible adopters (CarDynamicData: 179 files upper bound, 34 tied).
- **Session 10** (`docs/laptop/SESSION-2026-12-09-7.md`):
  - **L3 closed** (#40, `checkpoint/laptop-starts-06`): the desktop's review replaces the open list; the agreement is in `docs/t3/agreement.md`.
  - **L2** (#41, `checkpoint/laptop-names-02`): 7 low-confidence behaviour names for the 29-slot family, and the inputs rule. All four name files rebuild from their inputs with no diff.
  - **L1** (#42, `checkpoint/laptop-types-09`): the car tie. R1 role-named bases are traced: CarDynamicData is now 255/32/14/5/18 over 454 functions, and 379 files have traced car evidence (was 189).
  - **L1** (`checkpoint/laptop-types-10`): the 31-slot family is mapped (base 0x005fa6b0 plus 11 derived classes); only the base header `Class_005fa6b0.h` is written.
  - **Next:** the 11 derived 31-slot headers; behaviour names for the family once #41 is merged; then the audit's next clusters (step D, not started).
- **Session 11** (`docs/laptop/SESSION-2026-12-10.md`):
  - **L1** (#44, `checkpoint/laptop-types-11`): the straddle rule. 9 fields widened, 5 multi-field accesses, 1 misread fixed (a constant index into a per-file array), 0 open. CarDynamicData is now 263/32/6/5/18 and TrackSector 35/12/3/6/32.
  - **Freshness** (#45, `checkpoint/laptop-fresh-02`): `applied.tsv` settles 236 addresses until `functions.tsv` exists. The 11 absorbs of re-included starts are dropped; rejections stay at 373.
  - **L4** (#46, `checkpoint/laptop-audit-02`): adoption lists. CarDynamicData has 315 raw-`GP4_FIELD` files (1,231 accesses, 278 offsets, 0 unmapped) and TrackSector 23.
  - **Next:** after #44 is merged, the eleven derived 31-slot headers and their names (step C, not started), then re-run `laptop_adoption.py`.

- **Session 12** (`docs/laptop/SESSION-2026-12-10-2.md`, one branch `checkpoint/laptop-types-12`):
  - **A:** the `beyond size` flag (0 rows); the block-copy rule (86 rows, `rulings.json` `_block_copy`); the adoption re-run (0 straddles, 3 multi-field); the REQUESTS line on the 40 rows reworded.
  - **B (L1/L2):** the eleven derived 31-slot headers and `Class_005fa6b0_members.h` (78/4/28); the base is now 10/1/21. Names `MenuElement`, `MenuElement_Create`, `Menu_Load` (low).
  - **Next:** C (adoption lists for the class headers, `checkpoint/laptop-audit-03`), then D (the audit's next clusters). Neither is started.

- **Session 13** (`docs/laptop/SESSION-2026-12-10-3.md`):
  - **Freshness** (#49, `checkpoint/laptop-fresh-03`): starts and extents now come from `progress/functions.tsv`, and the tracer re-attributes call edges. CarDynamicData is now 261/34 (4 bases untraced at the 0x0042ff39 shared tails).
  - **L1/L2** (#50, `checkpoint/laptop-types-13`): owner answers (3). Variable-index multi-field, aligned copies as evidence, `via` derived evidence (0 fields moved), `MenuValue` names. Confirmed 482 → 495.
  - **L4** (`checkpoint/laptop-audit-03`): adoption lists for the class families (CGP4Shader 35 files, class29 47, class31 58, R5 59).
  - **Next:** D (the audit's next clusters, not started).

- **Session 14** (`docs/laptop/SESSION-2026-12-10-4.md`):
  - **L1/L4** (#52, `checkpoint/laptop-types-14`): owner answers (4).
    - Shared tails are traced per path. 0x004302e7/0x00430329 stay untraced (0x0043021c has no code entry, request filed; `call 0x42da35` exchanges esi/ebx), so 0 bases come back.
    - Adoption lists have a `kind` column (raw / member).
    - FontNode gets its own adoption row (+0x21514).
    - Status counts are unchanged (495/46/11/15/105).
  - **Next:** B on `checkpoint/laptop-types-15` once #52 is merged. Start with the 0x006380d8 array (31 files, stride 0x300) and the README notes on clusters #1-#3. Then C (flag enums), not started.

- **Session 15** (`docs/laptop/SESSION-2026-12-10-5.md`, `checkpoint/laptop-types-15`):
  - **L1/L4**, owner answers (5): the tracer's swap limit is recorded (the 4 tail bases stay probable), `FontListEntry` is now a nested type (R5 no-field 1 -> 0), and member rows stay in the lists.
  - **L1** `Rec300_006380d8.h` (the 0x006380d8 array, 0x300 x 4; 95 confirmed, 5 declared; no car index; name `WheelState` low, proposed). Adoption: 38 files, 0 mismatches. New `tools/laptop_rec300.py` (the `rec300` trace).
  - Cluster notes #1-#3. Cluster #2: class 0x005f9c08 found (ctor 0x005aa160, size 0xb0), but its methods aren't tied, so no header.
  - All headers: confirmed 495 -> 591, declared 15 -> 20, provisional 105 -> 106.
  - **Next:** B (the audit's next clusters, starting with `Record`/`esi`), the cluster #2 tie, then C (flag enums). None is started.

- **Session 16** (`docs/laptop/SESSION-2026-12-10-6.md`, `checkpoint/laptop-types-16`, PR #55):
  - **A**, owner answers (6):
    - `WheelState` is proposed (low, struct row).
    - Alias ties are proved by the tool: 4 of the 5 hand aliases. 0x0041c145 drops out, so Rec300 is 94/6 over 37 files.
    - Class 0x005f9c08 is deferred.
    - `vtable-coverage.md`: 196 vtables; 42 covered, 66 uncovered game (40 families), 88 library.
    - "Remaining work": about 9-11 sessions.
  - **B** is prepared but not started (it waits for #55). The top family 0x005f0850 is `GP4ScreenTextObject` (0xc4) /
    `GP4ScreenPosObject` (0xc8) over an abstract base. **C** is not started.

- **Session 17** (`docs/laptop/SESSION-2026-12-10-7.md`, `checkpoint/laptop-types-17`):
  - **L1/L2 B:**
    - Family 0x005f0850: `Class_005f0850.h` (0xc0), `GP4ScreenTextObject.h` (0xc4), `GP4ScreenPosObject.h` (0xc8), and
      `CountedString`.
    - Family 0x005f0cec: `Class_005f0cec.h` (0x14, 5 confirmed), plus `F1AudioDataReceiver` (medium, no own fields).
  - `laptop_vtable_coverage.py` reads GetProcessHeap/HeapAlloc sizes, so 107 of the 196 vtables now have a size.
  - Coverage: 47 covered; uncovered game families 40 -> 38.
  - **Next:** 0x005f0d3c ("F1 Audio Data Transfer", 0x17d8), then the rest of the list. C (flag enums) is not started.

- **Session 18** (`docs/laptop/SESSION-2026-12-10-8.md`, `checkpoint/laptop-types-18`):
  - **Start:** hashes OK. Freshness re-run after phase 3: 115 states changed (was 89). 0x005aa160 is still todo, and there is no
    answer on 0x0043021c.
  - **A**, owner answers (7)/(8):
    - Scope cut: "Remaining work" was rewritten (8 families, 10 clusters, flag enums, community lists; about 4 sessions).
    - 0x0041c145 stays out (2 of its 7 callees reload ebx with the same base).
    - The desktop's 195-table split is now used (`tools/laptop_vtables_split.py`).
    - Name rules (a)-(c): only 0x0046f850 changed.
    - `CountedString` gets a comment.
  - **B:** families 0x005f0d3c (`Class_005f0d3c`, `F1AudioDataTransfer`), 0x005fa068, 0x005fa094 (SlotTable `NEED_NONE`) and
    0x005fa05c (`Class_005fa05c` + `NEED_NONE` 0x005f9e7c). Coverage went from 47 to 53 covered, and uncovered game families from 38 to 34.
  - Re-adoption list: 10 new and 10 changed headers (`tools/laptop_readopt.py`).
  - **Next:** the class-scan `base_origin` fix, then 0x005f0f38, 0x005f9e9c, 0x005f0758 and 0x005f0548.

- **Session 19** (`docs/laptop/SESSION-2026-12-10-9.md`, `checkpoint/laptop-types-19`):
  - **Start:** hashes OK; the export is unchanged since 4266571, so no freshness re-run; no new desktop answer.
  - **Standing rules** added to this file (above "Tasks, in order").
  - **A**, owner answers (9):
    - (a) constant-origin rewrites preserve a register: 0x0041c145 is restored, and Rec300 goes 94/6 over 37 files ->
      95/5 over 40. Two more Rec300 bases are traced; no car or sector base gains one.
    - (b) is recorded.
    - (c) the class-scan fix (`self_alias`, typedef parameters, the same in `laptop_adoption.py`). 7 headers changed;
      confirmed 609 -> 634 (+3 from the fix, +22 from phase 3's accepts).
  - **B:** family 0x005f9e9c (`Class_005f9e9c.h`, 0x28, plus `NEED_NONE` 0x005f9c2c). Coverage went from 53 to 55
    covered, and uncovered game families from 34 to 33.
  - Re-adoption line: 11 new, 11 changed.
  - **Next:** 0x005f0758, 0x005f0f38, 0x005f0548; then the 10 clusters; then the flag enums and the community lists.

- **Session 20** (`docs/laptop/SESSION-2026-12-10-10.md`, `checkpoint/laptop-types-20`):
  - **Start:** hashes OK; the export is unchanged since 4266571; no new desktop answer.
  - **A**, owner answers (10):
    - (1) array decay is an `a` use: 63 rows; `F1AudioDataTransfer::block_00c` partial -> confirmed; TrackSector
      loses one narrower conflict.
    - (2) adoption families `screen_objects` (6 files), `audio_transfer` (21) and `audio_engine` (19). `class31` is an
      explicit list (101 -> 71 files: it had silently included five newer headers). The tool refuses headers that
      are in no family.
  - **B:**
    - Family 0x005f0758 (`Class_005f0758.h`, time value, 0x30; family `time_values`).
    - Family 0x005f0f38: base `Class_005f0f38.h` (0x68) plus `Class_005f0e00.h`, `Class_005f0ed4.h` and
      `Class_005f0eec.h` (family `sound_objects`).
    - Adoption array-width fix (4 false multi-field rows).
    - Coverage 55 -> 61 covered; confirmed 643 -> 658.
  - Re-adoption line: 16 new, 18 changed.
  - **Next:** 0x005f0548; then the 10 clusters; then the flag enums and the community lists.

- **Session 21** (`docs/laptop/SESSION-2026-12-10-11.md`, `checkpoint/laptop-types-21`):
  - **Start:** hashes OK; the export is unchanged since 4266571; no new desktop answer.
  - **A**, owner answers (11):
    - (1) No headers from disassembly alone. README notes list the ten derived 0x005f0f38 classes: vtable, size,
      constructor and stores. These come from the new `tools/laptop_ctor_stores.py`.
    - Finding: `Class_005f0eec` (0xa4) and `Class_005f0ed4` (0x90) now have exact sizes.
    - (2) `Class_005f0758` keeps neutral names, with a units comment.
  - **B:** family 0x005f0548, the last in-scope class family: `Class_005f0548.h` (0x298, 3 confirmed) and
    `Class_005f0524.h` (0x354, 5 confirmed). 0x005f0464 and 0x005f060c get notes only. Adoption family
    `record_owners` (3 files, 0 mismatches). Coverage went from 61 to 63; confirmed from 658 to 666.
  - Re-adoption line: 18 new, 18 changed.
  - **Next:** the 10 clusters (#3-#12), then the flag enums and the community lists.

- **Session 22** (`docs/laptop/SESSION-2026-12-10-12.md`, `checkpoint/laptop-types-22`):
  - **Start:** hashes OK; the export is unchanged since 4266571; no new desktop answer.
  - **A**, owner answers (12): base-constructor fields stay in the base (no tool change); clusters with no tie get
    notes, and the tracer runs first.
  - **B:** clusters #3-#12.
    - `tools/laptop_trace_clusters.py` writes `docs/types/cluster-traces.tsv`.
    - 9 files trace to the car and joined CarDynamicData: confirmed 261 -> 276, adoption 375 -> 385 files.
    - The rest got README notes.
    - The audit now ties these traces per (function, struct).
  - **C:** flag enums. `GP4PPFlags.h` covers 34 fields and 159 enumerators, 99 of them confirmed
    (`tools/laptop_gen_flags.py`, `docs/types/flags.md`). `pitLaneState` is tested bit by bit, not as GP4PP's
    value enum.
  - Re-adoption line: 19 new, 18 changed.
  - **Next:** the community name lists (L2).

- **Session 23** (`docs/laptop/SESSION-2026-12-10-13.md`, `checkpoint/laptop-types-23`; the laptop's last session):
  - **Start:** hashes OK; the export is unchanged since 4266571; no new desktop answer.
  - **13.1:** sector-traced bases count for TrackSector.
    - The ring 0x008943a0..0x00922060 and the pointer 0x00891500 are sector origins.
    - TrackSector confirmed 35 → 47, adoption 35 → 51 files.
  - **13.2:** the trace sweep over every R1 member base (entry registers only).
    - CarDynamicData confirmed 276 → 290, 499 adoption files.
    - TrackSector confirmed 47 → 64, 73 adoption files.
    - Audit ties 77 → 135. Straddles open: 0.
  - **13.3:** `CarPitLaneStateBits` (6 bits, all confirmed). Flags: 108 of 160 confirmed.
  - **L2:** community lists. gp4nocd (same SHA1) gives `FindSoundCdDrive` (0x005370bd, medium).
  - Re-adoption line: 19 new, 18 changed. **Task list complete; `docs/laptop/CLOSING.md` written.**

## Reporting

- One file per session, `docs/laptop/SESSION-<date>.md`: what ran, what was produced, counts,
  open questions, rough token cost.
- Keep the task list above current.

## Never

Write `src/`, `specs/` or `gp4re/`; use the ledger for anything but reads after L0;
open `state/gp4re.sqlite`; run workers,
`/gp4-lead` or `gp4re export`; push to `main` or force-push; write inside `Grand-Prix-4/`; wait on
the desktop; edit or append below `## Desktop answers` in `REQUESTS.md`.

## History

Under the R5 fence (2026-12-07): baseline from the desktop ledger, goal `r5`; triage found no
library code (3 compiler thunks excluded); twins accepted 1 of 17; 200 accepts over two sessions
(R5 808 accepted, 35 deferred, 507 todo; head band done, 49-100 band 38 of 44); 7 R5 layouts, 8
names, 3 missing starts registered; T3 object map v2 and tool attribution (R1/R3 are MASM or naked
asm, not inline `__asm`). Notes: `docs/laptop/SESSION-2026-12-07.md`,
`docs/laptop/SESSION-2026-12-07-2.md`.
