# Session 2026-12-10, desktop: phase 2 (C1, verifying on game states)

Branch `desktop/phase2-captures`. The owner played the in-game runs. Plan: `docs/OPTIMISATION-PLAN.md`
phase 2 / C1.

Tokens: the lead can't see its own count. The four Sonnet re-try workers used 84,606 + 89,175 +
97,797 + 127,878 = **399,456** tokens (2.5 h of wall time between them). Nothing else ran on
a model.

## 1. `progress/functions.tsv`

`gp4re export` also writes `progress/functions.tsv` (addr, end, size, kind, region), one row per
function in `functions`: 12,862 rows.

## 2. Laptop requests

`docs/laptop/REQUESTS.md`, `## Desktop answers`, section 2026-12-10. The two possible misdecodes
(`0x004679e7`, `0x00495a66`) are unreachable filler: no ledger change, and the two
"register second entry" rows are rejected. All 988 open rows of `proposed-actions-open.tsv` are
covered by the 1,953-row review, and the ledger agrees with each of them. 60 rows of the revised
`proposed-actions.tsv` postdate the review; the 10 that are live were each already ruled.

## 3. Capture gaps

- **Faults in the hook's snapshot writer (eip `0x66897620`).** Cause: the writer thread freed its
  `std::vector`/stdio buffers in the process heap. That decommitted heap pages while the sim thread
  was copying them. The hook harness reproduced it (63 unreadable `MEM_RESERVE` pages). Fix: file
  buffers live in the hook's own `VirtualAlloc` blocks, which are left out of the heap walk. Files
  are written with `WriteFile`. Finished jobs are released under the lock. Pages are compared and
  copied one at a time under SEH. Harness: `page_faults=0`.
- **The missing heap near `0x0df7xxxx`.** t1r2's step snapshots had no heap at all: `max=60` ran
  out before the first `heap_every=600` tick. Format 2 makes heap on every step affordable: a
  heap base file (`heap_base_<k>.bin`), then per-snapshot XOR deltas against it. There is a rebase
  on the first heap snapshot and whenever over `heap_rebase`% (50) of the pages changed. The reader
  (`gp4re/capture.py`) materialises the heap. It places records page by page, because the hook
  merges contiguous pages across two adjacent regions: 78 c1b captures were refused before that fix.
- **Telemetry with hooks on.** The tap moved from inside `FUN_0040f943` to the entry of Sim_Step
  `0x004362cd` (`[telemetry] entry=0x4362cd`). If `[hooks]` already patched the entry, the stub
  calls the reconstruction; otherwise it calls a trampoline. Run A (hooks on, 5,969 hooks
  including Sim_Tick, Sim_Step and `0x531f9c`) recorded 5,900 rows, each step +1, with 0 faults
  and a clean detach.
- **`FUN_00531f9c` in game.** It ran hooked through the front-end OK dialogs and 2 laps with no
  crash. Coverage was off in run A, so how often it ran isn't proven.

## 4. Capture sites and derived states

`tools/pick_sites.py` picks 33 `[snapshot_sites]` across race, pit stop, renderer, replay,
pre-race, session load and front end (`build/phase2/sites.json`; 1,306 open functions in their
call closures). `gp4re capture derive [s1+s2]` runs each captured parent in the emulator and
records the entry state of every game function it calls (`derived.json` per session).
`gp4re capture states --min 8` counts them.

The capture session took five tries by the owner:

| session | result |
|---|---|
| c1b | crashed at race start (tick 713); 420 files, 1.1 GB |
| c1b_2 | crashed when reloading after a race restart (tick 4877); 621 files, 1.2 GB |
| c1c | pit stop reached; 2.5 GB (609 steps, every phase's sites) |
| c1c_2 | crashed (tick 4474); 317 MB; snapshots stopped at the disk floor |
| c1c_3 | snapshots off from the start (disk floor); the game froze on pause and was killed |

**The crash** is the same in every case: `0x005ad79a`, a GP4 worker thread, in a sound routine
that reads a sound-buffer slot, calls `IDirectSoundBuffer::GetVolume` (vtable +0x18), reads the
slot again and calls `SetVolume` (+0x3c) on it. Between the two reads another thread had cleared the
slot. It's a race in the game. Run A (hooks on, no snapshots) never hit it, but lighter capture
settings didn't remove it either. Memory pressure added to it: GP4 has a 2 GB address space, and
run c1b_2 logged "out of memory for a heap base". The hook now streams files through one 1 MB
buffer, halves its queue limit to 192 MB, reuses the snapshot's own copy as the heap base (no second
copy), and skips a snapshot or its heap below `min_vm_mb` (600) of free address space. Its fault
logger no longer logs its own `IsBadReadPtr` probes (FAULT n=2..13 of each real fault were those).
**The pause freeze** in c1c_3 left no fault and no log line: unexplained, open.

