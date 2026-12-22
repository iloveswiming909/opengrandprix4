# Lane C batch 13 (2026-12-22) - item 25 event-tree state for `0x004fb030`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-13`, merged through `origin/main` `18894e5d` (after #182).
Lane C scope only: `specs/layouts/eventtree_004f4ab0.json` and this note. No accepted source under `src/`
was edited, no lane A gate/schema file was changed, and no command touched the live ledger. Probing and the
differential try used scratch ledger homes under `build/scratch/` and the install's `GP4.exe` read-only.
Scratch files under `build/scratch/004fb030/` are evidence, not PR content.

## For the lead

1. Re-verify `0x004fb030` as a no-model batch after the exact `GP4_IMPL` substitution in section 4. The
   strengthened spec passes the full gates in scratch against current `origin/main`: lint pass, build pass,
   shape pass tier A (`globals_jaccard=1.0`), emu pass,
   **200/200 cases, 0 invalid, fs_ok, no warnings and no unvaried inputs**. The original
   strengthen warning was exactly `0x00a9ec60+160`; the layout now varies all 160 of those bytes.
2. No gate mismatch or real break was found in the accepted reconstruction under the strengthened input. The
   try reports `ni_checked=6`; because the emu gate passed, the modelled heap/import sequence and all
   compared memory effects matched on every case.
3. The three remaining branch directions are dead redundant null re-checks, not missing input states:
   `0x4fb051:taken`, `0x4fb0a8:taken` and `0x4fb0ff:taken`. Each reloaded owner field (`self+0x194`, `+0x18c`,
   `+0x190`) was already tested non-null before the destructor loop/call. The destructors receive the pointee
   or record pointer in `ecx`; they never receive `self` or the address of the owner field, so they cannot
   clear the reloaded owner field. A taken `je` after the reload is therefore unreachable on any input that
   validly reaches it. No waiver is requested: block coverage is already 16/16.
4. The substitution also marks every pointer inside the owned teardown tree `@heap`. Those pointers are
   directly or indirectly passed to `HeapFree`; before item 8's heap-owned input form they were merely scratch
   buffers that the heap model happened not to reject. The root object argument itself is deliberately not
   heap-owned because `0x004fb030` does not free `self`.
5. The event-tree layout is a bounded coherent subset, not a claim about every possible events file. Outer
   stage counts are drawn as 0..2 and the backing allocation has two records. Inside each reachable record the
   message count is 0..2 and the item-35 `nonzero_if` correlations make the two array pointers null exactly
   when that count is zero, matching the loader. The last two outer pairs have fixed zero counts and nullable
   backing pointers, covering both never-loaded null pairs and zero-count loaded pairs without generating the
   invalid positive-count/null-pair state.

## 1. What the unvaried 160 bytes are

The baseline accepted-spec probe still passes, but reports exactly the item-25 strengthening request:

```text
PROBE 0x004fb030: 20 valid / 20 cases run on the original
  coverage: blocks 16/16, branch directions 17/20
  missing directions: 0x4fb051:taken 0x4fb0a8:taken 0x4fb0ff:taken
  warning: unvaried data inputs: 160 bytes of game data read by the original were never varied (0x00a9ec60+160); the pass rests on their static values - state needs a layout, constant tables are fine
```

`0x004f4ab0` walks twenty count/pointer pairs at `0x00a9ec60..0x00a9ed03`. Its loop starts with the first
pair's pointer field at `0x00a9ec64`, advances eight bytes per pair, and stops when the pointer field reaches
`0x00a9ed04`; that is 20 pairs, 160 bytes inclusive. For each pair it:

- reads the stage count at pair `+0`;
- walks that many 0x10-byte stage records through the pointer at pair `+4`;
- frees the two dword-array pointers at record `+8` and `+0xc` when non-null;
- frees the stage-record array itself when non-null;
- zeroes the count and pointer pair.

