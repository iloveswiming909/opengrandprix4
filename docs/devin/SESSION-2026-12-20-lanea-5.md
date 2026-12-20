# Devin Session 2026-12-20 (Lane A, vec layout field)

Worktree `ogp4-devin`, branch `devin/vec-layout-01` from `origin/main` after PR #121. This pass took
the last oracle-model piece of item 25 in `docs/SESSION-2026-12-19-desktop-p7.md`: the "heap-model
block or paired null/capacity fill" for 0x0044ef50 and 0x00450b20. No ledger authority was used.
Earlier in the day this session also opened PR #125 (`IDirect3DDevice8::GetInfo` + `MoveFileA`) on
branch `devin/getinfo-movefile-01`, so item 25's COM model and item 24's rename model are separate.

## Item 25: the vec layout field

Both target functions are the same idiom - a vector of fixed-size records grown by
`HeapAlloc`/`HeapReAlloc` when no free slot remains - and both deferrals say independent random
fields cannot express it:

- 0x0044ef50 (entries +0xba8, capacity +0xba0, cached free index +0xbac, 0xc-byte records whose +4
  dword is zero when free): a null entries pointer with nonzero capacity faults the scan at
  `[null+4]`; a non-heap entries pointer makes the growth `HeapReAlloc` external.
- 0x00450b20 (items +0x28, count +0xc, capacity +0x40, pending index +0x34, 0x54-byte records):
  40%+ of generated cases faulted the original or went external for the same reason.

`gp4re/emu.py`'s object-layout fields have a new `vec` type that draws the whole state as one
correlated tuple:

- capacity small (0..8, sometimes 0x10), written at `capacity_off`;
- count of leading used records in `[0, capacity]`, forced to `capacity` a third of the time so the
  grow path is covered, optionally written at `count_off`;
- the records pointer: null only when capacity is zero (the fresh vector the growth path allocates),
  otherwise a heap-owned block of exactly `capacity*record` bytes, so `HeapReAlloc` of it never ends
  external;
- with `free_off`, the first `count` records carry a nonzero marker dword and the rest zero, so a
  free-slot scan ends exactly at `count` (reuse when `count < capacity`, grow when equal);
- optionally `index_off` gets `-1` or an in-range index, covering both the cached/pending branch and
  the plain append branch. Memory-safety analysis against both functions' disassembly: every write
  index is `< capacity` or goes through the growth realloc first, so no case faults from the vector
  state itself.

The draws come from the case generator's single stream in field order, so cases stay deterministic
per seed, and all heap blocks are registered with exact sizes (the `@heap` mechanism of PR #109).

Checked against the two originals by hand:

- 0x0044ef50: capacity 0 + null skips the scan (`test eax,eax; jbe`) and grows through `HeapAlloc`;
  count == capacity exhausts the scan and grows through `HeapReAlloc`; count < capacity stops the
  scan at count and reuses. The post-write read of the next record's marker at `uVar7+1` is in-bounds
  because it is guarded by `uVar7 < capacity - 1`.
- 0x00450b20: pending `-1` leaves `uVar7 = count`, so the append/grow check always runs; pending in
  range writes in-bounds whether or not it equals count; count == capacity grows first.

## Tests

New `tests/test_vec_layout.py` (6 tests): the correlation invariants over 60-80 seeds (null only
with zero capacity, heap block sized by capacity, count bounded, index -1 or in range, both grow and
reuse cases, both index branches), the free-scan marker pattern, JSON validation errors, and an
end-to-end differential-oracle run whose synthetic target `HeapReAlloc`s the vec pointer: pass,
never external, `HeapReAlloc` in the import log.

Incidental fix: `tests/test_input_layouts.py`'s fake generator did not accept the `heap` kwarg that
`input_layouts.global_buffers` passes since PR #109 - the suite has been red on origin/main since
(same class of breakage as the wallclock fake fixed in PR #122). One-line test-fake repair included
here so the suite is green again.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."`:

- `tests.test_vec_layout tests.test_input_layouts tests.test_struct_fill tests.test_enum_callbacks
  tests.test_dep_fingerprint tests.test_ckpt8_rules`: 94/94 OK;
- `tests.test_emu_soundness tests.test_com_model tests.test_gate_soundness tests.test_memory_exempt`:
  78/78 OK;
- `python -m compileall -q gp4re tests` and `git diff --check`: pass.

## For the lead / lane C

The feature is ready for lane C to author the two layouts (specs are theirs):

- 0x0044ef50: `{"off": "0xba8", "type": "vec", "record": "0xc", "capacity_off": "0xba0",
  "index_off": "0xbac", "free_off": 4, "fill": "bytes"}` in the object layout for its `this`
  (count lives only inside the vector itself - this function scans, it has no count field).
- 0x00450b20: `{"off": "0x28", "type": "vec", "record": "0x54", "capacity_off": "0x40",
  "count_off": "0xc", "index_off": "0x34", "fill": "bytes"}`.

`specs/layouts/README.md` documents the field. This PR touches `gp4re/emu.py`, which is core-gate
in the D14 fingerprint, so the next nightly after merge is a full regress either way - there is no
cheaper slicing for gate-code changes.
