# Devin Session 2026-12-19 (Lane A, third pass)

Worktree `ogp4-devin`, branch `devin/ckpt9-gate-stubs-02`. This pass continued the checkpoint list in
`docs/SESSION-2026-12-18-desktop-p6.md`: items 8, 9, 11 and 14. No ledger authority was used; the lane-B
leftovers visible in the worktree (`docs/devin/SESSION-2026-12-19-laneb.md`, `src/gp4/c/0045/00457710.cpp`,
and the scratch `nul` file) are deliberately not part of this PR.

## Lane A items

| Item | Work | Evidence/tests |
|---|---|---|
| 8, heap-owned spec pointers | Added `@heap` ownership to pointer fills (`ptr[0x40]:bytes@heap`, inline struct fills, and `"heap": true` in JSON layouts). Case generation allocates those pointees in the modelled process heap and records their exact block sizes; `ImportStubs.reset` installs them before the target runs, so `HeapReAlloc`, `HeapFree` and `HeapSize` accept them. Capture replay adopts captured heap regions as pre-existing heap blocks, while regions outside the emulator heap do not move the synthetic allocation floor. | `test_heap_owned_spec_pointer_can_be_reallocated`, `test_heap_owned_pointer_generation_and_layout_form`, capture replay tests |
| 9, stable stack addresses | Added evidence-scoped strided ranges to `specs/memory_exempt.json` (`count` + `stride`) and used them for the 32 write-only frame-address fields written by `0x0046b080`. The evidence is in the JSON: a complete dword-immediate scan finds the record base only in `0x0046b080` and no reader of the fields; comparing the absolute esp bytes would test compiler frame layout, not behaviour. Added `gp4::current_esp()` so readable C++ can still write the genuine frame address without inline asm. Added `specs/layouts/fmt_0046b080.json` for the plain allocation tags used at every observed call site. | `tests/test_memory_exempt.py`; native `current_esp` test; an uncommitted scratch reconstruction of `0x0046b080` reached emu PASS 60/60 valid cases, 3/3 blocks and 2/2 branch directions. The remaining unvaried bytes were CRT/static text bytes, not the record or line inputs. |
| 11, COM/file models | Vertex/index buffer locks now use the seeded or inherited object length. Added the flattened `ID3DXMesh` vtable and model: state-sized vertex/index/attribute buffer locks, child vertex/index buffers inheriting mesh sizes and format/options, and `GetAttributeTable` at vtable slot `+0x48` with count query, capacity failure and covering 20-byte `D3DXATTRIBUTERANGE` rows. Added `meshobj_00466ca0.json`. `Machine.call` now passes a wall-clock timeout derived from the gate's remaining wall budget into Unicorn for original, hidden-input and reconstruction runs, so one corrupted/hung case cannot run past the gate budget. The CRT/fake-file path needed no further model change once exercised through the real init: a regression test proves fopen wrapper `0x0046b1a0` reaches `CreateFileA` and returns a non-null CRT stream. | `tests/test_com_d3d_lock.py`; `test_machine_call_wall_timeout_bounds_a_hanging_run`; `tests/test_crt_fopen.py` |
| 14, `call_regs_cdecl` stack mismatch | Root-caused the `0x0045bcc0` failure. It was not CRT SEH modelling: MSVC materialised the one-element argument array for the preceding `call_regs_stdcall` into the reconstruction's incoming `pp` slot (`[ebp+0xc]`), overwriting caller-owned stack memory. `call_regs_cdecl` now forwards scalar arguments for arities 1-6 instead of letting fixed array addresses escape into the naked stubs. `call_regs_stdcall` does the same: arity 1 has a naked scalar fast path, and arities 2-6 use noinline scalar ABI boundaries before the generic counted trampoline; larger calls keep the counted form. | native probes cover `stdcall`/`cdecl` argument order, register preservation and arities 1/2/6; the experimental `0x0045bcc0` regs reconstruction now passes lint/build/shape tier A and emu 20/20 valid cases with 7/7 blocks and 6/6 branch directions |

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`) and the real install through `GP4RE_EXE`:

- Focused suite: `test_emu_soundness`, `test_stubs_module`, `test_struct_fill`, `test_enum_callbacks`, `test_fence`, `test_com_model`, `test_capture`, `test_com_d3d_lock`, `test_memory_exempt`, `test_crt_fopen`, `test_pipeline.NativeAdapterTest`: **173/173 OK**.
- The final 173-test suite includes the capture heap adoption regression, capture format round-trips and capture replay pass tests.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.
- Representative accepted reconstructions using the changed register-call APIs compile/link after the scalar-forwarding change: `0x004513b0`, `0x00459330`, `0x0046b740` all pass the build gate.
- Targeted gates:
  - `0x0045bcc0` experimental regs candidate: PASS 20/20, full block/branch coverage.
  - `0x0046b080` experimental candidate: PASS 60/60, full block/branch coverage.

## For the lead

- `0x0046b080` is ready for a worker retry with spec shape
  `regs(edx:u32, arg0:ptr[0x40]:layout=fmt_0046b080) -> (eax, edx); gfields={0x00a05c34:u32[0..0x50], 0x009fb034:u32}`.
  The important semantics are: count gate `< 0x20`; format into a 0x400-byte local frame through `0x005dca00`;
  `_strncpy` at `0x005dba30` into the `0x110`-byte record; force record byte `+0xff` to NUL; write
  `gp4::current_esp()` at record `+0x100`; copy dword `0x009fb034` to record `+0x10c`; increment the count;
  return it in eax and leave that line dword in edx on the writing path (preserve input edx when full).
- `0x0045bcc0` is worth a worker retry under the fixed scalar-forwarding runtime; the previous j13/j21 CRT-free
  deferral evidence is obsolete.
- `0x004d8020` still needs target-specific input layout/coverage work. The fake-file mechanism itself is now
  regression-tested at the fopen wrapper, but this PR does not claim the whole parser function is solved.
- The strided memory-exemption form is deliberately evidence-scoped. It is not a general rule that all stack
  addresses in memory may be ignored; each range still needs proof that no game/library code reads it.

## Remaining checkpoint items

- Item 13 (`0x005b5a60` loop bound) and item 15 (the weak-pass strengthening list) were not attempted here.
- Item 11's parser target `0x004d8020` remains a worker/layout problem as noted above.
