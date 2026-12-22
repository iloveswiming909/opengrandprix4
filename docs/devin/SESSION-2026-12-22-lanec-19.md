# Lane C batch 19 (2026-12-22) - item 25 scene-graph record-list set

Worktree `ogp4-devinc`, branch `devin/lanec-item25-19`, based on `origin/main` `1b7ef1c3` (after #193).
Lane C scope only: `specs/layouts/scenegraph_00487750.json`, `specs/layouts/sceneparents_0048b1f0.json`
and this note. No accepted source under `src/` was edited, no lane A gate/schema file was changed, and no
command wrote the live ledger. Probing and the differential tries used scratch ledger home
`build/scratch/verifyhome19` (a SQLite backup copied read-only from the live ledger, plus copied analysis
inputs) and the install's `GP4.exe` read-only. Scratch candidates, scans and JSON under
`build/scratch/00487750/`, `004877e0/` and `0048b1f0/` are evidence, not PR content.

## For the lead

1. The item-25 strengthen row for the `0x00487750/0x004877e0/0x0048b1f0` record-list set is closed. The
   exact strengthened `GP4_IMPL` lines are:

   ```cpp
   GP4_IMPL(0x00487750, SceneGraph_UpdateMatrices, "regs(ecx:ptr[0x5000]:layout=scenegraph_00487750, edx:u32, arg0:i32{=1,7,8,9,24,0x19}) -> (edx); pop=4")
   GP4_IMPL(0x004877e0, SceneGraph_UpdateDirtyMatrices, "regs(ecx:ptr[0x5000]:layout=scenegraph_00487750, edx:u32) -> (edx)")
   GP4_IMPL(0x0048b1f0, SceneNode_Reset, "thiscall(ptr[0x5000]:layout=scenegraph_00487750, i32[0..24]) -> void; globals=layout=sceneparents_0048b1f0; maxinsn=3000")
   ```

   Copy the exact replacement sources in section 5 and re-verify/accept them as the no-model batch. Only the
   `GP4_IMPL` lines differ from the accepted sources.
2. All three unchanged reconstruction bodies pass the stronger input domains. Every try is lint pass, build
   pass, shape pass tier A (`globals_jaccard=1.0`) and emu pass with **200/200 valid, 0 invalid, fs_ok, no
   warnings and no unvaried inputs**. Coverage is full for all three functions: **7/7 blocks and 6/6 branch
   directions** for `0x00487750` (`code_sha 515b958f2109091b`), **8/8 blocks and 8/8 branch directions** for
   `0x004877e0` (`code_sha 79b485a2f68d7b05`), and **1/1 block** for branchless `0x0048b1f0`
   (`code_sha 49bc6e141e54a08b`).
3. No real break was exposed.
4. The branch adds two layouts. `scenegraph_00487750.json` owns the coherent object forest;
   `sceneparents_0048b1f0.json` owns the global compact parent column read by `SceneNode_Reset`.
5. One evidence subtlety is deliberate and should be kept with the substitution: the deep image table is used
   as evidence for the generic forest shape and recursive input domain, while the writable parent column is
   fixed to the constructor-written flat state because that is the only runtime state a write scan supports.
   See section 2; these are separate input facts, not a claim that the constructor leaves the deep image tree
   in the compact table.

## 1. Baseline gap

The old `0x00487750` spec modelled only four records even though the scene object contains 25 records of
`0x2a0` bytes. The old `0x004877e0` spec repeated independent parent/child/sibling choices across 25 records;
those bytes were not one coherent forest. Both baseline probes happened to be valid and full-coverage, but the
passes did not represent the shared record list the functions actually operate on.

The hard item-25 row was `0x0048b1f0`. Its baseline probe (`build/scratch/0048b1f0/probe-base.json`) was:

```text
200/200 valid, 0 invalid
coverage: 1/1 block, no branches
warning: unvaried data inputs: 12 bytes of game data read by the original were never varied
  (0x006448c0+4, 0x006448cc+4, 0x006448d8+4)
```

Those are the parent-column dwords of table rows 0, 1 and 2. The old index domain `[0..2]` never reached the
rest of the 25-row table either.

## 2. Scene-table evidence

`CarModel_Ctor` (`0x00485c50`) proves the record layout and the compact-table column order. Its loop at
`0x004863e8..0x00486400` reads each row through a pointer advanced by 0xc bytes and stores the three dwords
into each 0x2a0-byte object record:

```asm
004863e8  mov ecx, dword ptr [edx - 4]   ; table row +0 -> object +0x168 (parent)
004863f1  mov eax, dword ptr [edx]       ; table row +4 -> object +0x170 (next sibling)
004863f9  mov ecx, dword ptr [edx + 4]   ; table row +8 -> object +0x16c (first child)
```

The image table at `0x006448c0` is 25 triples. Treating them as `(parent,next-sibling,first-child)` gives a
coherent acyclic tree rooted at record 0 (`build/scratch/00487750/forest-check.txt`). The root-child chain is
`1,2,3,4,5,6,7,12,17,19`; nested groups include `7 -> 8,21,23`, `8 -> 9,10`, `10 -> 11`, `12 -> 13`,
`13 -> 14,15`, `15 -> 16`, `17 -> 18`, `19 -> 20`, `21 -> 22` and `23 -> 24`. This is direct evidence that
the scene operations are written for a real parent/child/sibling forest, not merely for independent small
arrays; it is also what exercises the recursive child walk in `0x00487750`.

The same constructor also rewrites the compact table before that copy loop. A scan of exact dword references
across `0x006448c0..0x006449eb` (`build/scratch/0048b1f0/table-write-scan.txt`, with instruction context in
`table-xrefs.txt`) finds writes only in `0x00485c50`:

```asm
00485fa7  mov dword ptr [0x6448c0], edi      ; row 0 parent = 25 (edi is 0x19)
00485fca  mov dword ptr [eax + 0x6448c0], ebx ; rows 1..24 parent = 0 (ebx is 0)
```

No backup copy of the image's deeper row sequence exists elsewhere in the executable. Therefore the deep
image tree is not claimed here as the post-constructor compact-table state. The parent column read by
`SceneNode_Reset` is instead fixed to the constructor-written runtime state: row 0 is 25 and rows 1..24 are
0. That is the state modelled by `sceneparents_0048b1f0.json`.

The object forest and the reset table are separate inputs. For the object forest, the layout uses the coherent
deep image tree as structural evidence, then applies one evidenced runtime transition: `0x00489620` can
temporarily detach the hard-coded group `8,9,11,10` through `SceneNode_Reparent(...,0x19)`. Node 11 is modelled
in that detached state (parent/next 25, child 25), with node 10's child cleared exactly as
`SceneNode_Reparent` leaves it. This keeps the deep recursive tree while also covering a childless root in
`0x004877e0`. Independent random links are not a valid input family: they can cycle or make the sibling scan
unbounded.

## 3. Strengthened input shape

`scenegraph_00487750.json`:

- 0x5000 bytes with unlisted bytes varying as input;
- 25 fixed coherent link triples at `+0x168/+0x16c/+0x170` in every 0x2a0-byte record, as described above;
- node 11 detached as a childless root;
- dirty byte `+0x4a07` drawn as 0 or 1, biased set.

`sceneparents_0048b1f0.json`:

- declares all 25 parent dwords, stride 0xc;
- row 0 fixed to 25, rows 1..24 fixed to 0, matching the only evidenced writer.

For `0x00487750`, the entry index values are valid positions in that forest: 1 (the root child chain),
7 and 8 (nested child chain starts), 9 (a deeper child), 24 (a leaf) and 0x19 (the empty walk). Root record 0
is deliberately absent because `0x004877e0`, not the recursive child walker, is the function that rebuilds a
root's own matrix. For `0x0048b1f0`, the index domain is the whole record range `[0..24]`, so every row of the
parent table is exercised.

## 4. Validation

Original-only probes (`probe-fresh.json` in each scratch directory, scratch ledger `verifyhome19`):

```text
0x00487750: 200/200 valid, 0 invalid, ni_checked=6, fs_ok
            coverage 7/7 blocks, 6/6 branch directions; warnings none; unvaried inputs none
0x004877e0: 200/200 valid, 0 invalid, ni_checked=6, fs_ok
            coverage 8/8 blocks, 8/8 branch directions; warnings none; unvaried inputs none
0x0048b1f0: 200/200 valid, 0 invalid, ni_checked=6, fs_ok
            coverage 1/1 block, no branches; warnings none; unvaried inputs none
```

Differential tries of the unchanged reconstruction bodies under the strengthened specs (`try-fresh.json`):

```text
0x00487750: lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
            emu pass 200/200, 0 invalid, ni_checked=6, fs_ok
            warnings none; unvaried inputs none; coverage 7/7 blocks, 6/6 branch directions
0x004877e0: lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
            emu pass 200/200, 0 invalid, ni_checked=6, fs_ok
            warnings none; unvaried inputs none; coverage 8/8 blocks, 8/8 branch directions
0x0048b1f0: lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
            emu pass 200/200, 0 invalid, ni_checked=6, fs_ok
            warnings none; unvaried inputs none; coverage 1/1 block
```

Repository regression (`build/scratch/00487750/unittests.txt`):

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_struct_fill -v
26 tests, OK
```

## 5. Exact replacement sources for the lead

### `src/gp4/c/0048/00487750.cpp`

```cpp
#include <gp4/gp4.h>

// Walks a 0x19-terminated tree of 0x2a0-byte nodes (children at +0x16c, siblings at +0x170): each node's
// 0x40-byte world matrix at +0x374 is its local matrix (+0x2d8, +0x334 as the pair) combined through the
// D3DX thunk 0x0055c3ee, then combined again with its parent's matrix. Callers read the edx the walk leaves
// (the last node's +0x2d8 address, as the thunk keeps edx), so everything goes through call_regs.
// FUNCTION: GP4 0x00487750
void __cdecl SceneGraph_UpdateMatrices(gp4::Regs* r, int index) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    gp4::Regs c = *r;
    while (index != 0x19) {
        uint8_t* node = self + index * 0x2a0;
        uint8_t* world = node + 0x374;
        c.edx = (uint32_t)(uintptr_t)(node + 0x2d8);
        const uint32_t first[3] = {(uint32_t)(uintptr_t)world, (uint32_t)(uintptr_t)(node + 0x2d8), (uint32_t)(uintptr_t)(node + 0x334)};
        gp4::call_regs_stdcall(0x0055c3ee, c, first);
        const int parent = *reinterpret_cast<int32_t*>(node + 0x168);
        const uint32_t second[3] = {(uint32_t)(uintptr_t)world, (uint32_t)(uintptr_t)world, (uint32_t)(uintptr_t)(self + parent * 0x2a0 + 0x374)};
        gp4::call_regs_stdcall(0x0055c3ee, c, second);
        const int child = *reinterpret_cast<int32_t*>(node + 0x16c);
        if (child != 0x19) {
            c.ecx = r->ecx;
            const uint32_t sub[1] = {(uint32_t)child};
            gp4::call_regs_stdcall(0x00487750, c, sub);
        }
        index = *reinterpret_cast<int32_t*>(node + 0x170);
    }
    r->edx = c.edx;
}
GP4_IMPL(0x00487750, SceneGraph_UpdateMatrices, "regs(ecx:ptr[0x5000]:layout=scenegraph_00487750, edx:u32, arg0:i32{=1,7,8,9,24,0x19}) -> (edx); pop=4")
```

### `src/gp4/c/0048/004877e0.cpp`

```cpp
#include <gp4/gp4.h>