The disk floor (C: 5.6 GB free at the end; the rule is 5 GB) ends capturing for now. Snapshots
are off in `runtime/GP4/gp4hook.ini`.

## 5. Captures count toward coverage

`verify` adds every session's own and derived states to a candidate's try (`auto_replay`, not
during regress). T1r's rule applies to every function, not just the sim: 8 bit-exact real states
plus union coverage upgrade an inconclusive coverage gate.

To-do and deferred functions with 8 or more real entry states (own + derived):

| | to-do | deferred | any states: to-do | deferred |
|---|---|---|---|---|
| before (t1r1, t1r2) | 11 | 3 | 33 | 8 |
| + c1b, c1b_2 | 79 | 4 | 154 | 12 |
| + c1c, c1c_2 (after) | 88 | 3 | 165 | 10 |

Deferred falls from 4 to 3 in the last row because `0x005aaf70` was accepted in the re-try (section 8). 0 malformed captures after the reader fix.

## 6. Layouts from headers

`gp4re/layout_gen.py` turns `include/gp4/types/*.h` plus `// gp4:` field annotations (ranges,
nullable, real vtable, values) into `specs/layouts/*.json`. `emit` and `parse_header` are inverses.
Grammar: `include/gp4/layout.h`. `tests/test_layout_gen.py` round-trips every existing layout
except `drives_0081ea08`, whose JSON in the repo is invalid (an invalid escape): it needs a fix by
hand. The laptop's proposed types are not adopted (phase 3).

## 7. Suggested specs

`gp4re/suggest.py`: `work show` prints argument domains from the call sites (constants the callers
pass, cmp/jcc ranges on entry values, the largest offset through a pointer). Pointer sizes stay
as `suggest_spec` proposes them, because a first probe showed that sizing a random buffer by its
largest offset made more cases fault. `tools/nightly_probe.py` probes the next wave's functions
(read only, nothing claimed) with the plain and the suggested spec. On the first 40 of the wave,
the suggested spec gave more valid original cases on 5 and fewer on none.

## 8. Acceptance check: 20 deferred functions re-tried

The 12 deferred functions with any captured state, plus 8 deferred for a layout. **6 promoted**:

| addr | how |
|---|---|
| `0x005aaf70` | regs body; 44 real replay states bit-exact plus 200 generated, 9/9 blocks (the captures decided it) |
| `0x00503070` | list walker; `gfields` on the head globals, as its sibling `0x502e90` |
| `0x005c2420` | forwarder to `0x5cd2c0`; `d3ddev_00b2e808` layout; short path only (strengthen) |
| `0x004514f0` | LockRect wrapper; `texmgr_00451540` layout |
| `0x00477950` | forwarder to `0x474d20`; pins the early-return path (strengthen) |
| `0x00495ee0` | regs; vtable +4/+8 of `[[0xa4dc28]+8]` |

Still deferred, with the new reasons in the ledger: `0x00436458` (exact on replay, generated cases
invalid; needs real states to count as coverage on their own), `0x0051f849` (one replay case faults
only in the reconstruction, at `0x4e5b76`; to look at: how `call_regs` hands state to the callee),
`0x004d4b50` (a branch that always faults in the original: needs an exemption), `0x0053740d`
(whole-game wrapper), `0x0040563c` and `0x0044054e` (over the instruction cap, and the derive of
parent `0x40ce15` times out at tick 0), `0x004405a4`, `0x004407d3`, `0x0044099f` (the `0x418138`
chain; `0x44099f` has 2 of 8 real states), `0x0050f83d`, `0x00513be7`, `0x0054bf98` (CPUID branches
the emulator can't vary), `0x005c0020` (font manager layout), `0x005d91d0` (a COM option to pin the
vertex-buffer length).

Tests: `python -m unittest discover -s tests` OK (1 skipped); `tests/test_layout_gen.py` and the
new `tests/test_phase2.py` pass.

# Phase 3 (same day): shared types, names and class clusters at accept time

