# Emulator input layouts

A spec argument `ptr[0x200]:layout=<name>` fills the buffer from
`<name>.json` instead of random bytes, so the original function sees plausible
data (finite floats, valid indices, real nested pointers) and its cases stay valid.

```json
{
  "size": 512,
  "fields": [
    {"off": 0,    "type": "f64", "lo": -3.15, "hi": 3.15},
    {"off": 8,    "type": "f32", "lo": 0,     "hi": 90},
    {"off": 16,   "type": "i32", "lo": 0,     "hi": 21},
    {"off": 20,   "type": "ptr", "size": 64,  "fill": "f32"}
  ]
}
```

Types: `i8 u8 i16 u16 i32 u32 f32 f64 ptr`. Unlisted bytes are zero. The lead
writes these alongside `include/gp4/types/*.h` when workers ask for a layout.

For fixed-address state, `; globals=layout=<name>` uses a layout with a
`globals` array. Each entry specifies `addr`, `type`, and optional `lo`/`hi`;
`count` and `stride` repeat a field across records. Addresses and strides may
be integers or hexadecimal strings. Only declared fields are varied, so a
byte discriminator can be tested without corrupting neighbouring pointers.
`search_0066d82c.json` records the fields read by `0x00409c13`.

Repeated `u8` fields may use `"pattern": "bit_scan", "bit": 128` to mix
independent bytes with all-clear and exactly-one-set-bit cases. Other bits
still vary. This exercises both early exits and an exhausted scan without
changing the function's memory model. The pattern cannot also use `lo`/`hi`.

More field options (all validated by `gp4re/input_layouts.py`):

- `"points_into": {"base": "0x8943a0", "stride": "0x160", "lo": 4, "hi": 26}` on
  a `u32` global: the value is `base + k*stride` for a random k in
  lo..hi, i.e. a record-aligned pointer into a fixed array (end pointers,
  cursors). It may repeat with `count`/`stride` for a pointer table; every entry
  draws independently. `records_008943a0.json` uses it.
- `"alias": "<addr of an earlier field>"`: in about half the cases the field
  holds the same bytes as that earlier field, otherwise its own value
  (equality selectors such as `cmp esi,[0x679d2c]` after `mov esi,[0x679d30]`).
  With `count`/`stride` on both fields, entry k aliases entry k of the source
  table; a single source entry broadcasts to every target entry.
- `"prefix": [0, 1, 5, 22]` on a repeated (`count` > 1) integer global field: draw n
  from the list, give the first n entries nonzero values (from `values` without 0, or
  random) and zero the rest - a table filled up to n slots (all slots used = `count`).
  Add `"alias_always": true` when the game keeps the two equal as an invariant
  (e.g. two counters an int3 assertion compares): then they are equal in every case.
- `"values": [0, "0x41c", "0xffff"]` on integer fields: pick from the list
  (offset tables with terminators, nonzero divisors with both signs as two's
  complement). Cannot be combined with `lo`/`hi`.
- On `ptr` fields: `"bias": "0x15e"` stores `buffer + bias` (the code reads at
  negative offsets), `"nullable": true` makes the pointer null in about a
  quarter of the cases, and `"heap": true` allocates the pointee in the
  emulator's modelled process heap. Use heap ownership when the target passes
  the spec-supplied block itself to `HeapReAlloc`, `HeapFree` or `HeapSize`;
  in an inline spec the same ownership is the fill suffix `@heap`
  (`ptr[0x40]:bytes@heap`, `{0x204:ptr[0x40]:zero@heap}`). Nested inline fills
  can use the same suffix at every level, so a finite heap-owned list is
  expressible without a new schema, for example a root node whose `+0x230`
  link is another heap node or null:
  `{0x230:nptr[0x234]:{0x230:u32{=0}}@heap}@heap`.

