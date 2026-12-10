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

# Phase 4 (same day): caller liveness (C6), token trims, M3 tooling

Branch `desktop/phase4-liveness`. No worker wave apart from the step 6 re-tries.

## Q1. Nightly

The 03:00 task did not run last night: it was registered after 03:00 on 12-10 (Last Run Time
"never", result 267011). The `summary.json` stamped 03:26 is the phase 3 smoke test, with every
step skipped. An extra run, task "GP4RE nightly extra 20261210", started at 14:00 from the main
checkout on phase 3 code. Its full regress is reported in Q8. The phase 4 code reached the main
checkout only after it finished, because regress workers re-import `gp4re` when they are recycled.

## Q2. Owner decisions

Recorded in HANDOFF: the nightly task is approved and registered; Function ID databases are not
wanted (only the already-excluded CRT matched, and byte matching is dropped).

## Q3. Boundaries

`0x0043021c` is excluded as a misaligned fragment, not absorbed into `0x0042ff39`. It decodes one
byte inside `cmp ax, 0x400` at `0x43021b`; no branch or call targets it; its only reference is a
dword at `0x83fe4c`, one of three records (`0x0042021e`, `0x0043021c`, `0x0044021e`, each followed
by `0x0081d218`) whose siblings also land mid-function. The tails `0x4302e7`/`0x430329` stay
separate. The two agreed absorbs are applied: `0x00535541` into `0x535538` (378 bytes) and
`0x00544e45` into `0x544d1d` (341 bytes); `docs/boundaries/applied.tsv` was regenerated. The
answer is under `## Desktop answers` in `docs/laptop/REQUESTS.md`.

## Q4. Token cost of the phase 3 wave

Per worker transcript: each claim's share of its worker's final context, split by what filled it.
By claim events: 41 claims, 29 accepts counting re-dos, 1,171K tokens, 40.4K per accept (45.0K
over the 26 distinct accepts in P9).

| Size band | Claims | Accepts | Tokens | Per accept |
|---|---|---|---|---|
| 49-128 bytes | 6 | 5 | 109K | 21.8K |
| 129-256 | 21 | 18 | 535K | 29.7K |
| 257-512 | 7 | 4 | 189K | 47.3K |
| >512 | 7 | 2 | 337K | 168.7K |

Earlier waves at the same sizes: none. The 12-07 desktop wave and the laptop's waves took only
functions of 48 bytes or less: 16.0K per accept, 9.4K per claim. Phase 3's smallest band costs
21.8K, so tokens grow with size and the per-accept gap is mostly the size mix.

| What filled the context | Share |
|---|---|
| `work show` of callees and others | 21.5% (251K; 84% of those characters were callee bodies: disassembly or pseudocode) |
| system prompt + protocol core | 18.7% |
| tool-call overhead | 9.5% |
| protocol modules | 8.5% (99K; 15K of it the same module again on a later claim) |
| attempts written | 7.0% |
| type headers read | 6.1% (72K; 78% whole-header `cat`/`sed`) |
| gate output | 5.3% |
| own packet disassembly | 4.5% |
| pseudocode | 3.1% |

Trims in this branch:
- **Callee contracts in the packet.** One line per callee: its accepted spec, or for a todo callee
  its entry registers, flags, `ret` pop and suggested spec. The worker core says to `work show` a
  callee only when its body matters.
- **The shared-type slice.** Instead of the header, the packet lists the declarations at every
  offset the function touches (base classes included). For example, 0x5bd540 gets 14
  Class_005fa138 fields and 0x5ad930 gets 5 CAAudioDriverDX8EAX fields.
- **Each module once per session** (6-hour TTL; not for the lead).