The loader `0x004f4180` constructs the same shape. For an `EVENT_TREE_INDEX` it stores `NUMBER_OF_STAGES`
in `[index*8 + 0x00a9ec60]` and allocates `count << 4` bytes into `[index*8 + 0x00a9ec64]` (or one 0x10-byte
record for a zero-count file). Each stage record is:

| offset | loader evidence |
|---:|---|
| `+0` | `NUMBER_OF_STAGE_MESSAGES` |
| `+4` | the resolved `STAGE_SCRIPT` index, or `-1` for `NO_SCRIPT` |
| `+8` | a heap dword array of event-type indexes, size `count*4` |
| `+0xc` | a second heap dword array of per-message values, size `count*4` |

For a positive message count the loader allocates both arrays; for zero it writes both pointers as zero. The
arrays' contents do not matter to this teardown function, which only frees the pointers, so the generated
bytes model already-initialised event data without inventing additional event semantics.

## 2. Layout and correlation design

`specs/layouts/eventtree_004f4ab0.json` declares all 20 pairs as global input state:

- the first 18 pairs draw count 0, 1 or 2 and always have a heap-owned backing allocation of two 0x10-byte
  records, large enough for the drawn count;
- each record draws message count 0, 1 or 2, script id `-1/0/1/2`, and two initially non-null
  heap-owned 8-byte arrays;
- the last two pairs have fixed zero counts and nullable backing pointers, so both image-like absent entries
  and valid zero-count entries occur;
- all heap pointers use the item-8 `@heap` ownership form, including the nested array pointers.

The exact null correlation cannot be expressed inside one layout field, so the spec adds 40 item-35 `corr=`
rules, two per pair. In the first pair, for example:

```text
0xa9ec64*+0x8#2/0x10:nonzero_if[0xa9ec64*+0#2/0x10,4]
0xa9ec64*+0xc#2/0x10:nonzero_if[0xa9ec64*+0#2/0x10,4]
```

The path roots at the pair's backing pointer field, dereferences it, and repeats over the two stage records.
The targets are the record array pointers at `+8/+0xc`; the source is the record message count at `+0`.
`nonzero_if` writes zero only when the count is zero, so positive-count records keep their generated non-null
arrays and zero-count records exactly match the loader's null arrays. Null backing pointers skip the rule for
that pair.

The fixed two-record backing allocation is deliberately larger than needed for outer count 0 or 1. That is
coherent heap state: `HeapFree` does not expose the allocation size, unused records are not read, and real
heap allocations need not be exactly trimmed. The same applies to the fixed 8-byte array backing allocation
for a one-message record.

Generation sanity over 120 seeds (`build/scratch/004fb030/generated-sanity.txt`) found both null and non-null
pairs, zero and positive outer counts, and zero and positive message counts, with no count/pointer coherence
errors:

```text
seen {'null_pairs': 66, 'nonnull_pairs': 2334, 'zero_counts': 941, 'positive_counts': 1393, 'zero_message_records': 1533, 'positive_message_records': 3135}
errors 0 []
```

## 3. Validation

Original-only probe of the final spec, `build/scratch/004fb030/probe200-corr.txt`:

```text
PROBE 0x004fb030: 200 valid / 200 cases run on the original
  coverage: blocks 16/16, branch directions 17/20
  missing directions: 0x4fb051:taken 0x4fb0a8:taken 0x4fb0ff:taken
```

Full differential try of the accepted reconstruction with only the substitution below,
`build/scratch/004fb030/try-corr.json`:

```text
overall pass
lint pass, build pass
shape pass tier A, globals_jaccard=1.0
emu pass: 200/200 cases, 0 invalid, fs_ok true, ni_checked=6
coverage: 16/16 blocks, 17/20 branch directions
missing branch directions: 0x4fb051:taken, 0x4fb0a8:taken, 0x4fb0ff:taken (dead re-checks, lead note 3)
warnings: none
unvaried inputs: none
```

Regression tests:

```text
PYTHONPATH="tests;." ../opengrandprix4/.venv/Scripts/python.exe -m unittest tests.test_input_layouts tests.test_struct_fill -v
Ran 26 tests in 6.461s
OK
```

## 4. Exact recommended substitution

Apply this one-line substitution to the accepted source (if the mechanical rename batch has already run, the
function-symbol rename is orthogonal; the spec string is the important part):

```cpp
GP4_IMPL(0x004fb030, FUN_004fb030, "thiscall(ptr[0x1a0]:{0x16c:i32[-1..2], 0x170:i32[-1..2], 0x18c:nptr[0x50]:{0*2/0x28:i32[-1..6], 0x14*2/0x28:ptr[0x40]:bytes@heap, 0x1c*2/0x28:nptr[0x40]:bytes@heap, 0x20*2/0x28:nptr[0x40]:{0*6/4:nptr[0x40]:bytes@heap}@heap, 0x24*2/0x28:nptr[0x40]:bytes@heap}@heap, 0x190:nptr[0x50]:{0*2/0x28:i32[-1..6], 0x14*2/0x28:ptr[0x40]:bytes@heap, 0x1c*2/0x28:nptr[0x40]:bytes@heap, 0x20*2/0x28:nptr[0x40]:{0*6/4:nptr[0x40]:bytes@heap}@heap, 0x24*2/0x28:nptr[0x40]:bytes@heap}@heap, 0x194:nptr[0x48]:{0x4:nptr[0x10]:bytes@heap, 0x8:nptr[0x10]:bytes@heap, 0x24:i32[0..3], 0x28:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes@heap, 0x30*4/0x38:nptr[0x10]:bytes@heap}@heap, 0x2c:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes@heap, 0x30*4/0x38:nptr[0x10]:bytes@heap}@heap, 0x30:i32[0..3], 0x34:i32[0..3], 0x38:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes@heap, 0x44:nptr[0x10]:bytes@heap, 0x48:nptr[0x10]:bytes@heap, 0x4c:nptr[0x10]:bytes@heap, 0x6c:nptr[0x10]:bytes@heap, 0x94:nptr[0x10]:bytes@heap, 0x98:nptr[0x10]:bytes@heap, 0x9c:nptr[0x10]:bytes@heap}@heap}@heap, 0x3c:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes@heap, 0x44:nptr[0x10]:bytes@heap, 0x48:nptr[0x10]:bytes@heap, 0x4c:nptr[0x10]:bytes@heap, 0x6c:nptr[0x10]:bytes@heap, 0x94:nptr[0x10]:bytes@heap, 0x98:nptr[0x10]:bytes@heap, 0x9c:nptr[0x10]:bytes@heap}@heap}@heap}@heap}) -> void; globals=layout=eventtree_004f4ab0; corr={0xa9ec64*+0x8#2/0x10:nonzero_if[0xa9ec64*+0#2/0x10,4],0xa9ec64*+0xc#2/0x10:nonzero_if[0xa9ec64*+0#2/0x10,4],0xa9ec6c*+0x8#2/0x10:nonzero_if[0xa9ec6c*+0#2/0x10,4],0xa9ec6c*+0xc#2/0x10:nonzero_if[0xa9ec6c*+0#2/0x10,4],0xa9ec74*+0x8#2/0x10:nonzero_if[0xa9ec74*+0#2/0x10,4],0xa9ec74*+0xc#2/0x10:nonzero_if[0xa9ec74*+0#2/0x10,4],0xa9ec7c*+0x8#2/0x10:nonzero_if[0xa9ec7c*+0#2/0x10,4],0xa9ec7c*+0xc#2/0x10:nonzero_if[0xa9ec7c*+0#2/0x10,4],0xa9ec84*+0x8#2/0x10:nonzero_if[0xa9ec84*+0#2/0x10,4],0xa9ec84*+0xc#2/0x10:nonzero_if[0xa9ec84*+0#2/0x10,4],0xa9ec8c*+0x8#2/0x10:nonzero_if[0xa9ec8c*+0#2/0x10,4],0xa9ec8c*+0xc#2/0x10:nonzero_if[0xa9ec8c*+0#2/0x10,4],0xa9ec94*+0x8#2/0x10:nonzero_if[0xa9ec94*+0#2/0x10,4],0xa9ec94*+0xc#2/0x10:nonzero_if[0xa9ec94*+0#2/0x10,4],0xa9ec9c*+0x8#2/0x10:nonzero_if[0xa9ec9c*+0#2/0x10,4],0xa9ec9c*+0xc#2/0x10:nonzero_if[0xa9ec9c*+0#2/0x10,4],0xa9eca4*+0x8#2/0x10:nonzero_if[0xa9eca4*+0#2/0x10,4],0xa9eca4*+0xc#2/0x10:nonzero_if[0xa9eca4*+0#2/0x10,4],0xa9ecac*+0x8#2/0x10:nonzero_if[0xa9ecac*+0#2/0x10,4],0xa9ecac*+0xc#2/0x10:nonzero_if[0xa9ecac*+0#2/0x10,4],0xa9ecb4*+0x8#2/0x10:nonzero_if[0xa9ecb4*+0#2/0x10,4],0xa9ecb4*+0xc#2/0x10:nonzero_if[0xa9ecb4*+0#2/0x10,4],0xa9ecbc*+0x8#2/0x10:nonzero_if[0xa9ecbc*+0#2/0x10,4],0xa9ecbc*+0xc#2/0x10:nonzero_if[0xa9ecbc*+0#2/0x10,4],0xa9ecc4*+0x8#2/0x10:nonzero_if[0xa9ecc4*+0#2/0x10,4],0xa9ecc4*+0xc#2/0x10:nonzero_if[0xa9ecc4*+0#2/0x10,4],0xa9eccc*+0x8#2/0x10:nonzero_if[0xa9eccc*+0#2/0x10,4],0xa9eccc*+0xc#2/0x10:nonzero_if[0xa9eccc*+0#2/0x10,4],0xa9ecd4*+0x8#2/0x10:nonzero_if[0xa9ecd4*+0#2/0x10,4],0xa9ecd4*+0xc#2/0x10:nonzero_if[0xa9ecd4*+0#2/0x10,4],0xa9ecdc*+0x8#2/0x10:nonzero_if[0xa9ecdc*+0#2/0x10,4],0xa9ecdc*+0xc#2/0x10:nonzero_if[0xa9ecdc*+0#2/0x10,4],0xa9ece4*+0x8#2/0x10:nonzero_if[0xa9ece4*+0#2/0x10,4],0xa9ece4*+0xc#2/0x10:nonzero_if[0xa9ece4*+0#2/0x10,4],0xa9ecec*+0x8#2/0x10:nonzero_if[0xa9ecec*+0#2/0x10,4],0xa9ecec*+0xc#2/0x10:nonzero_if[0xa9ecec*+0#2/0x10,4],0xa9ecf4*+0x8#2/0x10:nonzero_if[0xa9ecf4*+0#2/0x10,4],0xa9ecf4*+0xc#2/0x10:nonzero_if[0xa9ecf4*+0#2/0x10,4],0xa9ecfc*+0x8#2/0x10:nonzero_if[0xa9ecfc*+0#2/0x10,4],0xa9ecfc*+0xc#2/0x10:nonzero_if[0xa9ecfc*+0#2/0x10,4]}")
```

## Next item-25 rows

The remaining strengthen rows have different root causes and should stay separate:

- `0x0048aa70`: `0x009edc60+4`, likely constant/CRT floating-point state pending the write scan;
- `0x005bc080`: mostly CRT format/ctype constants plus runtime voice-volume and stream state;
- `0x005c1f20`, `0x004d4dc0`, the `0x00487750/0x004877e0/0x0048b1f0` dispatch/list set, and `0x004a1e40`.
