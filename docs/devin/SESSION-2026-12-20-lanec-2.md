# Devin Session 2026-12-20 (Lane C, strengthen batch 3)

Worktree `ogp4-devinc`, branch `devin/lanec-strengthen-03`, fast-forwarded through `origin/main`
`b9eb626` (PR #126) before this batch. Lane C scope only: `specs/constants.json`, two files in
`specs/layouts/`, and this note. No ledger command was run and no accepted source under `src/` was
edited. Scratch copies/probes under `build/scratch/0046e290/` and `build/scratch/00514ab5/` are
evidence, not PR content.

## For the lead

1. Re-verify `0x0046e290` and `0x00514ab5` as a no-model batch after the mechanical ledger-name
   substitutions below. Both strengthened specs pass the full gates in scratch against current
   `main`: lint/build pass, shape pass tier A with `globals_jaccard=1.0`, emu pass, zero invalid
   cases, and full block/branch coverage. Exact replacement `GP4_IMPL` lines are in sections 1 and 2.
2. This batch adds five narrow constant ranges for the display/menu chain. They are scan-backed,
   deliberately stop before bytes with direct runtime writes, and are the reason the original
   `0x00514ab5` unvaried set is now fully accounted for. Please review them as lead-proven constants
   when merging; do not broaden them over the interleaved descriptor/runtime regions.
3. `0x00b4772c` in the sky-dome warning is a four-byte CRT floating-point error-control dword read
   by excluded CRT routines, not a game input. A direct displacement scan finds seven reads in the
   R6 CRT region and no write operand (`build/scratch/0046e290` scratch evidence). I recommend an
   exact-width lead ruling for it (constant or CRT-input exclusion), but not a broad CRT data range.
   It is explanatory only; the verification already passes.
4. The remaining `0x00514ab5` unvaried warning is not evidence that this leaf spec is still weak.
   The original 51 bytes/14 ranges are resolved as follows: 29 bytes are now written by input
   layouts and no longer appear unvaried; the other 22 are inside lead-proven constant tables. The
   residual 1,209 bytes/179 ranges are deep-chain static descriptor/lookup data and runtime state
   outside this leaf's input contract, interleaved with real writes, so they should not be hidden by
   broad constant ranges.
5. The timeout-unit bug from the previous Lane C note is still a lane-A item: `Machine.call` passes
   a millisecond value to Unicorn's microsecond timeout parameter. It did not affect these two
   lighter verifications, but it still belongs on the lane-A queue.

## 1. `0x0046e290` / `SkyDome_WriteVertex`

The accepted spec fuzzed only the scalar arguments. Its remaining unvaried bytes were the persistent
sky-colour inputs copied into the weather object by upstream code. The new layout
`specs/layouts/skydome_0046e290.json` models those inputs from caller and capture evidence:

- `0xa49770`, `0xa49ac4` and `0xa49ae0` are whole `0xffRRGGBB` colour dwords, with alpha fixed high
  and RGB unconstrained;
- `0xa49a78` is the byte-colour blend/interpolation factor in `0..1` (capture values 0.05 and 0.2);
- `0xa49adc` is `NearFarBlueSkyFactor`, the exponent of `pow(m, exponent)` with `m` in `[0,1]`;
  the default is 1.2, captures use 0.6/1.2, and the layout draws the plausible tuning range `0..2`;
- `0xa49ac8..d0` are the upstream `SkyColourCentreDeltaX/Y/Z` vector. The schema has no f32 value-set
  form, so the layout writes u32 bit patterns: repeated zero, plus/minus 500 and plus/minus 250. The
  y dword is included because it is part of the same vector even though this leaf reads only x/z.

Recommended source substitution (the scratch copy also made the mechanical ledger rename):

```cpp
GP4_IMPL(0x0046e290, SkyDome_WriteVertex,
    "thiscall(ptr[0x24]:{0x8:f32[-4..4],0x14:f32[-8..8],0x18:f32[-8..8],0x1c:f32[-8..8]}, i32[0..8], i32[0..8], f32[0.25..64], f32[-8..8], f32[-4..4], ptr[0x1c]:bytes, f32{=0,1,0.5,0.25}, f32{=0,1,0.5,0.25}) -> i32; globals=layout=skydome_0046e290")
```

Verification against the current accepted reconstruction plus only that rename/spec substitution,
`build/scratch/0046e290/verify-main-200.json`:

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: 200/200 cases, 0 invalid, fs_ok true, ni_checked 15
coverage 22/22 blocks and 22/22 branch directions
warning: 4 unvaried bytes at 0x00b4772c (CRT state explained above)
```

## 2. `0x00514ab5` / `Display_PumpCarEvents`

The old spec treated `0x679d2c` and `0x679d30` as two independent pointer-plus-backing-buffer
inputs. They are actually the player/viewed-car record pointers. Independent allocation made the
same-car path almost impossible and, even on the different-car path, the pointed-to records were not
coherent car-array records. The downstream display chain therefore exited before most of the event
and timing logic.

The new `specs/layouts/display_00514ab5.json` is deliberately small and compositional. It reuses the
existing menu/display layouts and adds only the missing car-record overlay:

- both `0x679d2c` and `0x679d30` use `points_into` the car record array `0x66fef0 + k*0x41c`, with
  the viewed-car pointer nullable and `alias` sometimes tying the two pointers to the same record;
- the car-index bytes, event bytes, car-kind byte, timing/event bytes and arithmetic overlay fields
  are varied at the actual record offsets used by the chain (`+0x62/+0x72/+0x7f/+0x83/+0x85/`
  `+0x8b/+0xe4/+0xe5/+0xe6/+0xfe/+0x122/+0x1cd/+0x244`);
- existing composed layouts cover the rest of the chain: readout/event ring state, pair/timing
  arrays, bits, menu links/cursor state, H4 key bits, ordering, glyph state, due times and clock;
- the three remaining inline gates are just booleans/sentinels: `0xa53ad0`, `0x893cfa` and
  `0x893e7c`.

Recommended source substitution (again with the mechanical ledger rename):

```cpp
GP4_IMPL(0x00514ab5, Display_PumpCarEvents, "regs(ebx:u32, ecx:u32, edi:ptr[0x40]:bytes, ebp:u32) -> (eax, ecx, edx); globals=layout=links_00521d6f+cursor_005219bb+order_00675958+readout_00515187+glyph_0051d329+h4_005223fe+disp_005141b8+events_00514152+times_00513f45+carno_0066ff6c+cars_004362a9+due_0066ffb0+pair_00514584+bits_005174cb+clock_0066d814+display_00514ab5; gfields={0x00a53ad0:u32{=0,1}, 0x00893cfa:u8{=0,1}, 0x00893e7c:u32{=0,0xffffffff}}")
```

Verification against the current accepted reconstruction plus only that rename/spec substitution,
`build/scratch/00514ab5/verify-main-v5-200.json`:

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: 200/200 cases, 0 invalid, fs_ok true, ni_checked 15
coverage 54/54 blocks and 56/56 branch directions
warning: 1,209 unvaried bytes in 179 ranges (accounted for in section 4)
```

## 3. Constants added for the display/menu chain

Added to `specs/constants.json`:

| range | meaning | evidence |
|---|---|---|
| `0x0088febc..0x0088fec4` | menu cursor-cell origin/span dwords read by `0x521a5a` | displacement scan: exactly those reads, no write operand; image values 10/7 identical in captures |
| `0x00893eb0..0x00893ed8` | menu-link descriptor pointers used by `0x521d6f` | displacement scan: no write operand; bytes identical to image |
| `0x00894054..0x00894084` | mode tables/indices read by `0x52197e` and its callers | displacement scan: no write operand; ends before first descriptor runtime-adjacent area |
| `0x00894088..0x008940aa` | first 34-byte menu grid descriptor | indirect row/column use by `0x5219bb`; scan of the surrounding descriptor region finds writes only outside this first record |
| `0x00817270..0x00817388` | display handler dispatch/event tables | mode handler pointers and overlapping `{handler,mask}` entries read by `0x5141b8/0x514152`; no write operand |

The scan was the corrected owner-aware scan: search executable sections for every dword displacement
in the range, disassemble the owning function with Capstone, and count only memory operands with
write access. It catches real writes in adjacent memory, including `0x8904d0` and the later
`0x894164..` descriptor state, so these narrow zero-write results are meaningful.

## 4. Unvaried-byte accounting for `0x00514ab5`

The original weak-spec probe had 51 unvaried bytes in 14 ranges. In the final strengthened probe:

- 29 of those bytes no longer appear unvaried because the composed layouts write them:
  `0x66d814+4`, `0x66d8d8+12`, `0x7ad844`, `0x7c2ea9`, `0x88ff47+9`, `0x89152b` and
  `0x93251c`;
- the other 22 remain unvaried only because they are constants in the new narrow ranges above:
  `0x88febc+8`, `0x893eb0+4` and the ten first-descriptor bytes at `0x894088..`.

The remaining 1,209 bytes/179 ranges are dominated by deep-chain data outside this leaf's immediate
input contract:

- constant data now covered above or already lead-proven (`0x817270..`, `0x88febc..`, Q14 lookup
  data around `0x7c5c5c` when hit);
- static key/menu descriptors and lookup/name data around `0x890xxx`, `0x894xxx` and `0x7c2xxx`,
  plus the indirectly accessed display bit-table bytes at `0x7a8b28..` that this batch did not prove
  narrowly enough to add as constants;
- runtime state written elsewhere in the display chain or by car/update code around `0x66xxxx` and
  `0x7a8xxx`.

The static-looking `0x890xxx`/`0x894xxx` and `0x7c2xxx` areas are interleaved with direct runtime
writes, so this batch intentionally did not make them broad constants. The important verification
result is full coverage with zero invalid cases; the warning is explanatory residual state, not a
coverage hole in this spec.

## 5. Validation

Input-layout regression tests:

```text
PYTHONPATH=. ../opengrandprix4/.venv/Scripts/python.exe -m unittest tests.test_input_layouts -v
Ran 17 tests in 3.459s
OK

PYTHONPATH=. ../opengrandprix4/.venv/Scripts/python.exe -m unittest tests.test_layout_gen -v
Ran 7 tests in 1.538s
OK
```

Useful scratch evidence artifacts:

- `build/scratch/0046e290/verify-main-200.json` and `.err`
- `build/scratch/00514ab5/probe-base80.json` (original weak-spec unvaried baseline)
- `build/scratch/00514ab5/probe-main-v5-200.json`
- `build/scratch/00514ab5/verify-main-v5-200.json` and `.err`
- `build/scratch/00514ab5/write-scan-constants.txt`, `write-scan-descriptor-region.txt`,
  `write-scan-misc.txt`, `xrefs-*.txt`

## Next

1. Continue the strengthen queue: `0x0047bd90` (240-byte tables), `0x004c9060` (aliased position
   buffer), `0x00535d14` (fake-file seeds/checksum waiver), `0x00536096` (about 4 KB pool data),
   `0x005c7b30` (8 bytes at `0x00b477b0+8`).
2. If the lead agrees, record the exact-width CRT dword `0x00b4772c..30` as never-written CRT state.
3. Keep broad constant-range additions out of the interleaved `0x644xxx`, `0x7c2xxx`, `0x890xxx` and
   `0x894xxx` regions unless a write scan proves each narrow subrange.
