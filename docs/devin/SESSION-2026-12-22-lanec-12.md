# Lane C batch 12 (2026-12-22) - item 25 non-empty dirty-link list for `0x00503c50`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-12`, merged through `origin/main` `3f4e4d80` (after #177).
Lane C scope only: two files in `specs/layouts/` and this note. No accepted source under `src/` was edited,
no lane A gate/schema file was changed, and no command touched the live ledger. Probing and the differential
try used the scratch ledger home `build/scratch/verifyhome` and the install's `GP4.exe` read-only. Scratch
candidates and JSON under `build/scratch/00503c50/` are evidence, not PR content.

## For the lead

1. The item-25 non-empty `0x5b7920` list blocker is closed. The exact spec is:

   ```text
   cdecl() -> void; globals=layout=renderprops_00503c50; gfields={0x00b2dd0c:nptr[0x2794]:layout=renderhost_00503c50,0x00b471c4:ptr[0x1010]:zero,0x007ab4b4:u32{=0,1,2,3,4}}
   ```

2. More importantly, the existing lane B candidate in the main checkout's
   `build/scratch/00503c50/cand.cpp` is a real pass once only its old empty-list `GP4_IMPL` spec is replaced
   by the spec above. The exact replacement source is in section 4. On current `origin/main` the scratch
   differential try passes all gates: lint pass, build pass, shape pass tier A (`globals_jaccard=1.0`), emu
   pass, **200/200 valid, 0 invalid, 26/27 blocks, 30/34 branch directions, ni_checked=9, fs_ok, no warnings
   and no unvaried inputs** (`code_sha 2d9d01fd397410d2`). Please re-verify and accept that source as a
   no-model batch; do not treat this as only a layout suggestion.
3. The remaining coverage holes are not reachable by a valid initialised input:
   - `0x503ce4:taken` / block `0x503d0e` require a zero collected link ID. That path zeroes `eax` and the
     common handler immediately dereferences `[eax]`, so it is the invalid/null-input path, not a missing
     valid case.
   - `0x503cea:taken` requires the first record of the runtime-initialised first table to be zero. The
     initialiser writes it nonzero; modelling an uninitialised table just to take this defensive branch would
     contradict the input-state evidence.
   - `0x503cff:taken` requires a matched table record whose first dword is zero, but a zero first dword is
     the scan terminator and is never compared as a match.
   - `0x503d04:fallthrough` requires the matched record pointer to be `-1`; a successful scan leaves `eax`
     pointing into one of the eight `.data` tables.

   Thus 26/27 blocks and 30/34 branch directions are the valid post-initialisation maximum for this spec.
4. The gp4-decomp import table has the name `MenuBridge_RefreshScreenControlsFromVars` for this address.
   Lane C did not apply a ledger rename.

## 1. Where the non-empty list comes from

`0x00503c50` calls `0x005b4d20`; when `DAT_00b2dd0c` is non-null that tail-calls `0x005b7920` with the
renderer host object. `0x005b4780` allocates this object as **0x2794** bytes. `0x005b7920` zeroes the
0x2000-byte dirty-link dword buffer at host `+0x694`, then uses the collector pointer at host `+0x26cc` and
returns `host+0x694`.

The collector chain used by the new layout is:

- collector `+0xc` -> member object;
- member `+0xc` -> first node, node `+8` -> next node;
- node kind at `+0x10` in `0xe/0xf/0x10/0x13/0x14/0x1d`, the kinds for which collector `0x005d0910` appends
  one or two dword IDs;
- the emitted fields `+0x18/+0x50/+0x64/+0x74` are drawn only from `0xa4`, `0x74` and unmatched sentinel
  `0x9999`.

`specs/layouts/renderhost_00503c50.json` makes the collector and each node pointer nullable, so the same
spec still generates the null/empty-list states as well as one-node and two-node non-empty lists. Repeated
IDs exercise the deduplication scan.

## 2. Why the property-table layout is large

