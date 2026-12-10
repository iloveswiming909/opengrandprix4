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
