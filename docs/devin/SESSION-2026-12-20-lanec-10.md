# Lane C batch 10 (2026-12-20) — coherent spatial grid for `0x00453ab0`; item-35 corr specs verified

Worktree `ogp4-devinc`, branch `devin/lanec-item29-10`, based on current `origin/main` after #147.
Lane C scope only: input layouts, `specs/constants.json`, and this note. No accepted source under `src/` was
edited. No command touched the live ledger; probing and full verification used the scratch ledger home
(`build/scratch/verifyhome`) and the real install copy of `GP4.exe`. Scratch artifacts under
`build/scratch/00453ab0/`, `build/scratch/004ae2c0/` and `build/scratch/004d9350/` are evidence, not PR content.

## For the lead

1. **`0x00453ab0` / `SurfaceGrid_FindTri`:** apply the exact spec substitution in section 2 and make the
   mechanical ledger-name rename (`FUN_00453ab0` -> `SurfaceGrid_FindTri`). The body is otherwise unchanged.
   The final scratch verification passes all gates: lint/build/shape pass, shape tier A with
   `globals_jaccard=1.0`, emu pass, **200/200 valid, 0 invalid, 46/46 blocks, 68/68 branch directions,
   ni_checked=24, fs_ok, no warnings and no unvaried inputs**. The original-only probe has the same full
   coverage. This resolves the item-29 spatial-index row: the input now models the shared triangle-index
   allocation and mask array instead of inventing an independent allocation per cell.
2. **`0x004ae2c0`:** the item-35 correlated-input suffix is verified on the unmodified accepted body. Apply
   the exact spec substitution in section 4. Full gates pass with **200/200 valid, 0 invalid, 34/34 blocks,
   42/42 branch directions, ni_checked=15, fs_ok, no warnings and no unvaried inputs**. The single spec now
   covers both the cache-hit inequality/equality paths and the valid lock/unlock states.
3. **`0x004d9350`:** lane A's item-35 finding is confirmed on current main: the accepted source has a real
   field-offset defect. The original uses record `+0x70` (`Z70`) in the reference-distance second coordinate;
   the accepted source uses `+0x6c` (`Y6c`). Apply the one-line body correction and exact spec substitution in
   section 5. The corrected scratch source passes full gates with **200/200 valid, 0 invalid, 44/44 blocks,
   50/50 branch directions, ni_checked=15, fs_ok**. Its only warning is the eight bytes
   `0x006033fc+4`/`0x006039d4+4`; section 6 proves those are read-only fixed-point scales, now recorded in
   `specs/constants.json`, not missing layouts.
4. The `0x679be4` input in the `0x004d9350` spec is deliberate. `0x0051f924` loads `esi` from
   `DAT_00a69878`, which `0x004d9350` has just loaded from the `0x00a955bc` car-body table, then accepted
   `0x00408fa2` compares that same `esi` with `DAT_00679be4`. The spec therefore sometimes copies table
   entry 0 into `0x679be4`; otherwise it uses zero or a representative record-aligned car address. The table
   itself is modelled by the new `carptrs_00a955bc` layout as nullable pointers into the real 22-car array,
   not as independently allocated scratch objects. Do not "simplify" any of these values to random dwords.

## 1. Builder/teardown evidence for the spatial-index model

`0x00452dc0` establishes the ownership and topology:

- `DAT_009fb0a0 = HeapAlloc(..., cell_count * 6)`: the cell array;
- it counts the per-cell u16 counts at cell `+4`;
- `DAT_009fb0a4 = HeapAlloc(..., total_indices * 2)`: one contiguous u16 triangle-index array;
- `DAT_009fb0a8 = HeapAlloc(..., (total_indices + 3) >> 2)`: one packed byte mask array;
- it then walks the cells in order. Empty cells get a null `+0` pointer. Nonempty cells get the next unused
  slice of the shared `0x009fb0a4` array, and the cursor advances by `count * 2` bytes.

`0x004521d0` independently confirms ownership by freeing and nulling `0x009fb0a0`, `0x009fb0a4`,
`0x009fb0a8`, `0x009fb0bc` and `0x009fb0c0`.

The old accepted spec generated each cell pointer as an independent 8-byte allocation. That made the mask
bit positions computed from `cell_pointer - DAT_009fb0a4` meaningless, so large parts of the function were
either unreachable or reached for the wrong reason. The new layout encodes the builder's actual structure:

