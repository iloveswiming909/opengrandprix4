# Lane C batch 11 (2026-12-22) - item 38 vec layouts for `0x0044ef50` and `0x00450b20`

Worktree `ogp4-devinc`, branch `devin/lanec-item38-11`, based on `origin/main` `79e51952` (after #175).
Lane C scope only: two files in `specs/layouts/` and this note. No accepted source under `src/` was edited,
no ledger command touched the live ledger, and no lane A gate/schema file was changed. Probing used the
scratch ledger home `build/scratch/verifyhome` (a copy of the Dec 11 ledger backup plus `liveness.json`) and
the install's `GP4.exe` read-only. Scratch candidates and probe JSON under `build/scratch/` are evidence, not
PR content.

## For the lead

1. Item 38's two layouts are ready: `specs/layouts/vec_0044ef50.json` and
   `specs/layouts/vec_00450b20.json`. Both functions are still reconstruction work, so there is no accepted
   source for a no-model re-verify batch here. The useful next step is to make these spec strings available
   to the lane B worker that retries the deferred rows:

   ```text
   0x0044ef50: thiscall(ptr[0xbb0]:layout=vec_0044ef50, u32, u32, u32) -> void
   0x00450b20: thiscall(ptr[0x44]:layout=vec_00450b20, ptr[0x54]:bytes) -> u32
   ```

2. The original-only probes both reach complete coverage with no invalid cases:
   - `0x0044ef50`: **200/200 valid, 0 invalid, 15/15 blocks, 16/16 branch directions**, `ni_checked=8`,
     `fs_ok`, no warnings, no unvaried inputs;
   - `0x00450b20`: **200/200 valid, 0 invalid, 10/10 blocks, 8/8 branch directions**, `ni_checked=6`,
     `fs_ok`, no warnings, no unvaried inputs.

   The old input-shape blocker is therefore closed: independent null/capacity/pointer fields are no longer
   needed, and the growth `HeapReAlloc` is a valid modelled heap operation. If a worker now fails either row,
   the failure should be in reconstructing the body or in a different gate, not because the vector input
   itself faults or ends external.

3. The `index_off` states are deliberately the schema's trusted-slot states. Both originals trust a
   non-`-1` cached/pending index without validating that it is free; the layouts therefore cover the real
   trusted-index branch, including overwrite-like states, while keeping every index in capacity so the input
   itself is memory-safe. They do not rely on oracle heap-floor addresses.

## 1. `0x0044ef50` evidence and layout

The function reads the cached free index at `this+0xbac`. If it is `-1`, it scans up to the capacity dword
at `this+0xba0` through the 0xc-byte records at `this+0xba8`; record `+4` zero means free. When the scan
reaches capacity it raises capacity by `0x400`, allocates with `HeapAlloc` for a null entries pointer or
reallocates with `HeapReAlloc` for an existing pointer, zero-fills the new records, writes the three argument
dwords into the selected record, and may cache the next free index after a guarded next-record read.

`vec_0044ef50.json` is the exact lanea-5 row:

```json
{"off": "0xba8", "type": "vec", "record": "0xc", "capacity_off": "0xba0",
 "index_off": "0xbac", "free_off": 4, "fill": "bytes"}
```

in a 0xbb0-byte object. The other object bytes are not read by this function. The vector backing store is
heap-owned and exactly capacity-sized for positive capacity, with leading used records carrying nonzero `+4`
markers and the remaining records zero. That covers:

- null/zero-capacity growth through `HeapAlloc`;
- capacity-zero but non-null small heap blocks through `HeapReAlloc` (a valid modelled heap block);
- full-vector growth and partial-vector reuse;
- cached-index use and the uncached scan;
- both outcomes of the guarded next-free cache store.

## 2. `0x00450b20` evidence and layout

The function reads pending index `this+0x34`, count `this+0xc`, records pointer `this+0x28` and capacity
`this+0x40`. A pending index other than `-1` is trusted as the destination and cleared; otherwise the
destination is the count. Appending at a full count/capacity boundary raises capacity by `0x800`, grows the
backing store with `HeapAlloc` or `HeapReAlloc`, zeroes the new 0x54-byte records and emits the static
"Extending Material bin" debug string. It then copies the caller's 0x54-byte source record and stores 1 in
the destination record's first dword.

`vec_00450b20.json` is the exact lanea-5 row:

```json
{"off": "0x28", "type": "vec", "record": "0x54", "capacity_off": "0x40",
 "count_off": "0xc", "index_off": "0x34", "fill": "bytes"}
```

in a 0x44-byte object. The other object bytes are not read by this function. Count is bounded by capacity,
the backing allocation is heap-owned, and pending index is either `-1` or inside capacity. That covers the
null-vector allocation, full-vector reallocation, append-in-place and trusted pending-index paths.

## 3. Validation

1. JSON syntax: both files parse with `python -m json.tool`.
2. Distribution check over 200 seeds with the exact specs above:
   - `0x0044ef50`: null and non-null backing states occurred, capacity zero occurred, 95 grow-scan cases,
     72 reuse-scan cases, 111 uncached (`-1`) cases and 89 trusted-index cases;
   - `0x00450b20`: null and non-null backing states occurred, capacity zero occurred, 95 full/growth states,
     72 reuse states, 120 pending-`-1` cases and 80 trusted-index cases.
   Every positive-capacity backing store was heap-owned and sized from its capacity; every generated count
   and index was in range.
3. Committed-schema regression: `tests.test_vec_layout` and `tests.test_input_layouts`, **28/28 pass**
   (output in the uncommitted evidence file `build/lanec11-input-layout-tests.txt`).
4. Original-only probes with skeleton candidates whose only purpose was to carry the two spec strings:
   lint pass, build pass, then the original ran 200/200 valid cases for each function with complete block and
   branch coverage as quoted above (`build/scratch/0044ef50/probe.json` and
   `build/scratch/00450b20/probe.json`).

## Next

1. Item 25's remaining lane C row is the non-empty `0x5b7920` list for `0x00503c50`.
2. Item 19a's `Class_005f04b8` layouts are the next concrete object-layout batch.
3. Item 44 should be done before FILE-format layouts for items 28/39 and `0x0054c2a3`.
