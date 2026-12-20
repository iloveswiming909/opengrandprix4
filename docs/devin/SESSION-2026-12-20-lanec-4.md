# Devin Session 2026-12-20 (Lane C, strengthen batch 5)

Worktree `ogp4-devinc`, branch `devin/lanec-strengthen-05`, based on `origin/main` `b9eb626` (PR
#126). Lane C scope only: `specs/coverage_waivers.tsv` and this note. No ledger command was run and
no accepted source under `src/` was edited. Scratch probes under `build/scratch/004c9060/` are
evidence, not PR content.

## For the lead

1. Re-verify `0x004c9060` as a no-model batch after the mechanical ledger rename and the exact
   `GP4_IMPL` substitution in section 4. The strengthened spec passes the full gates in scratch:
   lint/build pass, shape pass tier A, emu pass, 200/200 cases, zero invalid cases, no warnings.
   With the waiver rows in this PR the coverage report is 48/50 blocks and 60/64 branch directions.
2. Please review the 11 new waiver rows individually. They are deliberately not required for the
   strengthened spec to pass: before them the same input model passed 200/200 with 48/51 blocks and
   50/64 branch directions. The rows classify one overflow fault path, two null/overflow fault
   guards and seven truly dead compiler guards; they do not hide the remaining empty-vector coverage.
3. The input model uses the oracle's deterministic post-init heap floor, `0x30000d30`
   (`build/scratch/004c9060/heap-floor.txt`). That is the one ugly part of the substitution. It is
   needed because the spec language cannot say "`Last`/`End`/`pos` are offsets of the pointer just
   written in `First`". If that oracle-dependent spelling is unacceptable, the right fix is the
   vector-state schema feature in section 5, not a return to fixed image memory.
4. Do not add a fault waiver for `0x4c9134:taken`. It looks like a null-allocation guard, but an
   empty vector inserting one element can survive a failed growth allocation: every copy loop is
   empty, so the null destination is never advanced or dereferenced. The empty-vector probe below hit
   both directions of `0x4c9134` with 1500/1500 valid cases.
5. The remaining uncovered coverage is exactly the correlated empty-vector state. It is a schema
   blocker, not evidence that the code is dead or faulty. A lane-A vector-state/grouped-input feature
   is needed to cover it honestly in the same input distribution as the nonempty cases.

## 1. What was weak

The accepted spec put the vector storage at fixed image memory `0x00a52060` and varied it with
`gfields`. That passed, but it did not model what the function really owns: `std::vector` element
storage is heap memory, `pos` aliases that storage, and the growth path frees the old heap block.
The strengthen request therefore asked for an aliased generated element buffer plus the empty-vector
and allocation-failure edges.

The function is the MSVC6 `std::vector<12-byte-record>::insert` body. Its four direct calls in
`0x004c7d70` (`0x4c7e31`, `0x4c7e56`, `0x4c7f1f`, `0x4c7fc4`) all push count 1 (`ebp=1`) and a record
copy; the wider count range below is deliberate coverage-directed fuzzing, not a claim about the
caller.

## 2. Strengthened nonempty-vector input

The replacement spec makes the object inline at the first argument. Its `First04` field is itself a
nested `ptr[0x90]:bytes@heap`, so the element buffer is generated in the modelled process heap and
`HeapFree(First)` in the growth path receives exactly a block the run owns. The backing size `0x90`
is the maximum capacity used here (12 records). The four vector states are all coherent:

- size 2, capacity 8;
- size 2, capacity 12;
- size 8, capacity 8;
- size 8, capacity 12.

`pos` is record-aligned at index 0, 1 or 2, hence always inside `[First,Last]` even for the smallest
vector. Counts 0..12 exercise both in-place insertion and growth. The input-generation check
(`input-check.txt`) found all 200 generated cases coherent: four size/capacity pairs, positions
0..2, 113 growth cases and 87 in-place cases. The full run's import log independently confirms the
split: 113 `HeapAlloc` and 113 `HeapFree` calls.

The oracle's init calls leave the heap floor at `0x30000d30` after three deterministic initialiser
blocks. The nested backing allocation is the first case heap allocation, so it starts there. That is
why the `Last`/`End` values and `rec[...]` base use the constant. The generated `First` pointer and
the constants were checked to agree on every case.

## 3. Edge analysis and waiver rows

The original missing coverage splits into six kinds:

| edge | missing sites | resolution |
|---|---|---|
| empty vector | blocks `0x4c90b8`, `0x4c91cb`; directions `0x4c9096:taken`, `0x4c90b6:fallthrough`, `0x4c91c9:fallthrough` | reachable valid input, still uncovered because the spec language cannot correlate the empty/nonempty vector state with `pos` |
| empty-vector allocation failure | `0x4c9134:taken` | reachable and non-faulting for an empty vector inserting one element; no waiver added, same correlation blocker |
| growth-size overflow | `0x4c90d7:fallthrough`, block `0x4c90d9` | fault rows added: the negative size sum is clamped to a zero allocation and the huge fill copy eventually writes out of mapped memory |
| null growth allocation with a nonempty copy | `0x4c9104:taken` | fault row added: the null destination is still advanced, so the copy later faults at `0x4c910c` or `0x4c913e` |
| growth destination wrap | `0x4c917c:taken` | fault row added: reaching the null guard needs `edx+n*12` to wrap, hence a huge fill count that faults before the tail copy can complete |
| compiler placement-new/count guards | `0x4c912c`, `0x4c924d`, `0x4c9294`, `0x4c9298`, `0x4c930a`, `0x4c930e`, `0x4c936a` taken directions | dead rows added with instruction-level proofs in `specs/coverage_waivers.tsv` |

The allocation evidence is not just static reading:

- Correct heap-backed nonempty spec plus `allocfail=1`, `probe-heap5-allocfail-120.json`: 89/120
  valid, 31 invalid, all original faults at `0x4c910c` (12) or `0x4c913e` (19). This is why
  `allocfail` is not in the final spec.
- Empty-vector-only spec plus `allocfail=@1`, `probe-emptyalloc-100.json`: 1500/1500 valid (the
  coverage search extended the requested cases), hitting `0x4c90b8`, `0x4c91cb`, the three empty-
  vector branch directions and both directions of `0x4c9134`. This proves the remaining coverage is
  real and that `0x4c9134:taken` must not be waived as an always-faulting path.
- The overflow probe (`probe-overflow.json`) reaches the huge fill loop and times out there; the
  oracle maps another 16 MB VirtualAlloc region immediately after the heap, so the eventual write
  fault is outside a practical instruction budget. The waiver reason states that evidence honestly.

## 4. Recommended substitution

The scratch copy also made the mechanical ledger rename `FUN_004c9060` ->
`VectorRec12_InsertN`. Recommended source substitution:

```cpp
GP4_IMPL(0x004c9060, VectorRec12_InsertN, "thiscall(ptr[0x10]:{4:ptr[0x90]:bytes@heap, 8:u32{=0x30000d48,0x30000d90}, 0xc:u32{=0x30000d90,0x30000dc0}}, rec[0x30000d30,0xc,0..2], i32[0..12], ptr[0x10]:bytes) -> void")
```

## 5. The remaining schema blocker

A complete input distribution needs to choose correlated vector states such as:

- empty: `First=Last=End=pos=0`, optionally with the one growth allocation forced/allowed to fail;
- nonempty: `First` a generated heap block, `Last`/`End` offsets of it, and `pos` inside
  `[First,Last]`.

Neither part is expressible now. `rel[...]` is limited to the `regs` convention and is explicitly
rejected for stack arguments; the new `vec` layout field models pointer+capacity/count scan vectors,
not the MSVC `_First/_Last/_End` triple; independent value sets cannot correlate `First==0` with
`pos==0`. A useful lane-A feature would be a small-vector/MSVC-vector layout field that allocates the
backing store and exports record positions for a stack argument, or a more general grouped-values
feature spanning inline fields and arguments.

## 6. Validation

Original-only final-spec probe, `probe-final-120.json`:

```text
120/120 valid, 0 invalid, fs_ok true
coverage with this PR's waivers: 48/50 blocks, 60/64 branch directions
missing only the empty-vector blocks/directions and 0x4c9134:taken
warnings: none; unvaried inputs: none
```

Full differential verification of the accepted reconstruction plus only the mechanical rename/spec
substitution, `verify-final-200.json`:

```text
overall pass
lint pass, build pass, shape pass tier A
emu pass: 200/200 cases, 0 invalid, fs_ok true, ni_checked 12
coverage 48/50 blocks (96%) and 60/64 branch directions (93.75%)
exempt block: 0x4c90d9
exempt branch directions: 0x4c90d7, 0x4c9104, 0x4c912c, 0x4c917c, 0x4c924d,
  0x4c9294, 0x4c9298, 0x4c930a, 0x4c930e, 0x4c936a
missing only 0x4c90b8, 0x4c91cb, 0x4c9096:taken, 0x4c90b6:fallthrough,
  0x4c9134:taken, 0x4c91c9:fallthrough
warnings: none
import models: 226 GetProcessHeap, 113 HeapAlloc, 113 HeapFree
```

Regression/evidence commands:

```text
PYTHONPATH=. ../opengrandprix4/.venv/Scripts/python.exe -m unittest tests.test_allocfail_waivers -v
Ran 9 tests in 0.242s
OK
```

Other artifacts under `build/scratch/004c9060/`: `asm.txt`, `asm-caller.txt`, `heap-floor.txt`,
`input-check.txt`, `verify-heap5-200-nowaivers.json`, `probe-heap5-allocfail-120.json`,
`probe-emptyalloc-100.json`, `probe-overflow.json` and `debug-machine-overflow.txt`.

## Next

1. Continue the strengthen queue: `0x00535d14` (fake-file seeds/checksum waiver), `0x00536096`
   (about 4 KB pool data), `0x005c7b30` (8 bytes at `0x00b477b0+8`).
2. Lane A schema request: correlated MSVC vector state, or grouped values spanning an inline object
   and stack arguments. Once that exists, replace the oracle-floor spelling and cover the empty
   vector plus `allocfail=@1` in the same distribution.