The static image is mostly zero in the scanned table region, so pinning bytes or varying a few small records
is not the real input shape. `0x00503c50` scans eight triple-word tables at fixed bases, comparing each
collected ID with the first dword of each 0xc-byte record and stopping at a zero first dword.

The first table is runtime-initialised by leaf function `0x005019c0`, and the third by leaf function
`0x00502e10`. Executing those two leaf initialisers on the read-only image gives the scan-visible ID state:

| table | nonzero IDs before terminator | evidence |
|---|---:|---|
| `0x66a6b0` | 201 | `0x005019c0`; ID `0xa4` is record 196 at `0x66afe0`; terminator at `0x66b01c` |
| `0x66b188` | 24 | image bytes |
| `0x66b2f0` | 5 | `0x00502e10` appends the `0x1a6/0x1a7/0x1a8` records over the image terminator |
| `0x66b338` | 17 | image bytes |
| `0x66b410` | 10 | image bytes |
| `0x66b498` | 13 | image bytes |
| `0x66b540` | 59 | image bytes; record 47 is ID `0x74` at `0x66b774` |
| `0x66b810` | 8 | image bytes |

`specs/layouts/renderprops_00503c50.json` declares exactly those scan-visible ID dwords, including the zero
terminators. It is intentionally not a full renderer-property layout: most record payloads are never read by
the generated IDs.

The three generated IDs are chosen to isolate the three scan outcomes:

- `0xa4` matches record 196 of the first table and takes the special `0x005b4b30` path;
- `0x74` matches record 47 of the seventh table and takes the ordinary `0x00503f70` path. That record's
  value pointer at `0x66b778` is zero in the image and has no direct writer in the ledger scan, so
  `0x00503f70` returns before requiring unrelated renderer state;
- `0x9999` matches no ID and exercises table exhaustion across all eight tables.

For the `0xa4` path, `0x007ab4b4` is varied over `0..4`, covering both sides of the `max(value-2,0)` clamp.
`0x00b471c4` is a zeroed 0x1010-byte object-table allocation. That size and initial state are direct:
`0x005b5bc0` allocates 0x1010 bytes, and constructor `0x005bcc20` zeroes the four header dwords plus the
`0x400` dword entries. The lookup of channel `0xa4` therefore misses cleanly instead of dereferencing
unmodelled channel objects.

## 3. Original-only probe

Skeleton spec carrier: `build/scratch/00503c50/cand.cpp`; result:
`build/scratch/00503c50/probe-final.json`.

```text
lint pass, build pass
emu probe: 200/200 valid, 0 invalid, ni_checked=9, fs_ok
coverage: 26/27 blocks, 30/34 branch directions
missing block: 0x503d0e
missing branch directions: 0x503ce4:taken, 0x503cea:taken, 0x503cff:taken, 0x503d04:fallthrough
warnings: none
unvaried inputs: none
```

Both deduplication directions, table hit/exhaustion, the ordinary record call, the special `0xa4` call and
both `0x007ab4b4` clamp directions are present in the coverage bitmap.

## 4. Exact replacement source for the lead

This is the existing lane B candidate with only the `GP4_IMPL` spec replaced. Copy it to the lead scratch
candidate and re-verify/accept as the no-model batch.