Branch `desktop/phase3-types`. Ledger after it: accepted 5,942, accepted-runtime 320, deferred 138,
excluded 4,296, todo 2,167; 33.15% of game code bytes (32.70% before).

## P1. The sound crash with GP4 pinned to one core

`gp4re runtime launch` (new) starts GP4 suspended, sets the CPU mask from `[runtime] affinity=` in
`gp4hook.ini`, then resumes it; the hook logs `affinity process=0x.. system=0x..`. Run c1d: mask
0x1 confirmed in the log, step snapshots on. **It crashed anyway**, at race start (tick 703), at
`0x005ad919`: the same routine as `0x005ad79a` (a channel's IDirectSoundBuffer slot read from the
+0x25c table is null when the volume call is made). One core does not prevent it, so it is not a
two-CPU race; affinity is back to 0 (all CPUs) and is not the default for captures. Snapshots are
off again. c1d is imported (91 files, 942 derived callee states); the one `.cap` the crash cut
short is skipped by the importer now (`skipped_truncated`) instead of refusing the session.

## P2. Disk and the drives layout

What each capture session adds over the others (functions whose only states it holds): c1b and
c1c_2 nothing; c1b_2 6 open functions; c1c 11 open and 11 accepted; t1r1 107 accepted; t1r2 14
accepted. The owner freed space (15 GB free on C:), so nothing was deleted. `drives_0081ea08.json`
fixed (`\\` in the path string); `tests/test_layout_gen.py` no longer lists it as broken.

## P3. Rules 3 and 8

`AGENTS.md` rule 3: one goal at a time; shared types and evidenced names are written at accept time
(no per-file `Unknown_<addr>` struct or `FUN_` where a type or name exists); modernisation stays a
later pass. Rule 8: names are confirmed or provisional, provisional marked in the ledger and the
source comment, and may be written in bulk.

## P4. Types adopted

`tools/check_types.py` parses each proposed header and checks it against today's accepted code:
every access of the tied functions (`this` tracked from ecx, static instances by range) must land
on a field start with a width that fits, never straddle; for CarDynamicData and TrackSector the
adoption lists in `docs/types/` are checked instead. All 42 pass and compile on MSVC 19.44, so all
42 are copied into `include/gp4/types/` by `tools/adopt_types.py` (guard renamed, banner), with
every field's status in `include/gp4/types/ADOPTED.md`. Not adopted: none. Caveats: several headers
are mostly provisional (Class_005fa228 7 confirmed / 8 provisional, Class_005fa2f8 2/3,
Class_005fa7d4 1/4, the `Member_` types), and the linear scan does not see some confirmed fields
(listed in `build/types/check.json`). `layout_gen.py` now reads struct headers too (base classes,
nested structs, arrays, the `VTABLE:` comment): 51 `type_<Struct>` layouts.

## P5. Names imported

