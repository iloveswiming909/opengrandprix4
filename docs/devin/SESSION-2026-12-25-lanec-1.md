# Lane C item 19b (2026-12-25) - `0x00463160` sphere-texture input layout

Worktree `ogp4-devinc`, branch `devin/lanec-item19b-01`, based on `origin/main` `a257ccdc` (after #208).
Lane C scope only: `specs/layouts/texslot_00463160.json`, the two constant/runtime-state classifications in
`specs/constants.json` and `specs/runtime_state.json`, and this note. No accepted source under `src/` was edited,
and no command wrote the live ledger. Final probing and the differential try used scratch ledger home
`build/scratch/verifyhome-item19b-backup`, whose `state/gp4re.sqlite` is a copy of
`state/backups/gp4re.20261222-before-vm-split.sqlite`, plus the install's `GP4.exe` read-only. Scratch candidates
and JSON under `build/scratch/00463160/` are evidence, not PR content.

## For the lead

1. Item 19b is ready for the no-model re-verification batch. The exact strengthened `GP4_IMPL` line is:

   ```cpp
   GP4_IMPL(0x00463160, Texture_FillSphereMap,
            "thiscall(ptr[0x4c]:layout=texslot_00463160, "
            "ptr[0x10]:{0x4:u32, 0x8:ptr[0x10]:com=IDirect3DDevice8}) -> i32; "
            "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode"
            "+IDirect3D8::GetAdapterDisplayMode+IDirect3D8::CheckDeviceFormat+IDirect3DTexture8::GetSurfaceLevel; "
            "maxinsn=134217728; wall=900")
   ```

   The verified scratch candidate is the current accepted body unchanged except for that spec line. Compared with
   the accepted source it makes exactly two semantic spec changes: use `layout=texslot_00463160` instead of the
   old inline two-field record, and add `IDirect3D8::CheckDeviceFormat` to the existing `comfail=off` list.
2. The strengthened input is valid and the unchanged reconstruction passes it: lint pass, build pass, shape pass
   tier A (`globals_jaccard=1.0`), emu pass with **200/200 valid, 0 invalid, ni_checked=14, fs_ok, no warnings and
   no unvaried inputs**. Coverage is **39/42 blocks (92.86%) and 44/50 branch directions (88%)**
   (`code_sha 261d64282362fe35`). The remaining directions are explained in section 5; none is unresolved input
   shape.
3. `specs/constants.json` is part of the shared gate-version fingerprint (`gp4re/verify.py`). Merging its new
   `0x009e874c..0x009e8750` row therefore changes the gate fingerprint shared by every function, as previous
   constant-table rows did. That is intentional semantically - fuzzing must not overwrite the never-written D3DX
   table end pointer - but the lead may want to merge it with other fingerprint-changing work or refresh regress
   fingerprints deliberately.
4. `specs/runtime_state.json` is diagnostic-only. Its `0x00b2d084..0x00b2d08c` row does not license fuzzing the
   lazily resolved D3DX `DebugSetMute` pointers; it only prevents the unvaried-input diagnostic from treating
   coherent process state as missing input shape.
5. Do not use the older scratch candidate named `cand.cpp` or the old `FUN_00463160` copies. The verified file is
   `build/scratch/00463160/cand-strong.cpp`, using the ledger name `Texture_FillSphereMap` and the exact spec
   above.

## 1. Baseline gap

The accepted spec described the record as independent bytes with only `+0x28` drawn as `{0,0x100}` and `+0x38` as
an otherwise unqualified texture object. That was enough to reach much of the function, but it was not the coherent
texture-slot record the caller actually builds. Earlier strong candidates were inconclusive for input reasons:
`v10` had 10/200 original faults at the final surface `Release` (`0x004634e2`), and `v11` still had one original
case invalid because the random texture format `0x1f` is unknown to the COM lock model. A random uncompressed
format also almost never exercised the DXT2/DXT4 compares, while the error-only directions it did exercise were not
tied to evidence.

The original-only probe under the final layout is clean: **200/200 valid, 0 invalid, ni_checked=14, fs_ok, no
warnings and no unvaried inputs**, with the same 39/42-block and 44/50-direction coverage as the differential try.

## 2. Texture-record evidence

The sole caller is the texture-init body `0x004a1f30` inside `0x004a2a00`. At `0x004a1f8e..0x004a1fa1` it scales
the texture index by the 0x4c-byte record stride, indexes the record array at `[manager+0x24]`, passes that record
in ecx and passes the manager object as the stack argument:

```asm
004a1f8e  mov ecx, dword ptr [ebp + 0x24]
004a1f91  lea edx, [eax + eax*8]
004a1f94  lea eax, [eax + edx*2]
...
004a1f9e  lea ecx, [ecx + eax*4]
004a1fa1  call 0x463160    ; Texture_FillSphereMap
```

`GetTextureIndex` (`0x00450710`) proves the two record fields the target consumes:

- `+0x28` is the texture-flags/request word. After the `push ebx` at `0x00450ad7`, the load at `0x00450aea` reads
  entry argument 1 and stores it at record `+0x28`. The sole `Texture_FillSphereMap` caller passes `0x2`; other
  texture-init callers pass `0x102` (for example the push/call pairs at `0x004a205e/0x004a206c`,
  `0x004a2190/0x004a2198` and `0x004a21b2/0x004a21bf`; see
  `build/scratch/00463160/gettexidx-0102-callers.txt`). The target tests only bit `0x100` of this word at entry,
  so `0x2` and `0x102` cover the body and early-return paths with evidenced request words.
- `+0x38` is the texture COM pointer. `GetTextureIndex` clears it at `0x00450a85` before
  `CreateOrRebuildTextureSlotResource` fills the slot. At `0x0046317f` the target loads it and uses the
  `IDirect3DTexture8` vtable slots `GetLevelCount` (+0x34) and `GetSurfaceLevel` (+0x3c); the returned surface's
  `GetDesc`, `LockRect`, `UnlockRect` and `Release` slots follow.

The same creation chain also pins the two COM state keys that matter for coherence. `GetTextureIndex` stores
entry argument 4 (zero-based), which the sole caller passes as 0, at record `+0x24`; the non-render-target
creation path uses that value as the D3DX texture usage argument. The sole caller's flags (`0x2`) have no
render-target bits `0xc0`, so the normal creation path in `0x0044f5f0` selects pool value 1 at `0x0044f71c`
and passes it as the pool argument to the `0x00464b20` `CreateTexture` forwarder. In the Direct3D 8 enum, 1
is `D3DPOOL_MANAGED` (2 is `D3DPOOL_SYSTEMMEM`), so the layout pins `usage=0,pool=1`.

## 3. The layout's deliberate coverage family

`specs/layouts/texslot_00463160.json` declares a 0x4c-byte record with:

- `+0x28: u32{0x2,0x102}`;
- `+0x38: ptr[16]:com=IDirect3DTexture8{usage=0,pool=1,fmt=0x15|0x16|0x17|0x18|DXT1|DXT2|DXT3|DXT4|DXT5}`.

Width, height and level count intentionally remain the COM model's coherent positive-sized seeds rather than the
sole caller's fixed 256x256 creation dimensions. That keeps the per-pixel emulation cost bounded and leaves every
generated object internally consistent. The format family is intentionally broader than the sole caller's normal
`0x16` texture, because item 19b is a strengthening request: it covers all three uncompressed writes, all five DXT
compares (including otherwise easy-to-miss DXT2/DXT4), and `0x18`, a lockable uncompressed format the dispatch does
not recognise. The unrecognised-format edge is valid original behaviour: the byte width remains zero, the write
blocks are skipped and the lock is still well-defined. Unknown formats such as `0x1f` are not in the family because
the COM lock model cannot know their pixel size; that was the remaining `v11` invalid case.

## 4. Constant and runtime-state classifications

The first strengthened probe still warned about 12 unvaried bytes: four at `0x009e874c` and eight at
`0x00b2d084`. Both are real state/constant classifications, not missing layout fields.

- `0x009e874c..0x009e874f` is the D3DX texture-format table end pointer, image value `0x005f163c` (one past the 43
  0x24-byte entries beginning at `0x005f1030`). It is read as the loop bound by format lookup `0x0055f41d` and
  format selection `0x0055f4b6`. The function-aware write scan in `build/scratch/00463160/write-scan.txt` found zero
  memory-write operands into those four bytes, so they are classified in `specs/constants.json`.
- `0x00b2d084..0x00b2d08b` is the pair of lazily resolved D3DX `DebugSetMute` function pointers. Wrapper
  `0x0057908a` stores the d3d8.dll pointer at `0x005790cd` and the d3d8d.dll pointer at `0x005790ed`; those are the
  only writes found by the scan. In the oracle neither debug module is loaded, so the pair keeps its coherent
  image-zero state. They are process/runtime state, classified in `specs/runtime_state.json`, not independently
  shapeable input.

With those two rows the unvaried-input warning is empty without weakening the input family.

## 5. Remaining uncovered directions

The remaining coverage holes are all explained:

- `0x4631a1:taken` and `0x4632e0:fallthrough` are the two `IDirect3DTexture8::GetSurfaceLevel` failure directions.
  They are intentionally suppressed by `comfail=off` for that method: the initial failure leaves the output surface
  null/uninitialised and the original still dereferences it in the final release sequence, the fault seen at
  `0x004634e2` in `v10`. The compressed-path failure block `0x4632e2` is collateral coverage lost by using one
  method-level exemption.
- `0x463356:taken` and `0x463375:taken` are the zero-height/zero-width loop exits. Positive texture dimensions are
  part of the coherent input domain, so these are not reachable in the layout.
- `0x4633cf:fallthrough` and block `0x4633d1` are dead after the positive-square-root branch. That branch is reached
  only when `d = 1-u*u-v*v > 0`, so `z = sqrt(d) > 0`; the following `(u+v)*0+z` is positive finite, and the `jp`
  path is always taken for valid finite inputs.
- `0x463413:fallthrough` and block `0x463415` are the `x > 1` clamp. In the valid domain `z` is in `[0,1]`, the CRT
  `pow` call evaluates `z^16` in `[0,1]`, and `x = z^16*0.5+0.25` is in `[0.25,0.75]`; the clamp cannot trigger.

Thus the useful remaining block coverage is complete for the memory-safe positive-dimension input domain. If the
lead wants the report to show full coverage, the two x87 blocks are waiver candidates with the proofs above; they
should not be treated as further lane-C input-layout work.

## 6. Validation

Compliant scratch-ledger verification (`build/scratch/00463160/probe-final.json` and `try-final.json`):

```text
probe: lint pass, build pass
       original-only emu: 200/200 valid, 0 invalid, ni_checked=14, fs_ok
       coverage 39/42 blocks, 44/50 branch directions
       warnings none; unvaried inputs none

try:   overall pass
       lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
       emu pass: 200/200, 0 invalid, ni_checked=14, fs_ok
       warnings none; unvaried inputs none
       coverage 39/42 blocks, 44/50 branch directions
       code_sha 261d64282362fe35
```

Repository regression (`build/scratch/00463160/unittests.txt`):

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_struct_fill \
  tests.test_com_d3d_lock tests.test_emu_soundness -v
107 tests, OK
```

## Exact replacement for the lead

Only the spec line changes in `src/gp4/c/0046/00463160.cpp`:

```diff
 GP4_IMPL(0x00463160, Texture_FillSphereMap,
-         "thiscall(ptr[0x4c]:{0x28:u32{=0,0x100}, 0x38:ptr[0x10]:com=IDirect3DTexture8}, "
+         "thiscall(ptr[0x4c]:layout=texslot_00463160, "
          "ptr[0x10]:{0x4:u32, 0x8:ptr[0x10]:com=IDirect3DDevice8}) -> i32; "
          "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode"
-         "+IDirect3D8::GetAdapterDisplayMode+IDirect3DTexture8::GetSurfaceLevel; "
+         "+IDirect3D8::GetAdapterDisplayMode+IDirect3D8::CheckDeviceFormat+IDirect3DTexture8::GetSurfaceLevel; "
          "maxinsn=134217728; wall=900")
```

## Next

Item 19 can be closed after the lead re-verifies/accepts this spec and lane B finishes the already requeued
`0x0044cc80` row. The next open lane-C rows in the batch-20 handoff are item 44, then the FILE-format layouts for
items 28/39.