- `specs/layouts/spatialgrid_009fb0a0.json` declares the grid scalars/mode state and heap-backed spatial
  index, triangle and vertex allocations;
- `specs/layouts/spatialgrid_cells_00453ab0.json` is the pointee layout for the composite spatial-index
  bytes: six 6-byte cells, cell 1 empty, the other five cells carrying two u16 indices each, ten index slots
  total, and three packed mask bytes;
- nonempty cell pointers are contiguous segments of the shared index array. Cell 0 uses indices 0..1, cell 2
  indices 2..3, cell 3 indices 4..5, cell 4 indices 6..7 and cell 5 indices 8..9.

The pointee layout uses one backing allocation as generator plumbing because the current schema cannot add a
byte offset to a copied dynamic pointer. The target never performs heap ownership operations on these three
objects; it only reads the memory topology, so the observable input is the same builder invariant: null empty
cells, contiguous nonempty index slices, and a shared packed mask. The two trailing dword slots at composite
`+0x40/+0x44` are also generator plumbing, not game data. They sit after the three mask bytes in otherwise
unused padding and export the generated index/mask base addresses so `copy_always` can write the fixed globals
without pinning the oracle heap floor.

A generation-invariant check of the final spec produced 200/200 coherent states: `0x009fb0a4` was always the
shared index base, `0x009fb0a8` the mask base, cell 1 null, and every nonempty cell pointer exactly the
expected slice (`build/scratch/check-lanec10-inputs.txt`).

## 2. Exact `0x00453ab0` substitution

Make the mechanical ledger rename in both the function definition and `GP4_IMPL` name, and replace only the
`GP4_IMPL` line with:

```cpp
GP4_IMPL(0x00453ab0, SurfaceGrid_FindTri, "cdecl(nptr[4]:f32) -> i32; globals=layout=spatialgrid_009fb0a0; gfields={0x009fb050:f32{=50.0,10.0,-5.0},0x009fb060:f32{=-50.0,-10.0,5.0},0x009fb068:f32{=50.0,10.0,-5.0},0x009fb09c:f32{=-50.0,-10.0,5.0},0x009fb070:f32{=0.0,25.0,-25.0},0x009fb074:f32{=0.0,50.0,-50.0},0x009fb078:f32{=0.0,25.0,-25.0}}; corr={0x009fb0a4:copy_always[0x009fb0a0*+0x40],0x009fb0a8:copy_always[0x009fb0a0*+0x44]}")
```

No other body change is part of this recommendation.

Validation (`build/scratch/00453ab0/probe-spatial-cell1empty.json` and
`build/scratch/00453ab0/verify-final.json`):

```text
original-only probe: 200/200 valid, 0 invalid
probe coverage: 46/46 blocks, 68/68 branch directions, no warnings, no unvaried inputs

full differential verify: overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: 200/200 valid, 0 invalid, ni_checked 24, fs_ok true
coverage 46/46 blocks, 68/68 branch directions
warnings: none
unvaried inputs: none
code_sha 93dcf3d256ba83d0
```

## 3. What the stronger spatial input exercises

The full 68/68 branch-direction result is not just the old bounding-box path. The coherent cell/index/mask
state reaches:

- the initial exhausted-cell/advance path when the persistent cursor is already at the cell's count;
- empty-cell advance through the null cell;
- row-mask and column-mask rejections using the correct packed-bit positions;
- bounding-box rejection and pass-through in the nonzero `0x009fb058` mode;
- the edge-function path in zero `0x009fb058` mode;
- the `0x009fb038 == 1` prefilter;
- row/column cursor advance, wrap and the final return paths.

The earlier accepted independent-pointer spec reached only 44/46 blocks and 61/68 branch directions and left
`0x009fb0a4` unvaried. The first coherent layout iteration reached all blocks but missed
`0x453adf:taken`/`0x453f40:taken`; making cell 1 empty is what closed those advance paths without weakening
the rest of the model.

## 4. Exact `0x004ae2c0` substitution

The accepted body is correct. Replace only the `GP4_IMPL` line with:

```cpp
GP4_IMPL(0x004ae2c0, FUN_004ae2c0, "cdecl() -> i32; globals=layout=ptr_00679d30; gfields={0x00679bdc:i32{=0,1,1,2,4,5,5,6,8}, 0x009fa960:i32{=0,1}, 0x00a4dc28:ptr[0x24a4]:{0x08:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:i32, 0x434*0x140/1:u8{0,0x80}, 0x574*0x100/1:u8{=0xff}, 0xe74:u8{=0}, 0xe78*0x100/4:i32, 0x1278*0x100/1:u8{0,0x80}, 0x1378*0x100/4:u32{=0xffffffff}, 0x1f78:u8{=0}, 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0x80,0xff}, 0x1fa4:u8{0,1}, 0x1fa8:u32{0x00a661e8,0}, 0x1fac:u8{0,1,0x80,0xff}, 0x1fb0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1fc0:i32{=0x20,0}, 0x24a0:u32}, 0x00a66230:i32{=0,1,2,3,4,5,6,7,8,9,10,60}, 0x00a66234:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a66238:u32{=0,0,0,0,1}, 0x00a69878:i32{=0,1}, 0x00a6e21c:u8{=0x80,0xb0,0xc0,0xc0,0xc0,0x00,0x40}, 0x00a70978:u32{=0}}; corr={0x00a66234:copy[0x00a4dc28*+0x1fb0],0x00a66238:nonzero_if[0x00a66234]}")
```

The semantic points are:

- `0x00a66234` sometimes copies the render cache's `+0x1fb0` stream-source pointer, producing the cache-hit
  path; otherwise it remains an independently generated valid buffer or null;
- `0x00a66238` keeps its weighted mostly-zero distribution but is forced to zero whenever the buffer pointer
  is null, because the original would dereference the buffer in the unlock branch;
- the independent non-copy cases still exercise stream-source changes and stride changes.

Generation counts over the 200 final seeds were: 101 pointer-equal/99 unequal cases, 35 lock-nonzero cases,
26 null-current-buffer cases, and zero invalid `lock!=0 && buffer==0` states
(`build/scratch/check-lanec10-inputs.txt`).

Validation (`build/scratch/004ae2c0/verify-final.json`):

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: 200/200 valid, 0 invalid, ni_checked 15, fs_ok true
coverage 34/34 blocks, 42/42 branch directions
warnings: none
unvaried inputs: none
code_sha 73d56c858905d4ba
```

## 5. Exact `0x004d9350` correction and substitution

First apply the real body correction at the reference-distance calculation:

```diff
-                d2 = ext_f32(rec->F8c) - ext_f32(rec->Y6c);
+                d2 = ext_f32(rec->F8c) - ext_f32(rec->Z70);
```

Then replace only the `GP4_IMPL` line with:

```cpp
GP4_IMPL(0x004d9350, FUN_004d9350, "thiscall(ptr[0x50]:{4:ptr[0x240]:{0x23c:u32{=0,1}}, 0xc:i32[0..3], 0x34:i32[0..3], 0x44:ptr[0x1a0]:{0x28*3/0x88:i32[0..2], 0x4e*3/0x88:u8{=0,1}, 0x4f*3/0x88:u8{=0,1}}, 0x48:ptr[0x1e0]:{0x8*3/0xa0:u32{0,0x1ffffff}, 0x68*3/0xa0:f32, 0x6c*3/0xa0:f32, 0x70*3/0xa0:f32, 0x86*3/0xa0:u8{=0,1}, 0x88*3/0xa0:f32, 0x8c*3/0xa0:f32, 0x90*3/0xa0:u8{=0,1}, 0x94*3/0xa0:u32[0..20000], 0x98*3/0xa0:f32, 0x9c*3/0xa0:f32}}) -> i32; globals=layout=carptrs_00a955bc; gfields={0x00a51fd8*3/4:nptr[0x41a0]:layout=chain_0048e020, 0x00a96a8c:u8{=0,1}, 0x00a96a88:u32[0..20000], 0x00aa1b54:u8{=0,1}, 0x00679be4:u32{=0,0x66fef0,0x67030c,0x67553c}}; corr={0x00679be4:copy[0x00a955bc],arg0+0x48*+0x68#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],arg0+0x48*+0x6c#3/0xa0:near_fixed[0x00a955bc#3/4*+8,1.8603516e-5,2.0],arg0+0x48*+0x70#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0],arg0+0x48*+0x88#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],arg0+0x48*+0x8c#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0],arg0+0x48*+0x98#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],arg0+0x48*+0x9c#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0]}")
```

Evidence for the field correction is exactly lane A's: the original instructions are

```text
004d9540  fld dword ptr [ecx + 0x8c]
004d9546  fsub dword ptr [ecx + 0x70]
```

not `+0x6c`.

The new `carptrs_00a955bc` layout is direct writer evidence rather than a cosmetic refinement. `0x004e5430`
stores each `0x00a955bc` entry from the `0x00a6987c` result of `0x0051f8de`. That helper takes a car-number
byte, and accepted `0x00408359` scans the 22 fixed car records at `0x66fef0` with stride `0x41c`, returning
the matching record address or failure; failure is stored as zero. Entries are therefore nullable
record-aligned car pointers. The layout also varies exactly the car fields this chain reads (`+0/+4/+8`,
`+0x12/+0x16`, `+0xe`, `+0x9a`, `+0xe5` and `+0x28c`) across all 22 records, since every table entry may
select any car.

The extra `0x679be4` correlation is also evidenced directly. `0x0051f924` does `mov esi,[0xa69878]` before
calling `0x00408fa2`; `0x004d9350` writes `0xa69878` from `0x00a955bc[i]`; `0x00408fa2` compares `esi` with
`[0x679be4]` and suppresses the correction term when equal. The writers of `0x679be4` store zero during reset
(`0x00527124`), store the selected-car value loaded from `DAT_00679d30` in one current-body path
(`0x005268a7`), or copy an indexed body pointer (`0x005101a7`). The non-copy fallback values in the spec are
therefore zero plus representative valid car-record addresses (`0x66fef0`, `0x67030c`, `0x67553c`), not the
literal address of the `0x679d30` global.

Generation counts over the 200 final seeds: 3,038 geometric target positions were checked, 797 exact and
2,241 near but within radius (maximum observed delta about 1.9992); 166 elements were skipped because a
nullable car-table entry was null. `0x679be4` was table-entry-0 in 69 cases, zero in 56 and a fixed
car-record fallback in 75, with no other values (`build/scratch/check-lanec10-inputs.txt`).

Validation (`build/scratch/004d9350/verify-final.json`):

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 0.941)
emu pass: 200/200 valid, 0 invalid, ni_checked 15, fs_ok true
coverage 44/44 blocks, 50/50 branch directions
warning: unvaried data inputs 0x006033fc+4 and 0x006039d4+4
code_sha 9ccb7e40db391e7c
```

