# Devin Session 2026-12-20 (Lane A, GetAsyncKeyState + driver report fix + D13 closeout)

Worktree `ogp4-devin`, branch `devin/asynckeystate-01` from `origin/main` after PRs #125/#126 merged.
Three small pieces from the driver report and the Devin task list. No ledger authority was used.

## GetAsyncKeyState model

`user32.dll!GetAsyncKeyState` was unmodelled while several accepted functions carry
`emu=skip:win32 GetAsyncKeyState` (0x005105ad, 0x00510676, 0x00510bf3, more) and two driver-report
deferrals name it as the blocker (0x00493aa0: the unconditional call on the bl==0 path ends every
case external, so the 12 post-API blocks can never earn coverage; the 0x493c96..0x493d8f blocks same).

The model (`gp4re/stubs.py`): seeded per-call key state, 75% up, otherwise the down bit 0x8000 with
or without the pressed-since-last-call low bit. Draws come from `key_rng`, a stream of its own like
the wall clock's, so modelling the call shifts no other draw of any case - existing passes are
unaffected, and per-case determinism keeps the original and reconstruction runs identical.

Tests in `tests/test_stubs_module.py` (5 new): registration and arity, only valid key-state values,
both up and down occur over a sequence, per-seed determinism, and the shared rng stream is untouched
by key draws.

End-to-end evidence: the archived deferral candidate `build/scratch/00493aa0/cand.cpp` (copied
unmodified, then with only the `; emu=skip:win32 GetAsyncKeyState` suffix deleted) was verified in
this worktree. Its deferral said the 12 post-API blocks could never earn emu coverage (59/72
observed, 90% required) because the unconditional GetAsyncKeyState call ended every case external.
With the model: lint PASS, build PASS, shape PASS tier B, **emu PASS 200/200 valid cases, 72/72
blocks, 71/72 branch directions** in 14.6 s - full T1, no skip. The one missing direction
(0x493cec:taken) and the 4 unvaried CRT-state bytes are lane-C strengthening, not model gaps.

## Driver `--report` console crash

`tools/laneb_driver.py --report` wrote report.md fine but crashed printing it on the PC's cp1252
console (`UnicodeEncodeError: 'charmap' codec can't encode character '\u2192'` - worker needs text
contains unicode arrows). The print now reconfigures stdout with `errors="replace"`; the utf-8 file
is unchanged. Reproduced on this machine before the fix; after it, the full report prints.

## D13 closeout: the driver's first run

D13's done-when is met on the evidence in the main checkout's `build/laneb/driver.jsonl` (54 records
at this writing):

- the fence check passed under `devin -p` as-is: worker dv081's probe write outside build/scratch/
  was blocked and the lead-only command was blocked (`write_blocked: true, sweep_blocked: true`),
  so no permissions allow-list fallback was needed;
- the first 20 workers after the fence: dv082-dv100 bands big-ready on swe with the free ladder's
  swe-2-1-max retries at dv088/dv097/dv099; 13 of the 20 returned accepts (0x005cf100, 0x004c2500,
  0x0048d8d0, 0x004ab790, 0x00456190, 0x004cb100, 0x00504da0, 0x00453ab0, 0x005b8490, 0x004afbd0,
  more in their summaries), 2 returned without a summary (dv090, dv096 - dead-worker recovery path),
  the rest deferred with needs;
- `--report` D11 measures at this writing: band passes 18 accepted / 41 workers (55% accept rate,
  0.9 accepts per worker-hour); the max ladder 1/11 - the ladder mostly confirms deferrals, which is
  its job.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `tests.test_stubs_module`: 13/13 OK (5 new);
- `tests.test_laneb_driver tests.test_dep_fingerprint tests.test_stubs_wallclock
  tests.test_emu_soundness tests.test_com_model tests.test_gate_soundness`: 111 run, OK (5 skips -
  the usual heavy capture replay classes);
- `python -m compileall -q gp4re tests tools` and `git diff --check`: pass.

## For the lead

- `0x00493aa0` is ready for re-accept as a no-model batch: delete the skip suffix from the archived
  candidate's GP4_IMPL and `work try --accept` - verified here at full T1 (200/200, 72/72 blocks,
  14.6 s). dv095's other need (the coverage waiver or in-game verification) still stands, as does
  the 0x493cec:taken direction.
- Same for the `emu=skip:win32 GetAsyncKeyState` family (0x005105ad, 0x00510676, 0x00510bf3 and the
  0x493c96 blocks of dv097's target): their skips may now be removable the way the
  EnterCriticalSection ones were (SESSION-2026-12-20-lanea-6.md) - probe cases will say.
- This PR touches `gp4re/stubs.py`, so by the D14 slicing only functions whose imports reach
  GetAsyncKeyState re-verify at the next nightly - the first real exercise of the sliced fingerprint.

## Next

- D7 (lifter evaluation) is the large remaining lane-A item.
- Watch whether the 0x00493aa0 retry reaches its post-API blocks; if key-press draws send cases down
  faulting paths too often, the 75/25 weighting may need a spec-level pin instead.