Expected saving: callee lookups 75-150K (30-60%: the contract answers the "what does it read or
return" lookups but not every body read), type reads about 50K, modules 15K. That is 140-215K of
1,171K, 12-18%, about 45K down to 37-40K per accept. It gets measured on the next wave.

## Q5. Caller liveness (C6)

`gp4re/liveness.py` (cached in `analysis/liveness.json`, `python -m gp4re liveness [addr]`).
Per direct call site: a forward walk from the return address. A = what some path reads before
writing it; B = what is still unwritten at the caller's `ret`. Solved to a fixpoint,
`LiveOut(f) = ∪ A | (B & LiveOut(caller))`; a tail jump inherits its jumper's callers. Registers
are tracked in three parts (bits 0-7, 8-15, 16-31) and flags one by one.

- **Unknown callers keep the full set.** That means the address appears as a dword outside a
  resolved call table, there is no direct site, the source is an immediate pointer or entry, or a
  call site lies outside every decoded function. 1,675 accepted functions have unknown callers;
  4,579 have only direct callers.
- **Calls inside the walk** read the callee's LiveIn and write its MustWrite. Compiled callees get
  the ABI LiveIn (callee-saved, plus `ecx` for thiscall). A `call [IAT]` or `jmp [IAT]` is a Win32
  import (callee-saved only). In compiled code, `call [reg+disp]` reads `ecx`; in hand-written
  code an unresolved indirect call reads every register.
- **Saves.** `push r ... pop r` and `pushal ... popal` are saves and restores, not reads and
  writes. A pushed slot counts as read only when it is consumed: by a `ret N` callee, by
  `add esp` after a cdecl call, by an `esp` operand, by an unknown call, or at an exit. 1,438
  `pushal` routines were checked; none reads its frame.
- **VC6 narrow arguments** (`mov dx, [g]; push edx`) read only the part written.
- **Bounded call tables** (`cmp r, N; ja; add r, TABLE; call [r]`) resolve to their handlers, as
  in the 0x531f9c dispatcher. The dispatch site becomes each handler's caller.
- **Order independence.** A second pass uses pass 1's values in place of cut recursion cycles, so
  results no longer depend on query order.
- **Hand-written vs compiled.** `full_set` (what an unknown caller may read) is everything for
  hand-written code. For compiled code it is the callee-saved registers plus the scratch registers
  the original provably keeps.

**What the gates compare** (`compared()`, used by shape, emu and replay):
- `regs` routines: the live bits and live flags only.
- C conventions: the return value and `ebx`/`esi`/`edi`/`ebp` as before, plus live `eax` bits
  beyond the return, live `ecx`/`edx` bits and live flags.
- Restore set: live ∩ provably kept ∩ {`ecx`, `edx`, and `eax` for void functions}. The emu and
  replay gates model the restore before comparing, and `gp4re runtime install` writes the same set
  to `[preserve]` (the hook gained `eax`, bit 2). That replaces `preserve.py`'s fixed list.

On the 6,254 accepted functions with a spec: 704 compare more (627 more `ecx`/`edx`, 245 more `eax`,
68 more flags), 3,282 compare less (3,086 `regs` routines lose flags nobody reads, 1,825 lose
`ecx`), 2,268 are unchanged. Restore sets go from 664 to 440: 399 kept, 322 dropped (no caller
reads), 206 added. `tests/test_liveness.py` has 32 tests on synthetic images. (Numbers from liveness v15; v16 only widened the VC6 slot-reservation rule.)

## Q6. Re-verification and the C6 deferrals

Regress of the 704 functions whose set grows, `ecx`/`edx` first (`build/c6/regress.jsonl` in the
dev worktree): **545 pass, 25 pass pending the in-game check, 134 fail**: 58 `edx`, 40 `eax`, 31
`ecx`, 4 single flags, 1 hidden input, 1 shape. Of the failures with a verdict in the 14:00 phase 3
regress, 71 of 72 passed there, so these are new findings from the wider comparison, not
breakages. A typical one is 0x442cdf (`mov eax, 1; call 0x51f293; ret`): `edx` reaches the
0x531f9c dispatcher through 0x443abb, and 96 of the dispatcher's handlers read it. The shape
failure (0x5ab750, missing fall-through callee 0x5ab766) is the known class. **No ledger state
was changed**; the list is in `build/c6/fails.tsv` for a requeue decision.

C6 deferrals and regress mismatches:
- **0x0040a115** (accepted, `pf` mismatch in regress): **passes**. No caller reads its flags.
- **0x0053240a** (accepted, `pf` mismatch): still fails `pf`. It is handler 21 of the 0x531f9c
  table, so its caller is now known. But the dispatcher returns `eax` and the flags unchanged, and
  one of the dispatcher's callers (0x511974) has unknown callers, so `pf` stays in the set.
- **0x005c2450** (deferred): **accepted** on the first try (sonnet, 23.9K tokens) as
  `thiscall(ptr[0x100]:bytes) -> void`. Callers read only `ebx`/`esi`/`edi`/`ebp`, so neither the
  stack-derived `pf`/`af` nor `eax` is compared. 200/200 cases, full coverage, shape tier A.
- **0x005a7740** (deferred): **deferred again** (sonnet, 33.4K tokens, 3 attempts). The `regs`
  version matches except exit `ecx`, a stack address that callee 0x5aaf70 leaves behind. Its one
  caller, 0x4d01c6, only tests `al` and reloads `ecx`. Liveness still counts `ecx` as read
  because 0x4d01c6 is classed `asm-like` and is reached through a data pointer. Hand-written code
  with unknown callers keeps the full set, so `ecx` could pass back out through its `ret`. It
  unblocks if 0x4d01c6 is ruled compiled code (its body is VC6: x87 with slot reservations) or its
  vtable callers are resolved. Found on the way: a VC6 slot reservation with x87 work before the
  store (`push ecx; fld; fmul; fstp [esp]`) now counts as no read (v16).
- **0x005aaf70** (accepted): **passes** in the main checkout, using the `t1r1` captures.

## Q7. M3: the hooks-off vs hooks-on AI race (walkthrough; needs the owner at the PC)

Not run this session: it needs the owner to drive the game's menus, with the GP4 CD (or an image)
mounted in a CD-ROM drive (known gap 4). Everything else is ready. Each step is one command or one
action in the game; run the commands from the repository root with `.venv\Scripts\python.exe`.

**0. Once.** Mount the CD. `python -m gp4re runtime prepare` (the copy in `runtime/GP4` already
exists; the install itself is never touched). Snapshots stay off (`[snapshot] enabled=0`).

**1. What gets logged.** `python tools/m3_telemetry.py watch` rewrites `[watch]` in
`runtime/GP4/gp4hook.ini`: the sim clocks (`clock`, `step`, `stepper`, `dtms`, `dtfrac`, the FPU
control word) and, for each of the 22 `CarDynamicData` records at `0x0066fef0` (stride `0x41c`,
the adopted header), position, angles, speeds, steering, rpm, segment, fuel, last lap time,
damage. The `[telemetry]` tap at Sim_Step `0x004362cd` writes one row per sim step.

**2. Determinism first (hooks off, twice).** `set GP4RE_HOOKS=0` then
`python -m gp4re runtime install` (every hook listed, all off). `python -m gp4re runtime launch`.
In the game: the same track and settings every time, a race the player does not drive (all 22 cars
under AI control), no key presses until the end of lap 2, then quit to Windows. After it:
`python tools/m3_telemetry.py keep off`. Run it a second time and copy that log to
`build/m3/telemetry-off2.csv`; `python tools/m3_telemetry.py diff build/m3/telemetry-off.csv
build/m3/telemetry-off2.csv` must print "empty diff". If it does not, the race is not
reproducible as set up (a random seed from the clock, or input timing), and a hooks-on difference
would mean nothing: stop there and report the first differing step.

**3. Hooks on.** `set GP4RE_HOOKS=1`, `python -m gp4re runtime install`, the same race, then
`python tools/m3_telemetry.py keep on` and `python tools/m3_telemetry.py diff`. Exit 0 with "empty
diff" is M3 done: every watched value equal on every common sim step.

**4. If it diverges.** The diff prints the first step and the fields that differ. Bisect:
`python tools/hook_bisect.py init --all`, then per run `python tools/hook_bisect.py next`, the same
race, `keep on`, `diff`, and `python tools/hook_bisect.py result diverged` (or `same`), until one
suspect is left (about 13 runs for ~6,000 hooks). Requeue it with the evidence:
`python -m gp4re work requeue 0x<addr> --note "M3: first divergence at step <n> in <fields>,
bisect <date>"`.

Known risk: the sound crash at `0x005ad79a` (known gap 6) can end a run early; then the diff covers
the common steps only, and the run is repeated.

## Q8. The extra nightly's full regress (phase 3 code, 14:00-18:56)

6,262 accepted functions: **5,906 pass, 306 pass pending the in-game check, 50 fail**
(`build/nightly/20261210/regress.jsonl`). The baseline is the earlier regress logs on this PC; a
function with no earlier PC verdict passed at accept. No ledger state was changed.

**Used to pass, now fail (13):**

| Function | Before | Now |
|---|---|---|
| 0x0040b0ac, 0x00538a77, 0x005b4480 | regress pass | emu timeout at the 300 s wall-clock limit; the run had my dev-worktree jobs competing for the CPU until about 17:10, so re-run before acting |
| 0x0051bd23 | regress pass | emu timeout at 3,600 s (the same contention) |
| 0x00402fcd | accept | emu `edx`: original 0xffffffff vs 0; phase 3's old ecx/edx-for-asm-callers check. Under C6 this is a live-`edx` comparison |
| 0x004198c7, 0x0041b852, 0x004437d6 | accept | inconclusive: 1-2 of 200-600 cases invalid (the original faults), cases the accept never drew |
| 0x0040b526, 0x0041c5f7, 0x0042181c, 0x0043b8be, 0x0043c083 | accept | shape tier C: global Jaccard 0.5, one global missing or extra (0x63e18c, 0x638cd8, 0x675a55, 0x602dec/0x62d1d8). Low addresses with no earlier PC regress (the laptop regressed below 0x449410 on 19.52), so not necessarily new |

**Not passing before either (37):** 14 insufficient coverage, 14 shape tier C (mostly the known
single missing fall-through callee), 3 timeouts, 4 inconclusive with invalid cases, 1 skipped emu
whose original also faults, and 0x0053240a's `pf` (Q6).

## Q9. Acceptance check

- `python -m unittest discover -s tests`: 240 tests OK (1 skipped) in the main checkout after the
  merge. `tests/test_liveness.py`: 32 OK; `tests/test_m3_telemetry.py`: 4 OK.
- Deferrals re-tried and reported (Q6): 0x5c2450 accepted, 0x5a7740 deferred with its blocker,
  0x40a115 and 0x5aaf70 pass, 0x53240a still `pf` (its dispatcher path reaches an unknown caller).
- **M3: neither an empty diff nor a named divergence yet.** The runs need the owner (Q7). The
  tooling, watches and bisect are ready.

Tokens per accept this phase: 2 worker claims, 57.3K tokens, 1 accept: **57.3K per accept**
(28.6K per claim). Lead tokens are not counted. The token trims (Q4) were live for both claims.