## 6. The remaining `0x004d9350` unvaried bytes are constants

The byte-reference/function-aware Capstone scan (`build/scratch/004d9350/write-scan.txt`) reports:

```text
0x6033fc..0x603400: byte-refs 1, confirmed-writes 0, nonwrite-refs 1
0x6039d4..0x6039d8: byte-refs 1, confirmed-writes 0, nonwrite-refs 1
```

Their only references are the two `imul` multipliers in accepted `0x00408fa2`:

- `0x006033fc` is image value `0x1400`, used at `0x00408fbf`;
- `0x006039d4` is image value `0x10000`, used at `0x00408fd1`.

They are fixed-point scale constants, not runtime state. This batch adds the two four-byte ranges to
`specs/constants.json` with that evidence. The warning is therefore expected and benign; these bytes should
not receive a randomized layout.

## Validation of this PR's spec machinery

Using the main checkout venv from the lane-C worktree:

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_correlated_inputs -v
Ran 30 tests ... OK

python -m json.tool specs/constants.json
python -m json.tool specs/layouts/spatialgrid_009fb0a0.json
python -m json.tool specs/layouts/spatialgrid_cells_00453ab0.json
python -m json.tool specs/layouts/carptrs_00a955bc.json
all pass
```

The final differential verification files are:

- `build/scratch/00453ab0/verify-final.json`
- `build/scratch/004ae2c0/verify-final.json`
- `build/scratch/004d9350/verify-final.json`

## Next

1. Continue item 29 only where the remaining rows are genuine object layouts. The shared CRT/runtime bytes
   (`0x009ee120`, `0x00b47c40` and relatives) still look like item-34 runtime state; do not fuzz or constants
   them without write/read evidence.
2. Before `0x0048d8d0`, check why `wheelqueues_00643b20.json` is not causing `0x00643b78..0x00643ba7` to
   vary; that layout already appears to model those 24 dword slots, so the issue may be spec adoption rather
   than a missing layout.
3. After item 29, item 19a's `Class_005f04b8` layout and the item 24/25 strengthen rows remain the next
   concrete lane-C work.
