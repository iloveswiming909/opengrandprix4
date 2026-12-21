# Lane A2 session 2026-12-21-1: item 12 winspool printer path

Worktree `ogp4-devin2`, branch `devin/lanea2-winspool-01`. No ledger authority was used. End-to-end
checks used the copied ledger already present at `build/verifyhome-lanea2`; the game install was read only.

## Change

`gp4re/stubs.py` now models the winspool imports used by `0x00507a20` and its printer-selection callee chain:

- `EnumPrintersA` level 4, with seeded machine shapes: no printers, one printer, small lists and lists over
  GP4's eight-entry clamp. Enumeration writes real `PRINTER_INFO_4A` records and inline strings, honours the
  required-byte count and returns `ERROR_INSUFFICIENT_BUFFER` for size probes.
- `OpenPrinterA` / `ClosePrinter` with seeded per-printer open failures and handle validation.
- `DocumentPropertiesA` size queries and DEVMODEA output, with a seeded public-plus-driver-data size.

The printer stream has its own seed, so adding these models does not shift the other per-case random draws.

## Validation

Using the main checkout venv with `PYTHONPATH="tests;."`:

- `python -m unittest tests.test_winspool_stubs tests.test_stubs_module tests.test_dep_fingerprint -v`:
  **34/34 pass**.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.
- Original-only probe of `0x00507a20` without the GetVersion skip and with `globals=layout=pool_005389b9`:
  **60 valid / 64 cases**, 4 timeouts; coverage **6/6 blocks**, **5/6 branch directions**. No blocks are
  missing; only `0x507a75:taken` is missing, the `GlobalAlloc` failure edge rather than a winspool edge
  (`build/scratch/00507a20/probe-winspool.json`).
- Full differential verify of the unmodified accepted body with the skip removed: lint/build/shape pass;
  emu reaches case 3 with 0 invalid inputs and then fails bit-exactly on
  `edx: original 0x00000000 vs reconstruction 0xc0de0300`
  (`build/scratch/00507a20/verify-winspool.json`). This is now reconstruction correctness/liveness work,
  not an unmodelled winspool import.

## For the lead

1. Requeue `0x00507a20` for a normal worker retry without `emu=skip:win32 GetVersion`; the printer path is
   now modelled. The first exposed defect is the edx mismatch above.
2. If allocation-failure coverage is wanted for `0x507a75:taken`, use the existing allocfail pinning in the
   spec; it is not a winspool blocker.
3. This touches `gp4re/stubs.py`; under the current reset-dependency closure expect a broad dependency
   fingerprint refresh even though only winspool importers gain new behaviour.

## Next

- Continue the A2 checkpoint list after item 12, prioritising items whose blockers are import models rather
  than input layouts.
