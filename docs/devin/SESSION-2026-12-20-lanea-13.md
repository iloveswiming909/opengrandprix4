# Lane A session 13 (A1): item 35 - correlated generated inputs

Branch `devin/lanea1-correlated-inputs-02` (worktree `ogp4-devin`), started from origin/main
1183d064 and merged through origin/main aee7cd54 before the pull request.

## What item 35 needed

Lane C's p8 work had two input states that no single spec could express:

- `0x004ae2c0`: the current vertex buffer sometimes has to alias the render cache's stream-source
  pointer, while the lock flag may be nonzero only when that buffer pointer is non-null. Two specs
  covered the Unlock edge and the stream-cache-hit edge in union, but no single spec covered both.
- `0x004d9350`: the entry-time positions, reference positions and anchors must remain near the
  fixed-point channel positions that `0x0051f924` writes back over the current-position fields.
  Independent random floats almost never satisfy those radius tests.

The same gap also showed up as repeated table invariants such as element-by-element equality of
two fixed global arrays.

## The change

Inline specs now accept a post-generation `corr={...}` option. Rules run after argument, global
layout and `gfields` generation, in written order, and overwrite declared input-memory bytes only.
Argument/register roots locate memory through their input values; they do not make scalar argument
or register values writable.

Path roots are absolute generated-memory addresses, `argN` ordinal inputs or input registers.
Steps are signed byte offsets, `*` dword dereferences and `#count/stride` repetition at the exact
path position where it is written. Thus `...+0x88#3/0xa0` walks records inside one array, while
`0x00a955bc#3/4*+0` walks a table of pointers and dereferences entry k. Null nullable intermediate
pointers skip only that element; wild nonzero or undeclared memory is an inconclusive input-spec
error, not a reconstruction failure.

Operations implemented in `gp4re/spec.py`/`gp4re/emu.py`, with synthetic capture generation in
`gp4re/capture.py` mirroring them:

- `copy[source[,width]]` / `copy_always`: pointer/field equality in about half the cases or always;
- `nonzero_if[source[,width]]`: one-way conditional state - target zero whenever the source dword
  is zero, otherwise the target's own declared distribution is preserved;
- `near[source,radius]` / `near64`: correlated f32/f64 values, exact in a quarter of cases and
  otherwise within the radius;
- `near_fixed[source,scale,radius]`: signed-dword fixed-point source converted with a scale to an
  f32 target, then the same exact-or-near distribution. This is what `0x004d9350` needs; its scale
  folds the arithmetic shift and the two constant multipliers
  (`(i32 >> 5) * 0.3048 / 512`, hence `1.8603516e-5`).

`specs/layouts/README.md` now documents the syntax, path semantics, null behaviour and the two
motivating examples.

Global layouts also gained the repeated-table pieces:

- repeated `points_into` fills every entry of a pointer table independently;
- repeated `alias` copies entry k of the source table into entry k of the target table, with a
  singleton source still broadcasting. The pre-existing count-1 alias behaviour, including an alias
  to one scalar inside a strided repeated record (`carsbg_00438bd5`), is preserved.

## Scope boundary

This closes the p8 nested/correlated-input motivating cases. It does **not** close the newer
lane-C `0x004c9060` MSVC-vector request: that needs coherent grouped state spanning inline object
fields and a scalar stack argument (`pos`), and `corr` deliberately cannot rewrite scalar argument
or register lvalues. Treat that as a separate lane-A schema item rather than part of this PR.

## Validation

Using the main checkout venv with `PYTHONPATH="tests;."`:

- `python -m compileall -q gp4re tests`: pass;
- `git diff --check`: pass;
- targeted oracle/input suites: **171/171 pass** (`test_correlated_inputs`, `test_input_layouts`,
  `test_struct_fill`, `test_vec_layout`, `test_emu_soundness`, `test_capture`,
  `test_capture_epilogue_flags`, `test_spec_valuesets`, `test_gate_soundness`, `test_pipeline`);
- after the final `nonzero_if` one-way-semantics polish, the corr suite was rerun separately:
  **11/11 pass**;
