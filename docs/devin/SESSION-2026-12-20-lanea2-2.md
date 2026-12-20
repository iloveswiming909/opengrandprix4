# Devin Session 2026-12-20 (Lane A2, Win32 time/message models)

Worktree `ogp4-devin2`, branch `devin/lanea2-win32-models-02` from current `origin/main`. This pass
took lane C batch 6's two import-model asks. No ledger authority was used and no game/install file was
touched; end-to-end checks used a copied backup ledger under `build/verifyhome-lanea2`.

## Lane C asks: FileTime conversions and no-message PeekMessageA

`gp4re/stubs.py` now models:

- `kernel32.dll!FileTimeToLocalFileTime` as a pure copy. The oracle's fixed timezone is UTC, so local
  time is the identity conversion; this is deterministic and exercises the CRT's conversion success
  path without machine-dependent timezone state.
- `kernel32.dll!FileTimeToSystemTime` as a pure unsigned FILETIME-to-SYSTEMTIME conversion. It uses
  the civil-from-days recurrence rather than `datetime`, so the whole 64-bit FILETIME domain (years
  1601..60056) converts instead of only datetime's year 1..9999 range. Random fake-file times are
  therefore valid inputs rather than an artificial failure mode.
- `user32.dll!PeekMessageA` as an empty queue: return FALSE and do not touch `lpMsg`. No message
  storage is fabricated and `PostMessageA` remains effect-free, as before.

The D14 dependency fingerprint test now also proves that the conversion helper is sliced into the
`FileTimeToSystemTime` model without over-marking `FileTimeToLocalFileTime`, and that `PeekMessageA`
is its own model unit.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `python -m unittest tests.test_stubs_module -v`: **20/20 OK**. Covers registration and stack arity,
  exact known FILETIME conversions (`1601-01-01`, `FT_BASE`, leap day/milliseconds), the full unsigned
  input domain, the UTC-local identity copy, no-message buffer preservation, and the five-argument
  PeekMessageA stdcall frame.
- `python -m unittest tests.test_dep_fingerprint -v`: **7/7 OK**.
- `python -m unittest tests.test_dep_fingerprint tests.test_crt_fopen tests.test_input_layouts -v`:
  **27/27 OK**.
- `python -m unittest tests.test_stubs_wallclock tests.test_emu_soundness -v` (run together with an
  erroneous nonexistent `tests.test_modeldeps` name): every real test passed, **70/70 OK**; the only
  failure was the mistyped module name itself.
- End-to-end scratch verification of lane C's prevalidated 0x0046b360 spec:
  `verify 0x0046b360 --file build/scratch/lanea2-win32/0046b360.cpp --cases 32 --json`: **pass, 32/32
  cases, 0 invalid, 1/1 target blocks**. The import counts confirm both new conversion models execute
  (60 calls each in the compared runs). The run also reproduced the item-34 warning for unvaried
  `0x009ee120+4` and `0x00b47c40+8`.
- A 12-case check of the already accepted `0x00513bfb` source no longer ends as `external:
  user32.dll!PeekMessageA`; cases now run deeper and stop at a fault in callee-side menu code
  (`fault@0x0053cde1`). That is input/state strengthening work beyond the import model, not evidence
  that PeekMessageA is still unmodelled.

## For the lead

Requeue / apply item by item:

1. 0x0046b360 - the lane C section-3 spec is validated end-to-end by the new models:
   `stdcall(ptr[0x10]:{0:u8{=0x2a,0x2e,0x73,0x67},1:u8{=0,0x2e,0x70},2:u8{=0,0x67},3:u8{=0,0x61}}, ptr[0x118]:bytes) -> i32`.
   Lane C asked to apply it directly once the models landed.
2. 0x0052d6d0, 0x00513bfb, 0x00513c05 and the 0x00531f9c wrappers
   0x005111fc/0x00512bee/0x00513a58/0x00513bfb/0x00513c05/0x00513c79 - PeekMessageA no longer needs an
   `emu=skip`/external stop. Requeue only for normal T1 strengthening; the first observed remaining
   blocker in 0x00513bfb is `fault@0x0053cde1`, not an import model.

## Next

- Item 34: runtime-state exclusions for the unvaried-input warning.
- Item 12: printer-path model for 0x00507a20.
