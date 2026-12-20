# Devin Session 2026-12-20 (Lane A1, D14 finer regress fingerprints)

Worktree `ogp4-devin`, branch `devin/lanea1-d14-fingerprint-01` from `origin/main` after PR #117.
This pass took lane-A item D14 from `docs/DEVIN-TASKS.md`: split the regress dependency fingerprint so
oracle-model edits do not reverify every accepted function. No ledger authority was used.

## D14: finer regress fingerprint

`gp4re/verify.py::dep_fingerprint` now separates three dependency classes:

1. the core gate, as before (`gp4re` gate modules, config, runtime, shared spec ranges), except the
   import/COM model files and the already per-function liveness cache;
2. per-import slices of `gp4re/stubs.py`, included only for modelled imports reachable from the
   function through the static call graph;
3. COM model files, included only for `com=` interfaces in the function's transitive spec/layout text
   or for reachable COM factory imports (`Direct3DCreate8`, `DirectInput8Create`,
   `DirectSoundCreate8` and `CoCreateInstance`).

The new `gp4re/modeldeps.py` parses `stubs.py` without importing it. For each `STUBS` entry it hashes
the implementing `ImportStubs` method plus the plain `self.method`/module-function/constant source
closure. Shared dispatch and reset state are included conservatively. Wall-clock initialisation is
added only to models that use wall-clock state, and enumeration-completion logic is added to
enumeration models even though `emu.py` invokes it externally. Unparseable or dynamic dispatch falls
back to the whole file; false positives are acceptable, missed dependencies are not.

Import reachability is computed once per regress fingerprint cache over `edges`/`func_imports` using
an SCC condensation, so cyclic call graphs neither recurse nor drop cyclic imports. A COM dependency
also carries the slice of the stubs heap/callback support that `ComModel` uses.

Liveness was already outside the core gate hash and remains per-function through
`liveness.entry_key(addr)`; a test now pins that a changed per-function liveness result changes only
through that entry.

## Tests and measurements

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_dep_fingerprint -v`: **7/7 OK**. Coverage includes the required
  stubs-only regression: editing only the ReadFile model marks the direct importer and an indirect
  caller as changed, while a HeapAlloc importer and a non-importer stay unchanged. Adding a new
  CreateFileA model invalidates exactly its previously unmodelled importer. COM tests cover a
  `com=IDirectSound8` spec versus a Direct3D spec and a DirectInput factory import, including the
  shared stubs allocator dependency underneath every COM object. Real-`stubs.py` slice tests cover
  method dependencies, allocator helpers and enumeration completion.
- `python -m unittest tests.test_dep_fingerprint tests.test_emu_soundness tests.test_gate_soundness
  tests.test_pipeline -v`: **82/82 OK**. After two small final refactors (an unused parameter and the
  COM-support shared-source list), `compileall` and the focused fingerprint suite were rerun clean.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.
- A copy of the 2026-12-11 backup ledger computed the whole import-reachability condensation in
  about 0.106 s (11,547 nodes). The real current `stubs.py` produces 89 distinct per-import slices
  with no whole-file fallbacks. In that stale backup, accepted functions reaching selected models were
  approximately: ReadFile 528, HeapAlloc 761, WriteFile 670, any modelled import 1,229, versus 6,388
  accepted rows. These are reachability measurements only, not a nightly runtime prediction.

## For the lead

- No requeue, naming or ledger action is needed for D14 itself.
- This PR changes `verify.py` and adds the fingerprinting module, so the first regress after merge is
  still expected to be broad under the old rule. The benefit starts with subsequent stubs/COM-only
  edits.
- The static slicer is deliberately conservative: shared `ImportStubs` reset/init/dispatch source is
  part of every import unit, and any unparseable/dynamic model table falls back to whole-file
  invalidation. Please review that trade-off before merging.
- COM slicing is at module-family granularity (`com.py`, `com_dx.py`, `com_dp.py`), not individual
  methods/interfaces. That still confines COM edits to COM-reaching functions; finer interface slicing
  would need a more careful treatment of the dynamic interface tables.

## Next

- Item 22's ReadFile failing-call mode remains open for A2.
- The non-oracle layout/heap/COM parts of checkpoint items 24-25 remain open.
- D15 (`work claim --peek`) is the next small lane-B driver tooling item, but belongs to the A2/tools lane.