- `"type": "vec"` on a pointer-buffer field: one coherent dynamic-array state
  (the scan/grow vector idiom) instead of independent dwords. Use it when the
  target grows a record array with `HeapAlloc`/`HeapReAlloc`: independent random
  fields fault the scan (null pointer, nonzero capacity) or end external
  (`HeapReAlloc` of a block the run did not allocate). The field writes:
  - the records pointer at `off`: null only when the capacity is zero,
    otherwise a heap-owned block of exactly `capacity*slots_per_capacity*record`
    bytes, so `HeapReAlloc` of it is valid;
  - the capacity dword at `"capacity_off"`, drawn small (0..8, sometimes 0x10);
  - the count of used leading records at `"count_off"` (optional): `count ==
    capacity*slots_per_capacity` in about a third of the cases (the grow path),
    otherwise uniform below it (the reuse path);
  - `-1` or an in-range index at `"index_off"` (optional): a cached/pending
    slot of the object;
  - with `"free_off"` (a dword offset inside each `record`-byte record): the
    first `count` records carry a nonzero marker there and the rest zero, so a
    scan for a free slot ends exactly at `count`.

  Example (0x0044ef50: entries at +0xba8, capacity at +0xba0, cached free index
  at +0xbac, 0xc-byte records whose +4 dword is zero when free):

  ```json
  {"off": "0xba8", "type": "vec", "record": "0xc", "capacity_off": "0xba0",
   "index_off": "0xbac", "free_off": 4, "fill": "bytes"}
  ```

  `slots_per_capacity` defaults to 1. Set it when the capacity dword counts
  groups rather than entries: 0x0045e130 grows when count `+8` reaches
  capacity `+0x10` times eight, with parallel arrays at `+0xc` (0x1c-byte
  entries) and `+0x14` (dwords):

  ```json
  {"off": "0xc", "type": "vec", "record": "0x1c", "capacity_off": "0x10",
   "count_off": "0x8", "slots_per_capacity": 8, "fill": "bytes",
   "parallel": [{"off": "0x14", "record": 4}]}
  ```

  Every `"parallel"` entry is a separate heap-owned array whose length in
  entries is the same `capacity*slots_per_capacity`; the arrays are present or
  absent together. A vector that keeps no spare capacity at all (0x00454550
  and 0x004544c0, whose pointer is reallocated on every append) writes the
  same dword offset as `"capacity_off"` and `"count_off"`; the heap block is
  then exactly `count*record` bytes. That aliased form requires
  `slots_per_capacity` 1.

  `vec` cannot repeat and needs no other options; the pointer is always
  heap-owned.

Every layout carries an `_evidence` string: which instructions read the
fields and why the chosen domain is valid (no faults, both branch outcomes).

Pointer-buffer layouts (`size` + `fields`) accept the same repetition and
choice options: `"count"`/`"stride"` repeat a field across records inside the
buffer (`off + k*stride`, offsets may be hex strings), `"values"` picks from a
list, and `ptr` fields take `"nullable"` and `"bias"`. A field outside the
buffer is an error. `group_00431e58.json` uses all of these.

`"alias_reg": "esi"` on a single `u32` global: in about half the cases the
global holds the value of that register argument (equality selectors such as
`cmp esi,[0x66d820]`). Pair it with a spec register of type
`rec[base,stride,lo..hi]` (record-aligned address into a fixed array) when the
register must point into a game array whose fields the same layout varies.
A register that must stay a fixed number of records away from another one
(a `[edi,ebp)` range walk) uses the spec type `rel[reg,stride,lo..hi]`:
`ebp:rel[edi,0x160,1..12]` is edi + k*0x160 with k drawn from 1..12; `reg`
must be an earlier input of the same spec.

A spec may compose global layouts: `; globals=layout=state_0066d8c0+bits_x`
applies each in turn (later fields win where they overlap), so a function that
reads two families of state reuses both layouts instead of copying fields.

`"sign_of": "<addr of an earlier dword field>"` makes a dword the sign
extension of that field (0 or 0xffffffff): the high half of a 64-bit pair
`lo, hi = lo >> 31` as produced by `cdq`.

