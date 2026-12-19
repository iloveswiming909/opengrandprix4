# Devin Session 2026-12-19 (Lane A)

Worktree `ogp4-devin`; follow-up work was split into independent linked worktrees before PR creation. This session continued the checkpoint-leftover COM/liveness work and then implemented the next-checkpoint oracle items in `docs/DEVIN-TASKS.md` lane A. No ledger authority was used: validation was `python -m gp4re verify` / `work probe`-style inspection only.

## Pull-request split

- `devin/ckpt8-leftovers-01`: DirectPlay `CoCreateInstance` model plus library-callee caller liveness. This was already in progress at session start and is deliberately separate from the oracle work.
- `devin/oracle-fixes-01`: uninitialised-stack handling, Direct3D texture locking/dimensions and CRT stream input layouts.
- `devin/guard-lanea-01`: the lane-A hook false-positive fix.

## Oracle changes

### Uninitialised stack

`gp4re/emu.py` now fills one page below the call frame with a deterministic address-dependent byte pattern before applying per-case caller-stack noise. Bytes in the callee frame that were never written therefore compare equal between the original and reconstruction instead of being reported as hidden caller inputs; undeclared caller-owned slots above entry ESP still vary per case.

Regression tests cover both sides:

- `[esp-0x20]` read before write passes when original and reconstruction do the same thing;
- `[esp+4]` with no declared arguments is still a hidden input.

Real-function evidence: the previous `0x00463160` probe no longer stops as an undeclared-stack mismatch after constraining its first argument. It reaches broad differential execution: 190/200 cases compared equal, 10 cases invalid because the original faults at `0x004634e2`; coverage 40/42 blocks and 43/50 branch directions. This is not an accept, but it demonstrates that the oracle blockage moved from hidden-stack noise to real input validity/coverage.

### Direct3D texture lock model

`IDirect3DTexture8::LockRect` now accepts a rectangle whose left/top are nonnegative and whose right/bottom exceed the level dimensions. Such a rectangle receives a separately allocated backing store sized for the requested rectangle, while rectangles inside the level continue to use the normal whole-level backing with the correct pitch/offset. Malformed or negative rectangles still fail with `D3DERR_INVALIDCALL`.

Seeded synthetic texture dimensions are now bounded to `1, 2, 4, 8, 16`. This avoids multi-minute pixel-loop cases caused by random 256x256-style synthetic textures while retaining realistic small power-of-two sizes.

Real-function evidence:

- `Rend_UploadPalettedTile`/`0x004a61a0` now reaches the emu gate rather than dying because every lock rectangle is unusable. Its remaining failure is candidate semantics, not evidence for further lock relaxation: the original reuses the first caller argument slot as the row countdown in the 32-bit path (it ends as zero), while the probe candidate leaves the initial height there. In the 16-bit path the original writes only the low byte of that slot for the special-format flag.
- `CGP4Manager__TextureColourModulate`/`0x004515f0` passes all gates with the corrected ledger name: build pass, shape tier A, 200/200 compared cases, 53/55 blocks and 51/60 branch directions. Missing blocks are `0x45163c` and `0x4516a6`; this is a real pass, not a forced one.

### CRT stream layout and the `0x005d42c0` experiment

Added `crt_filex_nul` and `crt_stream_table_nul_00b476f8` layouts. They model enabled user-buffered CRT streams with `_cnt` at least 151; the byte positions immediately after the 149-byte serialisation prologue are controlled.

The probe exposed an important correction to the original premise: `0x005dc5d8` is the CRT **fwrite-style** body, not fread. Its copy writes user memory into the stream buffer and `0x005ce320` serialises many object fields to the stream. Therefore bytes in the stream cannot terminate `0x005d42c0`'s loop. The terminating bytes are the object string pointed to by `this+0x2bc`.

With the cursor input changed to first byte nonzero / second byte NUL and a corrected probe body, the experiment passes completely:

- 200/200 compared cases;
- 3/3 blocks;
- 2/2 branch directions, including `0x005d42e8:taken`;
- no invalid cases.

That same input exposes a real bug in the currently accepted `0x005d42c0` candidate: it never increments `p`, so a nonzero first byte makes it loop on the same byte forever. The original increments `esi` before each one-byte fwrite. The fixed probe used only for oracle validation lives at `build/probe-candidates/005d42c0-cursor-fixed.cpp`; it was not written to `src/` because only `work accept` may do that.

