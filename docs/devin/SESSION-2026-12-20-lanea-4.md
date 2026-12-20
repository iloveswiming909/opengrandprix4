# Devin Session 2026-12-20 (Lane A, GetInfo + MoveFileA models)

Worktree `ogp4-devin`, branch `devin/getinfo-movefile-01` from `origin/main` after PR #121. This pass
took the two small oracle models left open in `docs/SESSION-2026-12-19-desktop-p7.md`: the
`IDirect3DDevice8::GetInfo` model of item 25 and the `MoveFileA` model of item 24. The rest of items
24-25 (layouts, bounds, the paired null/capacity heap fill) was not attempted. No ledger authority was
used.

## Item 25: `IDirect3DDevice8::GetInfo` (0x0044d190)

`GetInfo` was the one device-vtable method that ended every case external ("GetInfo results are not
modelled"). 0x0044d190 (`DeviceDiagnosticsDump`) calls it through vtable slot `+0x104` with the
driver-private ids 5 and 6 and sprintf's the struct into a debug string; the struct bytes are
driver-specific, so exact bytes cannot matter to the reconstruction - only determinism does.

`gp4re/com.py` now models it:

- the output struct is filled with `DevInfoStructSize` seeded bytes (capped at `MAX_INFO = 0x1000`;
  GP4 passes 8 and 0x160), so whatever the caller reads back is identical on both sides of the
  differential run;
- a NULL struct pointer or a zero size returns `D3DERR_INVALIDCALL`, the way the other methods treat
  bad output arguments;
- the usual 1-in-8 failure injection (`D3DERR_INVALIDCALL`) still applies - real drivers refuse
  unknown ids - and a failed call writes nothing, so both outcomes are covered over enough cases;
- the id, struct address and size were already part of the standard call log, so a reconstruction
  that passes a different id or size fails the comparison.

Tests (`tests/test_com_model.py`, real oracle on synthetic x86): identical calls pass; a different
id or a different size fails with `GetInfo` in the mismatch; no case ends external at `GetInfo`
(the regression this item asked about: before the model every case did).

## Item 24: `MoveFileA` (0x0054c39b)

`SaveSystemTxt` renames `f1system.txt` to `f1system.bak`; every case reaching the rename used to end
external. `gp4re/stubs.py` now models `kernel32.dll!MoveFileA`: seeded success (6 of 7) or failure,
both paths logged by content. The fake file system does not track names - `CreateFileA` gives every
open its own seeded data - so a rename has no later file effect to model, exactly like the existing
`DeleteFileA`/`SetCurrentDirectoryA` path operations. The return value is deterministic per seed, so
branches depending on it are covered in both directions over enough cases.

Tests (`tests/test_emu_soundness.py`): an oracle-level differential pair proves the paths are
compared (a reconstruction renaming to a different name fails with `MoveFileA` in the mismatch, the
identical pair does not fail); a unit test proves per-seed determinism, that both outcomes occur
across seeds, and that both paths are in every log entry. The tests sit away from PR #122's insertion
point in the same file so the two merges do not conflict textually.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `tests.test_emu_soundness`: 56/56 OK (incl. the 2 new MoveFileA tests);
- `tests.test_com_model`: 14/14 OK (incl. the 3 new GetInfo tests);
- `tests.test_dep_fingerprint tests.test_stubs_module tests.test_ckpt8_rules tests.test_shape_compiler_implied`:
  39/39 OK - the D14 per-import slicing picks up the new `STUBS` entry without changes;
- `python -m compileall -q gp4re tests` and `git diff --check`: pass;
- `tests.test_stubs_wallclock` has the same 4 pre-existing errors as origin/main (`casegen` missing
  the `heap_base` kwarg); the fix for those is already in PR #122, unrelated to this change.

## For the lead

- 0x0044d190 can be requeued once this lands: its only blocker was the unsupported `GetInfo`
  (v1.cpp in `build/scratch/0044d190/` may just need a re-try).
- 0x0054c39b still needs the lane-C combined layout (pool_005387dc + slots_005388ed + pool_00538921)
  before the rename path is reachable; `MoveFileA` is no longer a reason to skip.
- The win32/com protocol module lists of modelled APIs (lead-owned `prompts/`) can now include
  `MoveFileA` and `IDirect3DDevice8::GetInfo`.
- This PR touches `gp4re/stubs.py` and `gp4re/com.py`, so under D14's slicing only functions that
  reach `MoveFileA` or the D3D8 device COM model reverify, not the full set.
