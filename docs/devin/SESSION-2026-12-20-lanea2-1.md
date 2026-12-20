# Devin Session 2026-12-20 (Lane A2, heap-owned vector/list inputs)

Worktree `ogp4-devin2`, branch `devin/lanea2-heap-model-01` from current `origin/main`. This pass
took checkpoint item 8 for the four functions PR #126 did not cover: 0x00454550, 0x004544c0,
0x0045e130 and 0x004acc30. No ledger authority was used and no game/install file was touched.

## Item 8: heap-owned vector/list input forms

The existing `@heap` ownership mechanism already covers simple blocks and nested heap-owned lists.
What did not fit PR #126's `vec` field was the remaining vector shape variety:

- 0x00454550 and 0x004544c0 keep no spare capacity at all: one dword is both the element count and
  the allocated capacity, and every append reallocates the pointer. `vec` now treats equal
  `capacity_off` and `count_off` as that exact-count state, with the heap block exactly
  `count*record` bytes.
- 0x0045e130 counts entries at +8 but capacity groups of eight at +0x10, then reallocates two
  parallel arrays (+0xc with 0x1c-byte entries, +0x14 with dwords). `vec` now has
  `slots_per_capacity` (logical entries per capacity unit) and `parallel` (separate heap arrays
  sharing the same capacity/presence state).
- 0x004acc30 needed no schema extension. A nested nullable inline buffer with `@heap` at every
  level already allocates every list node in the modelled process heap and terminates validly; the
  test pins that form down so it does not regress.

`specs/layouts/README.md` documents all three forms with target-specific examples.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `python -m unittest tests.test_vec_layout -v`: **9/9 OK**. New coverage proves exact-count block
  sizing and both null/non-null branches, grouped parallel-array correlation and both grow/reuse
  cases, nested heap-list allocation/termination in three length cases, and schema validation.
- `python -m unittest tests.test_vec_layout tests.test_input_layouts tests.test_struct_fill
  tests.test_emu_soundness tests.test_dep_fingerprint -v`: **102/102 OK**.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.

## For the lead

After merge, requeue these item-8 deferrals for lane B:

1. 0x00454550 - use an object layout vec field like
   `{"off": "0x204", "type": "vec", "record": 4, "capacity_off": "0x200", "count_off": "0x200", "fill": "bytes"}`.
2. 0x004544c0 - the same exact-count form at
   `off 0x20c, capacity_off 0x208, count_off 0x208, record 4`.
3. 0x0045e130 - use the documented grouped form:
   `{"off": "0xc", "type": "vec", "record": "0x1c", "capacity_off": "0x10", "count_off": "0x8",
     "slots_per_capacity": 8, "fill": "bytes", "parallel": [{"off": "0x14", "record": 4}]}`.
4. 0x004acc30 - no layout-schema wait remains. A suitable inline global form is
   `gfields={0x00a64f50:nptr[0x234]:{0x208:u32[0..4],0x230:nptr[0x234]:{0x208:u32[0..4],0x230:u32{=0}}@heap}@heap,0x00a65178*5/0x230:u8[0..1]}`;
   deeper chains can repeat the nested node in the same way.

## Next

- Lane C's Win32 model asks: FileTime conversions for 0x0046b360 and no-message PeekMessageA.
- Item 34 runtime-state exclusions for the unvaried-input warning.