// When the dirty byte at +0x4a07 is set, rebuilds the matrices of the 0x19 nodes (0x2a0 bytes each) whose
// parent index (+0x168) is 0x19, i.e. the roots: copies the 0x40-byte matrix at +0x374 to +0x3b4, combines
// the pair at +0x2d8/+0x334 into it through the D3DX thunk, and updates the root's children. Clears the flag.
// Callers read edx, which the thunk and the child walk leave as they got it, so calls go through call_regs.
// FUNCTION: GP4 0x004877e0
void __cdecl SceneGraph_UpdateDirtyMatrices(gp4::Regs* r) {
    uint8_t* base = reinterpret_cast<uint8_t*>(r->ecx);
    if (base[0x4a07] == 0) {
        return;
    }
    gp4::Regs c = *r;
    uint8_t* p = base + 0x3b4;
    for (int n = 0x19; n != 0; --n) {
        if (*reinterpret_cast<int32_t*>(p - 0x24c) == 0x19) {
            uint32_t* src = reinterpret_cast<uint32_t*>(p - 0x40);
            uint32_t* dst = reinterpret_cast<uint32_t*>(p);
            for (int k = 0; k < 0x10; ++k) {
                dst[k] = src[k];
            }
            c.edx = (uint32_t)(uintptr_t)(p - 0xdc);
            const uint32_t args[3] = {(uint32_t)(uintptr_t)(p - 0x40), (uint32_t)(uintptr_t)(p - 0xdc), (uint32_t)(uintptr_t)(p - 0x80)};
            gp4::call_regs_stdcall(0x0055c3ee, c, args);
            const int child = *reinterpret_cast<int32_t*>(p - 0x248);
            if (child != 0x19) {
                c.ecx = r->ecx;
                const uint32_t sub[1] = {(uint32_t)child};
                gp4::call_regs_stdcall(0x00487750, c, sub);
            }
        }
        p += 0x2a0;
    }
    base[0x4a07] = 0;
    r->edx = c.edx;
}
GP4_IMPL(0x004877e0, SceneGraph_UpdateDirtyMatrices, "regs(ecx:ptr[0x5000]:layout=scenegraph_00487750, edx:u32) -> (edx)")
```

### `src/gp4/c/0048/0048b1f0.cpp`

```cpp
#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0048b1f0_Rec {  // 0x2a0 bytes
    uint8_t Unknown000[0x174];
    uint8_t Flag174;
    uint8_t Unknown175[0x190 - 0x175];
    uint8_t Flag190;
    uint8_t Unknown191[0x334 - 0x191];
    uint32_t Block334[16];  // extends past the 0x2a0 stride: the block belongs to the following slots
};