- `carsbg_00438bd5` still generates (23,540 entries), and a scan of the 53 layouts containing
  `alias` found no missing or incompatible alias source.

The real-binary probes used scratch copies only; `src/` was not edited. `GP4RE_HOME` pointed at a
worktree copy of the 2026-12-11 ledger backup, never the live ledger.

### `0x004ae2c0`

Lane C's strengthened base spec plus only:

```text
corr={
  0x00a66234:copy[0x00a4dc28*+0x1fb0],
  0x00a66238:nonzero_if[0x00a66234]
}
```

Full verify of the unmodified accepted source body:

```text
lint pass, build pass, shape pass, emu pass
200/200 cases bit-exact, 0 invalid
coverage 34/34 blocks, 42/42 branch directions
missing: none
```

So the former two-spec union is now a single expressible distribution.

### `0x004d9350`

The correlation suffix used for the geometric probe correlates entry-time current positions
(copied to old positions before the update), reference positions and anchors:

```text
corr={
  arg0+0x48*+0x68#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],
  arg0+0x48*+0x6c#3/0xa0:near_fixed[0x00a955bc#3/4*+8,1.8603516e-5,2.0],
  arg0+0x48*+0x70#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0],
  arg0+0x48*+0x88#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],
  arg0+0x48*+0x8c#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0],
  arg0+0x48*+0x98#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],
  arg0+0x48*+0x9c#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0]
}
```

Original-only probe:

```text
160/160 valid, 0 invalid
coverage 44/44 blocks, 50/50 branch directions
missing: none
```

The strong input then exposed a real accepted-source defect. Full verify of the unmodified
accepted body failed bit-exact comparison at case 5, with lint/build/shape pass and 0 invalid inputs:

```text
mem 0x20004080:
original      ... 00 00 01 ...
reconstruction ... 00 01 01 ...
```

In that case `arr48=0x20004000`, so the mismatch is record 0 `+0x85`, `Flag85`. The original
instructions use the `+0x70` field:

```text
004d9540: fld dword ptr [ecx + 0x8c]
004d9546: fsub dword ptr [ecx + 0x70]
```

but the accepted source has `d2 = F8c - Y6c` (`+0x6c`) at line 142. A scratch copy with exactly
that one field changed to `Z70` (`+0x70`) then passed the full gate:

```text
lint pass, build pass, shape pass, emu pass
200/200 cases bit-exact, 0 invalid
coverage 44/44 blocks, 50/50 branch directions
missing: none
```

This is both evidence that the primitive reaches the intended states and a D17-style real break
for the lead; this PR does not edit `src/`.

## For the lead

1. This PR touches `gp4re/emu.py`, `gp4re/spec.py` and `gp4re/capture.py`; even with D14's split
   dependency fingerprints these remain part of the shared core gate hash, so expect a broad
   regress re-verification rather than a narrow model-only one. Behaviour for specs without
   `corr=` is intended to be byte-for-byte identical; no existing spec uses the new option yet.
2. `0x004d9350` is a real break under the strengthened correlated input: change the accepted
   source's reference-distance second coordinate from `Y6c` to `Z70` and reverify through the
   normal ledger route. The scratch proof is in `build/scratch/item35/004d9350_fixfull.json` in
   the lane worktree (untracked, reproducible from `build/item35_probe.py`).
3. Lane C can adopt the two corr suffixes above directly. For `0x004ae2c0`, keep the weighted
   nonzero lock values in the base spec; `nonzero_if` intentionally preserves that declared
   distribution rather than inventing bits outside it.
4. Lane C can also use repeated `alias` for table invariants such as
   `0x6f2fec[k] == 0x6f306c[k]` instead of duplicating manual draws.
5. Keep the MSVC-vector/grouped-scalar request open as separate lane-A work. The important missing
   primitive there is not another memory-memory copy; it is coherent state that can also assign a
   scalar argument such as `pos`.

## Next

- If the lead agrees item 35 is closed, the remaining p8 A1 list is empty; take the next A1 item
  from the next checkpoint/driver report, with the MSVC-vector grouped-input schema as the visible
  candidate.
- Otherwise scope any missing piece the lead wants inside item 35 before merging.