## MSVC vector-state inputs (`msvcvec` + `vecpos`)

A pointer argument can use an `msvcvec[...]` fill when the object contains the MSVC6
`std::vector` triple `_First/_Last/_End`. The schema draws the number of constructed records
(`size`) and spare record slots (`spare`) as one state, allocates exactly
`(size+spare)*record` bytes in the modelled heap, and writes coherent pointers:

```text
ptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..8,spare=0..4]
```

Here `first`, `last` and `end` are byte offsets of the three dword fields inside the object;
they need not be the object's first bytes. `size` is the element count (`last-first`) and
`spare` the unused capacity (`end-last`), both in records. Capacity zero is the null empty
vector: all three fields are zero and no backing allocation exists yet. Positive capacity is
heap-owned, so vector growth can validly `HeapFree` or `HeapReAlloc` the pointer. `elements`
may be `bytes` (default), `zero`, `f32`, `f64` or `i32`; the rest of the object is zero.

A scalar insertion cursor belonging to that vector is a separate argument of type
`vecpos[...]`, naming the earlier vector-object input (`argN` in compiled conventions, or the
input register in `regs`):

```text
thiscall(ptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..8,spare=0..4],
         vecpos[arg0], i32[0..12], ptr[0x10]:bytes) -> void
```

`vecpos` is zero for the null empty vector. Otherwise it is record-aligned inside the inclusive
range `[First,Last]`, with the endpoints drawn often enough to cover insertion at the front,
inside the vector and at one-past-last. The object input must be non-null and unbiased; because
`vecpos` is a scalar argument it is generated before the stack image, not by a post-generation
`corr=` memory rewrite. Do not overwrite the vector triple with later `corr=` rules.

This is the replacement for oracle-dependent heap-floor spellings such as the strengthened
`0x004c9060` spec: `Last`, `End` and `pos` are derived from whichever heap block the case
generated, rather than from the deterministic post-init heap address.

## Correlated generated inputs (`corr=`)

Inline specs may add a `corr={...}` option when independent draws cannot express
a valid cross-field state. Rules run after every argument, global layout and
`gfields` entry has been generated, in written order, and overwrite declared
input-memory bytes only. Argument/register roots locate memory through their
input values; `corr` cannot rewrite the scalar value of an argument or register
itself:

```text
corr={
  0x00a66234:copy[0x00a4dc28*+0x1fb0],
  0x00a66238:nonzero_if[0x00a66234],
  arg0+0x48*+0x88#3/0xa0:near[arg0+0x48*+0x68#3/0xa0,2.0]
}
```