`tools/import_names.py` brings in `docs/names/proposed-*.tsv`: high confidence = confirmed,
medium/low = provisional; skipped when a different real name exists, the identifier is taken, the
files disagree, the address is not a start, or the name is not an identifier. 165 taken (108 new
confirmed, 49 new provisional, 6 raised to confirmed, 2 unchanged), 26 skipped (18 ambiguous rows,
6 existing, 0x0046f850's two spellings). Names: 69 -> 226 (120 confirmed, 106 provisional).

## P6-P8. Layout agent, claim order, readability lint

- `.claude/agents/gp4-layout.md` (opus): writes `specs/layouts/` and the headers directly in
  `include/gp4/types/`; `tools/hooks/guard.py --role layout` fences it (unknown roles fail closed).
- `work claim` order (`gp4re/clusters.py`): priority, twins, then class clusters (195 tables after
  splitting `docs/t3/vtables.json` at referenced starts; constructor/destructor first, leaves
  before callers), then size. `--cluster 0x<vtable>` claims one cluster regardless of the goal.
- `gp4re/readability.py`, run on every new candidate (not regress, not probe): the GP4_IMPL name
  must be the ledger's; PascalCase type names; no reserved identifiers; no per-file struct named
  like an adopted type; no `Unknown_<addr>` struct for `this` that matches 2+ fields of a tied
  shared type; no `GP4_FIELD` on a pointer of an adopted type at an offset where that type names
  a field of the same width. Tests: `tests/test_readability.py` (8). Over the older accepts the
  rules flag 90 files (the phase 6 list), 86 IMPL names differ from today's ledger names.
- Three fixes during the wave, each found by an accept: comma declarators and `Node* x` members
  (0x5bd9c0 slipped through), the `GP4_FIELD` rule (0x5bd350 and two audio accepts used raw
  offsets the header names), and a second argument's record is not `this` (0x5acad0, p3b01).

## P9. Acceptance wave: clusters 0x005f9c80 and 0x005fa138

Chosen as the clusters with the most methods covered by an adopted type: CAAudioDriverDX8EAX (11
open) and Class_005fa138 (19 open). 4 sonnet workers at a time (COUNT 1, CAP 8), opus for each
sonnet deferral.

| | functions | tokens | per accept |
|---|---|---|---|
| sonnet (10 workers) | 22 accepts | 761K | 34.6K |
| opus (4 escalations) | 4 accepts (one finished by the lead after an exemption) | 410K | 102K |
| all | **26 accepts** | 1,171K | **45.0K** |

Baselines: laptop 9.6K, desktop wave 15.2K per accept, both on 48-byte-or-less functions; these
methods average about 250 bytes (up to 2,177), with COM, SEH and long callee chains. About 15% of
the tokens went to four re-dos after the lint was tightened mid-wave (0x5bd350, 0x5bd9c0,
0x5ac7a0, 0x5ac8a0). Lead tokens are not counted.

**Readability:** all 26 accepts include their shared header (CAAudioDriverDX8EAX or
Class_005fa138), none declares an `Unknown_` struct, all pass today's lint; the 2 with ledger names
use them (`CAAudioDriverDX8EAX_Constructor`, `_Destructor`), the other 24 have no name in the ledger
and stay `FUN_`. The remaining `GP4_FIELD`s are at offsets the headers leave as padding; workers
listed fields to name (Class_005fa138 +0x138, +0x140, +0x170, +0x17c, +0x5c4..+0x5dc;
CAAudioDriverDX8EAX +0x268, +0x26c, +0x270, +0x278 = property sets).

**Lead actions:** 0x5bdb1c absorbed into 0x5bd9c0 (a false start: its `pop ebx; ret 4` closes
0x5bd9c0's own frame); coverage exemption for 0x5bd540's two blocks after operator new returns null
(the null then reaches 0x5cd2c0 as ecx and faults); five requeues with notes.

**Deferred (4), each with its reason:**
- 0x005ac930: calls DirectSoundEnumerateA (ends a case external), SEH, deferred callee 0x5ae270:
  needs a COM model for the enumeration and IKsPropertySet.
- 0x005ae660: wrapper over todo 0x005ae6a0 (DirectSound Lock + memset); about a quarter of cases
  fault in the original under the Lock model: accept 0x5ae6a0 first or a Lock-sized layout.
- 0x005bff30 (sonnet, then opus): the create path always faults in the original: constructor
  0x5cf850 sets a font through the font manager 0xb2ec28, which is empty in the image: needs a
  font-manager/string-list layout.
- 0x005ce930: every path with a handler calls todo 0x005c3aa0, which reads the wall clock
  (GetSystemTimeAsFileTime, external), so only half the branches can run: needs a clock model.

Weak passes recorded in the workers' `needs` (strengthen later): 0x5b40e0 (discarding vtable
stubs), 0x5ad9f0 (an aliasing path), 0x5acad0 (streamed-file path; EAX state pinned), 0x5bdb20
(non-empty tables), 0x5be210/0x5be620/0x5be8a0/0x5be6e0/0x5be7b0/0x5bde00/0x5bdff0 (todo callees
pinned to short paths), three accepted-runtime with emu skipped for the clock.

## P10. Nightly task

Windows task "GP4RE nightly", 03:00 daily (`tools/nightly.cmd` -> `tools/nightly.py`): full
regress (`tools/regress_batch.py --all --jobs 4`), Ghidra re-export, `tools/nightly_probe.py`;
logs and `summary.json` in `build/nightly/<date>/`; it skips everything under 5 GB free. Runs as
the owner's user, so the PC must be on and logged in. `regress --changed` was not run at this
checkpoint: the `verify.py`/`capture.py` edits change every fingerprint, so it equals the full
regress the task runs tonight; the 26 new accepts were regressed now (`build/phase3/regress-wave.log`). Result: 25 of 26 pass. **0x005acad0 is
inconclusive** in regress: 1 of 185 cases is invalid for the original (a fault in CRT code at
0x5dc535, under the file-open path), a case the accept's 200 never drew. Ledger state left as is
(regress never changes states); its spec needs bounding there before the next strengthen pass.
