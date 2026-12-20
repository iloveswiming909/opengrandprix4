# Devin Session 2026-12-20 (Lane C, strengthen batch 4)

Worktree `ogp4-devinc`, branch `devin/lanec-strengthen-04`, based on `origin/main` `b9eb626` (PR
#126). Lane C scope only: `specs/constants.json`, `specs/layouts/sprite_0047bd90.json`, and this
note. No ledger command was run and no accepted source under `src/` was edited. Scratch probes under
`build/scratch/0047bd90/` are evidence, not PR content.

## For the lead

1. Re-verify `0x0047bd90` as a no-model batch after the mechanical ledger rename and the exact
   `GP4_IMPL` substitution in section 3. The strengthened spec passes the full gates in scratch:
   lint/build pass, shape pass tier A with `globals_jaccard=1.0`, emu pass, 200/200 cases, zero
   invalid cases, no unvaried-input warning, and full block/branch coverage.
2. This is not a case where the 240 bytes needed arbitrary fuzzing. Four bytes are an invariant
   sprite scale, four are the active CPU-dispatch function pointer, four are the dispatch state, and
   the remaining 228 are the never-written default implementation table. The layout pins one coherent
   post-dispatch SSE2 state; the constant range only documents the immutable default table.
3. Please review the new constant range `0x009e8668..0x009e874c`. The active table
   `0x009e8580..0x009e8663` is deliberately not constant: the first-use dispatcher copies and patches
   it at runtime. `0x009e8754` is likewise runtime state, not a constant.
4. Do not fuzz the dispatch pointer/state independently. The image pair (`0x55bde2`, `0xffff`) and
   each post-init implementation pair are coherent, but mixed pairs are not; in particular a non-
   `0xffff` state with the wrapper pointer recurses forever. The layout language has no correlated
   value-pair feature, so the layout pins the SSE2 pair that Unicorn's CPUID selects.
5. No coverage waiver is requested. The baseline already had full leaf coverage; this batch removes
   the unproven static-input warning. The timeout-unit bug from the earlier Lane C notes remains a
   lane-A carryover but did not affect this leaf.

## 1. What the 240 unvaried bytes are

The original accepted-spec probe (`build/scratch/0047bd90/probe-base80.json`) passed 80/80 cases
with full coverage and exactly the strengthen-request warning:

```text
0x006433f4+4, 0x009e85a8+4, 0x009e8668+228, 0x009e8754+4
```

Their meanings are:

| bytes | meaning | resolution |
|---|---|---|
| `0x006433f4+4` | sprite scale read by `0x47bd90` | pinned to 1.0: its only write is `mov [0x6433f4],0x3f800000` at `0x47d853`, in the sprite-loop prologue before the `0x47d9a5` call to this leaf |
| `0x009e85a8+4` | active matrix-helper entry, jumped to by `0x55bdef` | pinned to the post-dispatch SSE2 implementation `0x58fa00` |
| `0x009e8668+228` | 57-dword default implementation table copied by the CPU dispatcher | added to `specs/constants.json` as never-written image code pointers |
| `0x009e8754+4` | CPU-dispatch state | pinned to 2, the SSE2-dispatched state |

## 2. CPU-dispatch evidence

`0x0055bdef` is just `jmp [0x9e85a8]`. In the image that entry is the first-use wrapper `0x55bde2`
and `0x9e8754` is `0xffff`. The wrapper calls `0x578fad`, which copies 57 dwords from the default
table `0x9e8668..0x9e874b` into the active table `0x9e8580..0x9e8663`, probes CPU features, patches
entries, and stores the feature state.

Relevant implementation values for entry `+0x28` are:

- `0x55e712`: x87 fallback, state 0;
- `0x595df2`: 3DNow path, state 1;
- `0x58fa00`: SSE/SSE2 path, states 2/3.

Unicorn CPUID evidence (`build/scratch/0047bd90/cpuid-probe.txt`): leaf 1 `edx=0x078bfbfd`, so SSE
bit 25 and SSE2 bit 26 are set; extended leaf `0x80000001` `edx=0x28100800`, so the 3DNow extended
bit 31 is clear. The selector therefore chooses state 2 and entry `0x58fa00` here.

I probed each coherent pair separately:

| pair | probe result |
|---|---|
| x87 `0x55e712`, state 0 | 40/40 valid, full coverage, no unvaried warning |
| SSE2 `0x58fa00`, state 2 | 40/40 valid, full coverage, no unvaried warning |
| 3DNow `0x595df2`, state 1 | original faults at `0x595ba0` (`femms`/3DNow), so excluded as unemulable input |

The layout pins the SSE2 pair because it is both coherent and the pair this oracle's CPUID selects.
The x87 pair is valid hardware state but needlessly repeats the same leaf coverage; mixed pairs would
be invalid state, so they were not drawn independently.

## 3. Layout and recommended substitution

The new `specs/layouts/sprite_0047bd90.json` writes only three dwords:

- `0x6433f4 = 1.0f`;
- `0x9e85a8 = 0x0058fa00`;
- `0x9e8754 = 2`.

Recommended source substitution (the scratch copy also made the mechanical ledger rename):

```cpp
GP4_IMPL(0x0047bd90, Sprite_EmitQuad, "cdecl(ptr[8]:{0:ptr[0x98]:bytes}, ptr[0x70]:{0x18:i32[-100000..100000], 0x1c:i32[-100000..100000], 0x20:i32[-100000..100000], 0x60:i32[0..5000], 0x68:i16[-100..1000]}, ptr[0x48]:f32{=1.0,2.0,0.5}, i32[-70..70], u8{=0,1,2}) -> i32; globals=layout=sprite_0047bd90; gfields={0x00a4b310:f32{=0.0,1.5,-3.25,40.0}, 0x00a4a310*1024/4:f32{=1.0,0.25,2.0}}")
```

## 4. Validation

Input-generation sanity check: every generated case writes exactly `0x6433f4=0000803f`,
`0x9e85a8=00fa5800` and `0x9e8754=02000000` little-endian.

Original-only probe of the final layout, `build/scratch/0047bd90/probe-layout80.json`:

```text
80/80 valid, 0 invalid, fs_ok true
coverage 14/14 blocks and 10/10 branch directions
unvaried inputs: none
```

Full differential verification of the accepted reconstruction plus only the mechanical rename/spec
substitution, `build/scratch/0047bd90/verify-layout200.json`:

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: 200/200 cases, 0 invalid, fs_ok true, ni_checked 9
coverage 14/14 blocks and 10/10 branch directions
warnings: none
```

Regression tests:

```text
PYTHONPATH=. ../opengrandprix4/.venv/Scripts/python.exe -m unittest tests.test_input_layouts -v
Ran 17 tests in 3.573s
OK

PYTHONPATH=. ../opengrandprix4/.venv/Scripts/python.exe -m unittest tests.test_layout_gen -v
Ran 7 tests in 1.180s
OK
```

Other evidence artifacts: `write-scan.txt`, `asm-47d500.txt`, `asm-cpudispatch.txt`,
`asm-matriximpl.txt`, `probe-x87-40.json`, `probe-sse1-40.json`, `probe-sse2-40.json` and
`cpuid-probe.txt` under `build/scratch/0047bd90/`.

## Next

1. Continue the strengthen queue: `0x004c9060` (aliased position buffer), `0x00535d14` (fake-file
   seeds/checksum waiver), `0x00536096` (about 4 KB pool data), `0x005c7b30` (8 bytes at
   `0x00b477b0+8`).
2. Consider a correlated small-state/grouped-values layout feature for dispatch-like pairs; here a
   single coherent pinned pair was sufficient.