```cpp
#include <gp4/gp4.h>

#pragma pack(push, 1)
// 12-byte table entry whose first dword is the id; each table ends with id 0.
struct Entry_00503c50 { uint32_t Id00; uint32_t Unknown04; uint32_t Unknown08; };
#pragma pack(pop)

#define DAT_007ab4b4 GP4_GLOBAL(int32_t, 0x007ab4b4)

static void runEntry(Entry_00503c50* entry) {
    if (entry->Id00 == 0xa4) {
        int32_t v = DAT_007ab4b4 - 2;
        if (v < 0) {
            v = 0;
        }
        gp4::Regs r{};
        r.eax = (uint32_t)v;
        const uint32_t args[2] = {0xa4, (uint32_t)v};
        gp4::call_regs_cdecl(0x005b4b30, r, args);
    } else {
        gp4::stdcall_<0x00503f70, int>(entry);
    }
}

// For every distinct id in the list returned by 0x005b4d20, finds the first table (of eight) holding an entry with that
// id and runs it: id 0xa4 goes to 0x005b4b30, anything else to 0x00503f70.
// FUNCTION: GP4 0x00503c50
void __cdecl FUN_00503c50() {
    struct {
        Entry_00503c50* tables[8];
        uint32_t ids[0x61];
    } f;
    const uint32_t* list = gp4::cdecl_<0x005b4d20, const uint32_t*>();
    if (list == nullptr) {
        return;
    }
    int count = 0;
    uint32_t id = list[0];
    while (id != 0) {
        int j = 0;
        for (; j < count; j++) {
            if (f.ids[j] == id) {
                break;
            }
        }
        if (j >= count) {
            f.ids[count] = id;
            count++;
        }
        id = list[1];
        list++;
    }
    f.tables[0] = &GP4_GLOBAL(Entry_00503c50, 0x0066a6b0);
    f.tables[1] = &GP4_GLOBAL(Entry_00503c50, 0x0066b188);
    f.tables[2] = &GP4_GLOBAL(Entry_00503c50, 0x0066b2f0);
    f.tables[3] = &GP4_GLOBAL(Entry_00503c50, 0x0066b338);
    f.tables[4] = &GP4_GLOBAL(Entry_00503c50, 0x0066b410);
    f.tables[5] = &GP4_GLOBAL(Entry_00503c50, 0x0066b498);
    f.tables[6] = &GP4_GLOBAL(Entry_00503c50, 0x0066b540);
    f.tables[7] = &GP4_GLOBAL(Entry_00503c50, 0x0066b810);
    for (int k = 0; k < count; k++) {
        for (int t = 0; t < 8; t++) {
            Entry_00503c50* e = f.tables[t];
            if (f.ids[k] == 0) {
                e = nullptr;
                runEntry(e);
                break;
            }
            bool hit = false;
            for (uint32_t v = e->Id00; v != 0; v = e->Id00) {
                if (f.ids[k] == v) {
                    hit = (e->Id00 != 0 && e != (Entry_00503c50*)-1);
                    break;
                }
                e++;
            }
            if (hit) {
                runEntry(e);
                break;
            }
        }
    }
}
GP4_IMPL(0x00503c50, FUN_00503c50, "cdecl() -> void; globals=layout=renderprops_00503c50; gfields={0x00b2dd0c:nptr[0x2794]:layout=renderhost_00503c50,0x00b471c4:ptr[0x1010]:zero,0x007ab4b4:u32{=0,1,2,3,4}}")
```

Full differential validation (`build/scratch/00503c50/try-existing.json`):

```text
overall pass
lint pass, build pass
shape pass tier A, globals_jaccard=1.0, no missing/extra callees/imports/globals
emu pass: 200/200 valid, 0 invalid, ni_checked=9, fs_ok
coverage: 26/27 blocks, 30/34 branch directions
warnings: none
unvaried inputs: none
code_sha 2d9d01fd397410d2
```

## 5. Repository validation

```text
python -m json.tool specs/layouts/renderhost_00503c50.json    PASS
python -m json.tool specs/layouts/renderprops_00503c50.json   PASS
PYTHONPATH='tests;.' python -m unittest tests.test_input_layouts tests.test_vec_layout
    Ran 28 tests: OK
```

## Next

1. Finish item 25's strengthen rows (`0x0048aa70`, `0x005bc080`, `0x004fb030`, `0x005c1f20`,
   `0x004d4dc0`, the `0x00487750/0x004877e0/0x0048b1f0` record-list row, `0x004a1e40`) as separate batches.
2. Item 19a's `Class_005f04b8` layouts are the next concrete object-layout batch after that.
3. Item 44 should be done before FILE-format layouts for items 28/39 and `0x0054c2a3`.
