# Lane A1 session 2026-12-22-2: timeout hotspot diagnostics

Worktree `ogp4-devin`, branch `devin/lanea1-timeout-hotspots-01` from current `origin/main`.
No ledger authority was used and no game/install file was touched.

## Problem

Lane B repeatedly defers or reports inconclusive tries whose **original** times out inside an
expensive callee or loop without saying which function the worker should bound, pin or model.
Current examples in `build/laneb/report.md` include the fixed renderer sweep `0x0050b27e`,
the COM cube-face pixel loops at `0x004623a0` / `0x004515f0`, and large ready functions such as
`0x004405a4`. The old output only said where execution happened to be when the instruction or
wall budget stopped it; that address alone often is not the owning function.

## What landed

`gp4re/emu.py`:

- `Machine` now receives the verifier's function-start set and keeps a cheap execution sample
  during each run (one sample every 64 executed instructions).
- Samples are counted both by exact EIP and by owning GP4 function start. They are diagnostic
  data only: they do not affect coverage, memory comparison, register comparison or verdicts.
- A timeout `RunResult` carries the sampled hotspot summary. When the original invalidates cases
  by timing out, the emu gate returns `invalid_hotspots` beside the existing grouped
  `invalid_sites`.

`gp4re/capture.py` threads the same function-start set into replay/derived-capture machines, so
capture-side timeout diagnostics do not silently lose the owner attribution.

`gp4re/work.py` appends up to two hotspot entries (ordered by the number of invalid cases at
that site) to `emu inconclusive` explanations. `gp4re/cli.py` prints the same line under
`work probe`'s stopped-site list. Both files are non-gate modules.

Example shape:

```text
hotspot samples: fn 0x00401020~100%; eip 0x00401020~100%
```

## Tests

- `tests.test_emu_soundness.OracleSoundnessTests.test_timeout_reports_hotspot_function`:
  a target calls a tight-loop callee; the original-only probe times out and the emu result
  attributes the hotspot to the callee, not merely to the caller or final EIP.
- `tests.test_try_brief.BriefTests.test_inconclusive_why_includes_timeout_hotspots`:
  the worker-facing explanation retains the hotspot text.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `python -m compileall -q gp4re tools tests`: pass.
- `python -m unittest tests.test_try_brief tests.test_capture -v`: **48/48 OK**.
- `python -m unittest tests.test_emu_soundness -v`: **63/63 OK**, including the wall-clock
  timeout regression test.
- `python -m unittest discover -s tests -v`: **674 run, 670 pass, 7 skipped, 4 failures**.
  The same four failures reproduce unchanged on clean current `origin/main` in the lane A2
  worktree, so they are pre-existing checkpoint breakage rather than fallout from this branch:
  - `tests.test_com_dplay.DirectPlayModelTests.test_vtable_slots_and_stub` (`IKsPropertySet` index 20 vs pinned 19);
  - `tests.test_com_ksproperty.KsPropertySetTests.test_interface_tables` (same index pin);
  - `tests.test_pipeline.OracleTests.test_oracle_catches_swapped_outputs` (lint fails before emu);
  - `tests.test_readability.Lint.test_gp4_field_on_shared_type` (two current `Class_005fa138` fields are flagged where the test expects one).
- Earlier in this worktree the wall-timeout test once failed because the measured elapsed time
  read as `0.0`; it passed alone then and passes in the final full suite above. No oracle-code
  path was changed in response.

## For the lead

1. **Fingerprint impact:** `gp4re/emu.py` and `gp4re/capture.py` are shared core-gate modules.
   Merging this PR moves `_gate_version` and therefore broadly re-verifies accepted functions at
   the next regress, exactly like prior oracle changes. `gp4re/work.py` and `gp4re/cli.py` are in
   `_NON_GATE` and do not contribute to that cost. Time the merge with other core-gate work if possible.
2. The hotspot percentages are sampled approximations, not proof of total cost. They are meant to
   tell the worker which callee/input loop to inspect first; the verifier still decides the retry.
3. No function was requeued here. Once merged, timeout deferrals whose new output names a callee
   can be handled by the normal lane-B ladder or the lead's targeted requeue list.

## Next

Lane A1 has no numbered open row. Useful follow-up engineering, only if the lead asks: aggregate
hotspots across all invalid cases rather than keeping the first summary per site, and include the
same one-line attribution in the lane-B driver's machine-readable deferral/report rows.
