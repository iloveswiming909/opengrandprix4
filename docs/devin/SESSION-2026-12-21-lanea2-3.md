# Devin Session 2026-12-21 (Lane A2, runtime-state diagnostic)

Worktree `ogp4-devin2`, branch `devin/lanea2-runtime-state-03`; `origin/main` was merged before
validation. This pass finished checkpoint item 34. No ledger authority was used and no game/install
file was touched; the end-to-end check used the copied ledger under `build/verifyhome-lanea2`.

## Item 34: runtime-state exclusions for unvaried-input warnings

`specs/runtime_state.json` now records evidenced runtime-initialised ranges that are coherent process
state rather than input shape:

- the D3DX active vector/matrix implementation table `0x009e8580..0x009e8664` and dispatch state
  `0x009e8754..0x009e8758` (the never-written source table stays in `specs/constants.json`);
- the CRT TLS index `0x009ee120`;
- CRT `start_tics` `0x00b477b0..0x00b477b8`, including lane C batch 9's clock evidence;
- the CRT LC_CTYPE locale handle `0x00b47830`;
- CRT lowio fd-table capacity `0x00b47c20`;
- the CRT heap handle/type pair `0x00b47c40..0x00b47c48`.

`gp4re/emu.py` treats those ranges, and lead-proven image constants, as exempt only from the
unvaried-input diagnostic. The file is diagnostic-only: it does not weaken comparison and does not
license fuzzing or overwriting the state.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `python -m unittest tests.test_emu_soundness tests.test_dep_fingerprint -v`: **69/69 OK**.
  The new synthetic test first proves an unvaried dword normally produces the warning, then proves
  patched runtime-state and constant ranges suppress it. A second test loads the real
  `specs/runtime_state.json`, checking every evidenced range and half-open range end.
- `python -m py_compile tests/test_emu_soundness.py gp4re/emu.py`: pass.
- `python -m json.tool specs/runtime_state.json`: pass.
- `git diff --check`: pass.
- End-to-end scratch verification of lane C's 0x0046b360 candidate on the copied ledger:
  `verify 0x0046b360 --file build/scratch/lanea2-win32/0046b360.cpp --cases 32 --json` ->
  **overall pass; emu pass, 32/32 valid, 0 invalid, no warnings, no unvaried inputs**. This is the
  same probe shape that previously named `0x009ee120+4` and `0x00b47c40+8`.

## For the lead

No requeue is needed for item 34 itself: it changes only a diagnostic, not generated inputs or the
comparison oracle. Rows whose only residual warning was one of these CRT/D3DX ranges can now be read
as clean; in particular lane C batch 9's `0x005c7b30` clock-state bytes are covered.

## Next

- Item 41: full `D3DCAPS8` COM mocks for both `GetDeviceCaps` methods.
- Item 12: the 0x00507a20 printer/GetVersion-path model.