struct Unknown_0048b1f0 {
    uint8_t Unknown00[0x4368];
    uint32_t Source4368[16];  // 0x40-byte blocks indexed by the record number
};
#pragma pack(pop)

// Resets record `index`: re-parents it through 0x00487650 (parent from the table at 0x006448c0), flags it
// and copies its 0x40-byte source block into the record at +0x334; sets the dirty flag at +0x4a07.
// FUNCTION: GP4 0x0048b1f0
void __fastcall SceneNode_Reset(Unknown_0048b1f0* self, void* /*edx*/, int index) {
    gp4::thiscall_<0x00487650, void>(self, index, (int)GP4_ARRAY(uint32_t, 0x006448c0)[index * 3]);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    Unknown_0048b1f0_Rec* rec = reinterpret_cast<Unknown_0048b1f0_Rec*>(base + index * 0x2a0);
    const uint32_t* src = reinterpret_cast<const uint32_t*>(base + 0x4368 + index * 0x40);
    rec->Flag174 = 1;
    for (int i = 0; i < 16; i++) {
        rec->Block334[i] = src[i];
    }
    base[0x4a07] = 1;
    rec->Flag190 = 1;
}
GP4_IMPL(0x0048b1f0, SceneNode_Reset, "thiscall(ptr[0x5000]:layout=scenegraph_00487750, i32[0..24]) -> void; globals=layout=sceneparents_0048b1f0; maxinsn=3000")
```

## Next

After this row, lane C's item-25 verification debt is closed except for lane B's `0x0044ef50` row. The next
lane C queue from the batch-12 note is item 19a (`Class_005f04b8` layouts), then item 44 before FILE-format
layouts for items 28/39.