## Lane-A guard fix

The guard change is in the separate guard PR. It does three narrow things:

- normalises MSYS `/c/...` paths regardless of Python's host `os.name`, matching the Windows Git Bash commands Devin actually emits;
- narrows the worker marker to `GP4RE_AGENT=` so lane A's own non-lead `work show/probe/try` verification commands are not misclassified as worker commands;
- checks lead-only `gp4re` subcommands before the lane-A worktree bypass, so operating in the worktree does not silently unlock lead-only commands.

Focused guard regression suite: 16/16 passed.

## Validation run in the oracle worktree

Focused unittest runs passed:

- `test_com_d3d_lock.py`: 3/3;
- `test_enum_callbacks.py`: 36/36;
- `test_emu_soundness.py`: 48/48.

The DirectPlay/liveness split was validated before separation with `test_com_dplay.py` 5/5 and `test_liveness.py` 34/34. A final whole-tree unittest discovery is still recommended before merge because these worktrees intentionally contain independent subsets.

## For the lead

### `0x005d42c0` candidate/spec correction

The accepted source should increment the cursor and merge the byte read at that cursor each iteration, roughly:

```cpp
uint8_t ch;
do {
    result = gp4::cdecl_<0x005c2910, int32_t>((int32_t)p, 1, 1, handle);
    ch = *p++;
    result = (int32_t)(((uint32_t)result & 0xffffff00u) | ch);
} while (ch != 0);
```

The spec also needs the `+0x2bc` pointee to contain a nonzero first byte followed quickly by NUL, for example `ptr[0x20]:{0:u8[1..255],1:u8{=0}}`. The stream layout can remain useful to keep the 149-byte serialisation prologue in memory, but it is not what terminates the loop.

### `0x004a61a0` candidate correction

Do not relax `LockRect` further on the current evidence. The remaining caller-owned-stack mismatch is explained by the original's reuse of argument slots. In particular, in the 32-bit path `[esp+0x48]` (the first caller argument slot) becomes the outer row counter and is decremented to zero; the probe candidate leaves the initial height there.

### `0x00463160` invalid cases

All ten invalid cases in the constrained probe faulted the original at `0x004634e2`: the epilogue loads `eax=[esp+0x20]`, pushes it, then reads `[eax]`. On paths where the surface/lock output pointer remains null, the original itself faults. The next work should either provide a coherent surface/texture input layout so those paths are valid, or ask for narrow coverage waivers only for proven null-output paths.

### Proposed `0x00467b50` waiver evidence

The deferred null-index paths all manufacture a null pointer on an out-of-range index and then immediately dereference it. Suggested rows (lead-only; not applied by lane A):

| block | branch direction | fault | evidence |
|---|---|---|---|
| `0x00467b89` | `0x00467b76:taken` | `0x00467b8b` | index >= count zeroes eax, then `mov ecx,[eax+0xc]` |
| `0x00467c25` | `0x00467c12:taken` | `0x00467c27` | index >= count zeroes edx, then `mov ecx,[edx+0xc]` |
| `0x00467c5a` | `0x00467c47:taken` | `0x00467c5c` | index >= count zeroes ecx, then `mov edx,[ecx+0xc]` |
| `0x00467c8a` | `0x00467c77:taken` | `0x00467c8c` | index >= count zeroes ecx, then `mov eax,[ecx+0xc]` |
| `0x00467cfc` | `0x00467ce9:taken` | `0x00467cfe` | element index >= count zeroes eax, then `mov edx,[eax+0xc]` |
| `0x00467d30` | `0x00467d1d:taken` | `0x00467d32` | element index >= count zeroes eax, then `mov edx,[eax+0xc]` |
| `0x00467d89` | `0x00467d76:taken` | `0x00467d8b` | element index >= count zeroes eax, then `mov ecx,[eax+0xc]` |

## Not done / caveats

- `0x00463160` remains inconclusive, not accepted.
- `0x004a61a0` remains a candidate failure; no worker/ledger state was changed.
- The stream-layout files use the requested `nul` names, but the session evidence is now precise: their NUL bytes do not terminate `0x005d42c0`; cursor memory does.