A path root is an absolute generated-memory address (`0x00a66234`), an ordinal
input (`arg0`, counting the spec's inputs from zero) or a general-purpose input
register. A
step `+N`/`-N` adds a byte offset; `*` dereferences the dword at the current
address. Thus `0x00a4dc28*+0x1fb0` reads the object pointer at `0x00a4dc28`
and names that object's `+0x1fb0` field, while `arg0+0x48*+0x88` reads the
array pointer at `arg0+0x48` and names array `+0x88`. A `#count/stride` step
repeats the path at the position where it is written: `...+0x88#3/0xa0` walks
records inside one array, while `0x00a955bc#3/4*+0` walks a dword table of
pointers and then dereferences entry k. A repeated source must have count 1 or
the target's count.

Operations:

- `copy[source[,width]]`: copy the bytes in about half the cases, leaving the
  independently generated target in the rest (equality and inequality paths).
  `copy_always` copies in every case. Width defaults to 4.
- `nonzero_if[source[,width]]`: the target is zero whenever the source dword
  is zero and otherwise keeps its independent draw (width defaults to 4). Use
  it for valid conditional state such as "lock flag set only while the buffer
  pointer is non-null"; the target's own type/values choose how often the valid
  nonzero state occurs.
- `near[source,radius]` / `near64[source,radius]`: write an f32/f64 target as
  the source value plus a delta in `[-radius,radius]`; a quarter of the cases
  are exact copies. Use it for geometric anchors that must stay near another
  generated coordinate while still varying independently enough to cross a
  threshold.
- `near_fixed[source,scale,radius]`: read the source as a signed dword,
  convert `int32 * scale` to an f32 target, then apply the same exact-or-near
  distribution as `near`. Fold integer shifts and fixed-point conversion
  factors into `scale`. For `0x004d9350`, the position chain uses
  `(i32 >> 5) * 0.3048 / 512`, so `scale` is `1.8603516e-5` and the table
  entries are selected before dereferencing:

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

  The first three rules also correlate the entry-time current positions: the
  target copies them to its old-position fields before overwriting them from
  the fixed-point channel, so both small and large per-frame movement occur.

Every path must resolve inside generated input memory. If a nullable input
pointer in the middle of a path is null, only that repeated element is skipped
(its independent draw is left unchanged); a bad root, nonzero wild pointer or
undeclared target is an inconclusive input-spec error, not a reconstruction
failure.

A pointer-buffer layout may set `"fill": "bytes"` at the top level: unlisted
bytes are then random instead of zero, and only the listed fields (valid
nested pointers, bounded indices, value lists) are pinned. Use it for big
records such as a car (0x41c bytes) where most bytes are flags/counters that
any pattern exercises but a few pointers must be valid.

Pointer-argument layouts compose like global ones: `ptr[n]:layout=a+b` builds
the buffer from `a` (its size and `fill` background), then overlays the fields
of `b` (and further names) on top.

Buffer-layout fields may also use `"points_into": {"base", "stride", "lo", "hi"}`
(a u32 holding a record address inside a fixed game array, optionally
`"nullable": true`), e.g. a car's segment pointer +0x1c. A global `"type": "ptr"`
field takes `"size"` and `"fill"`, and the fill may itself be `"layout=<name>"`
(a global pointer to a structured buffer such as a stream).

A buffer-layout field `{"off": 0, "type": "self", "bias": 0}` stores the address
of the buffer itself (+ `bias`; `count`/`stride` repeat it). A node whose link
dword points to itself makes a pointer chain of any depth valid (`mov esi,[esi]`
N times lands on the same node); a later field or `+` layout at the same offset
overrides it. Only allocated buffers (ptr fills, pointer arguments) can hold self
fields, not fixed-address globals. A chain that must terminate needs distinct nodes.


## File handles

The emulator's fake file system (gp4re/stubs.py) treats a handle value in 0x3000..0x3ffc (multiple of 4) that the run did not open itself as a file a caller opened earlier: it gets seeded size and contents on first use. Use such values (e.g. `"values": ["0x3000", "0x3004", "0xffffffff"]`) for handle globals that callers open before the function runs; any other unknown handle behaves as an invalid handle.


## Pointer pools

A repeated `ptr` field (count >= 2) may set `"pool": k` (1..64): k buffers are allocated per case and every entry points at one of them, chosen at random. Use it for large pointer tables (e.g. the 3136-entry text table in script_all_00835846) where one page-guarded buffer per entry would overflow the 16 MB input arena.

## COM objects (DirectX)

A pointer field (global, buffer field or spec argument) with `"fill": "com=<Interface>"` points
to a 16-byte object whose first dword is that interface's synthetic vtable in the oracle's trap
page. Every method is modelled (gp4re/com.py for Direct3D 8, gp4re/com_dx.py for DirectInput 8
and DirectSound): the call is logged with its arguments and the content of its input
structures and must match between the original and the reconstruction; results and outputs
are seeded; child objects (textures, surfaces, buffers, effects) and lock buffers are created
by the model. State such as a texture's size or a sound buffer's length is seeded on first use.
Example: `{"addr": "0x00b2e808", "type": "ptr", "size": 16, "fill": "com=IDirect3DDevice8"}`
(layout `d3ddev_00b2e808`), or in a buffer layout `{"off": "0x10", "type": "ptr", "size": 16,
"fill": "com=IDirectSoundBuffer", "nullable": true}`.

