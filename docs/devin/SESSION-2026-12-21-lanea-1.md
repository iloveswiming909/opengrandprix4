# Lane A session 1 (A1): item 36 - MSVC vector-state inputs

Branch `devin/lanea1-vector-state-01` (worktree `ogp4-devin`), started from origin/main
`40525e4` after the p8/desktop merge wave. Item 35 was already merged as PR #144, so this session
took item 36 from `docs/SESSION-2026-12-20-desktop-p8.md` section 9.

## What item 36 needed

Lane C's `0x004c9060` insert routine had to spell the vector backing store as oracle-dependent
heap-floor constants (`u32{=0x30000d48,...}` / `rec[0x30000d30,...]`). That made the input depend
on the post-init heap address and still missed the empty-vector cases. The missing primitive was a
single input distribution in which:

- `_First/_Last/_End` are coherent (`First <= Last <= End`, record-aligned);
- capacity zero is the null empty vector (`First=Last=End=0`), while positive capacity is a real
  heap allocation that growth may free or reallocate;
- allocated-empty, full and spare-capacity vectors all occur;
- the scalar insertion cursor `pos` is derived from that same generated vector, including
  `[First,Last]` endpoints and empty vectors.

`corr=` cannot express this because it rewrites memory after generation; `pos` is itself a scalar
stack/register argument and must exist before the stack image is built.

## The change

Specs now have two linked pieces:

- a pointer-buffer fill `msvcvec[record=...,first=...,last=...,end=...,size=lo..hi,spare=lo..hi]`;
- a scalar input type `vecpos[argN]` (or `vecpos[reg]` under the `regs` convention).

`gp4re/emu.py` draws the vector state as a group. Capacity zero is the null vector. Positive
capacity allocates exactly `(size+spare)*record` bytes through the modelled process heap, writes
`First`, `Last=First+size*record` and `End=First+(size+spare)*record`, and records the backing
block as heap-owned. The distribution deliberately includes null empty, allocated empty, full
(growth on insertion), spare-capacity (insertion in place) and mixed states. `elements` may be
`bytes` (default), `zero`, `f32`, `f64` or `i32`; object bytes outside the triple are zero.

`vecpos` is resolved during argument generation by the new shared `_input_value` helper, before
stack packing. It reads the already-generated vector object, returns zero for the null vector and
otherwise returns a record-aligned address in `[First,Last]`, with extra draws at the first
element, one-past-last and just before the tail as well as uniform interior positions. The
synthetic capture generator in `gp4re/capture.py` uses the same helper, so generated and synthetic
capture inputs stay semantically identical.

`gp4re/spec.py` validates the schema up front: required/unknown keys, positive record size,
distinct in-object dword offsets inside the pointer buffer, nonnegative ordered ranges, a 1 MiB
backing-store cap, valid backing fills, and `vecpos` only after an earlier non-null unbiased
`ptr[...]:msvcvec[...]` argument. Invalid combinations are input-spec errors, not silent wild
memory. `specs/layouts/README.md` documents the syntax and semantics, and
`tests/test_msvcvec_inputs.py` covers coherence, state/cursor distribution, backing fills,
capture-generation mirroring, parser validation and the `regs` convention.

## Validation

Using the main checkout venv:

- `python -m compileall -q gp4re tests/test_msvcvec_inputs.py`: pass;
- targeted input/spec suites run from `tests/` with `PYTHONPATH=..`: **57/57 pass**
  (`test_msvcvec_inputs`, `test_vec_layout`, `test_input_layouts`, `test_struct_fill`,
  `test_spec_valuesets`, `test_correlated_inputs`);
- capture replay suites for the capture.py mirror: **43/43 pass** (`test_capture`,
  `test_capture_epilogue_flags`);
- all probes used scratch copies only; `src/` was not edited. `GP4RE_HOME` pointed at a worktree
  copy of the ledger, never the live ledger.

The 0x004c9060 validation spec was exactly the grouped distribution lane C needs:

```text
thiscall(ptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..8,spare=0..4],
         vecpos[arg0], i32[0..12], ptr[0x10]:bytes) -> void
```

An original-only probe of a scratch copy gave **200/200 valid, 0 invalid**, with **50/50 blocks**
and **61/64 branch directions**. Crucially, the formerly missed empty-vector blocks
`0x4c90b8` and `0x4c91cb` are now covered. The three missing directions are allocation-null/loop
continuation edges that this input family cannot force (not the empty-vector logic).

A full differential `work try` of the same scratch copy then passed every gate:

```text
lint pass, build pass, shape pass, emu pass
200/200 cases bit-exact, 0 invalid
coverage 50/50 blocks, 61/64 branch directions
```

This proves both that the schema reaches the intended vector states and that lane C's accepted
implementation remains correct under the honest distribution; the old oracle-floor spelling is no
longer needed for that routine.

## Scope boundary

This is an input-schema PR only. It does not edit `src/`, lane C's accepted spec, or the
lead-owned `specs/coverage_waivers.tsv` rows for 0x004c9060. It also does not yet implement item
40 (capture-replay memory/time cost).

## For the lead

1. This PR touches `gp4re/emu.py`, `gp4re/spec.py` and `gp4re/capture.py`; under the D14
   fingerprint rules these are shared gate inputs, so expect broad regress re-verification after
   merge. Specs without `msvcvec`/`vecpos` are intended to generate exactly as before.
2. Once merged, lane C can replace 0x004c9060's heap-floor spelling with the spec shown above.
   The lead-owned coverage waivers around `0x4c90b8`/`0x4c91cb` and the heap-floor rationale can
   then be revisited; I did not edit them.
3. The distribution deliberately has no oracle-dependent addresses. It should be reusable for
   other MSVC6 vector triples by changing only `record`, field offsets and the count/capacity
   ranges.
4. `vecpos` intentionally refuses nullable or biased vector-object pointers. If a real callee
   needs one of those shapes, treat that as a new evidenced schema extension rather than relaxing
   the validation blindly.

## Next

Item 40 is the remaining assigned A1 item: capture-replay cost on the phase-6 rows
(`0x0041ae6c`, `0x00444517`, `0x00443393`). The next session/branch should profile one try alone
and bound or cache materialised heaps; first inspection shows v2 `read_capture` decompresses heap
records, `materialize_heap` copies them into full per-region bytearrays, and derived captures keep
further full-image materializers, so memory can multiply quickly across parents.
