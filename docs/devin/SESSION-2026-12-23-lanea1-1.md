# Devin lane A1 session, 2026-12-23 (1)

## Items done

- **Item 51 (gate/stack diagnostics).** The emulator now refills the undefined bytes below every
  callee's entry `esp` with the same address-dependent fill in both runs. Dead residue left by
  different reconstruction frames can no longer leak into a later callee's unwritten locals.
  Full `work try` failures also carry a bounded generated-input hex dump and a modelled-import
  trace with arguments and results centred on the first difference.
- **Item 46 (DXT cube-face oracle/model).** `IDirect3DSurface8::GetContainer` now returns the
  persistent parent texture for a surface handed out by `GetCubeMapSurface` when the matching
  texture IID is supplied, and fails cleanly otherwise. Retried `build/scratch/004623a0/v7.cpp`
  unchanged: the failure is no longer the case-0/case-127 uninitialised-noise shape. It now reaches
  case 22, where the original's next modelled call is `IDirect3DSurface8::LockRect` while the
  reconstruction makes further `GetModuleHandleA('d3d8.dll'/'d3d8d.dll')` calls. The try output
  includes the generated input dump and the import trace needed to debug that real divergence.

## Tests

- `python -m unittest tests.test_emu_soundness tests.test_input_layouts tests.test_stubs_module -v`:
  105 tests, OK.
- `python -m unittest tests.test_com_d3d_lock -v`: 14 tests, OK.
- Retry evidence: `build/lanea-work/verify-004623a0b.json` (copied in the worktree only).

## For the lead

- `0x004623a0`: requeue only if a worker should use the new case-22 input/import evidence; the
  oracle/model blocker from item 46 is closed, but `v7.cpp` is not accepted.

## Next

- Watch the first checkpoint merge for regress cost from the call-boundary stack fill; it is the
  correctness-first implementation and can be optimised if nightly timing shows it hot.
