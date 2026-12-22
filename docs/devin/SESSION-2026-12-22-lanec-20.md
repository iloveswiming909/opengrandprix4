# Lane C batch 20 (2026-12-22) - item 19a renderer state-queue layout

Worktree `ogp4-devinc`, branch `devin/lanec-item19a-01`, based on `origin/main` `ad778025` (after #196).
Lane C scope only: `specs/layouts/renderqueue_005f04b8.json`, `specs/layouts/renderqueue_00a4dc28.json`
and this note. No accepted source under `src/` was edited, no lane A gate/schema file was changed, and no
command wrote the live ledger. Probing and the differential tries used scratch ledger home
`build/scratch/verifyhome19` and the install's `GP4.exe` read-only. Scratch candidates and JSON under
`build/scratch/0044cc80/`, `0044d290/` and `0044d310/` are evidence, not PR content.

## For the lead

1. Item 19a is ready for the no-model re-verification batch. The exact strengthened `GP4_IMPL` lines are:

   ```cpp
   GP4_IMPL(0x0044d290, DeviceQueueRenderState,
            "regs(ecx:ptr[0x2ba0]:layout=renderqueue_005f04b8, eax:u32, edx:u32, arg0:i32{=0,1,2,7,0xe,0xf,0x1a,0x2f,0x34,0x80,0x89,0x8e,0x97,0xa7,0xff}, arg1:i32{=0,1,2,3,4,0xffffffff}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=8")
   GP4_IMPL(0x0044d310, D3DEngine_SetTextureStageState, "regs(ecx:ptr[0x2ba0]:layout=renderqueue_005f04b8, eax:u32, edx:u32, arg0:i32[0..7], arg1:i32[0..31], arg2:i32{=0,1,2,3,4,0xffffffff}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=12")
   ```

   Copy the exact replacement sources in section 5 and re-verify/accept them as the no-model batch. The
   `0x0044d310` body is unchanged except for its spec line. The `0x0044d290` replacement is a real output
   correction, not just a spec substitution: the accepted fastcall body does not model the edx/flags output.
2. Both replacement sources pass the stronger input domain. Each try is lint pass, build pass, shape pass
   tier A (`globals_jaccard=1.0`) and emu pass with **200/200 valid, 0 invalid, fs_ok, no warnings and no
   unvaried inputs**. Coverage is full: **6/6 blocks and 6/6 branch directions** for both functions
   (`0x0044d290` code_sha `1be83a8969e0e3ef`, `0x0044d310` code_sha `1a9c493db3bc3f6f`).
3. `0x0044cc80 RenderStateQueue_Reset` remains deferred, but the requested input layout now reaches the whole
   original body: the original-only probe is **200/200 valid, 0 invalid, 26/26 blocks, 30/30 branch
   directions, ni_checked=10, fs_ok, no warnings and no unvaried inputs**. Use this spec when it is retried:

   ```cpp
   "thiscall(ptr[0x2ba0]:layout=renderqueue_005f04b8) -> i32"
   ```

4. The strongest existing `0x0044cc80` scratch body (`v4.cpp`, renamed only to satisfy the current ledger name)
   still fails differential emulation on case 0. The layout exposed a concrete reconstruction bug: its padding
   after `Count0e74` is `Unknown0e75[0x707]`, putting `StageValues1f7c` at `+0x157c`; the correct padding is
   `0x1107`, putting it at `+0x1f7c`. Every later field is therefore 0x800 bytes too early, including the
   shader dword the body intends to write at `+0x24a0`. A lane B retry should fix that padding first and use
   the layout above; do not treat the old pass/fail evidence as an input problem.
5. The branch adds two layouts. `renderqueue_005f04b8.json` is the 0x2ba0-byte object instance layout;
   `renderqueue_00a4dc28.json` is the non-null singleton pointer global at `0x00a4dc28` for functions that
   read the object through the global rather than receiving it in ecx.

## 1. Baseline gap

The accepted `0x0044d290` spec used a small `0xe80` block with independently drawn slots, count and current
values. The accepted `0x0044d310` spec likewise used random bytes plus a few independent dwords. Both baseline
probes were valid and full-coverage, but they were not one coherent renderer state-queue object and did not
cover the object extent needed by their common caller `0x0044cc80`.

`0x0044cc80` had previously been deferred for input generation rather than a proven body mismatch: the old
candidate fill often left the texture-stage count byte `+0x559` zero while the original input had it nonzero,
so only one side entered the reset loop. The deferral explicitly asked for the state arrays, flags, slots,
pending queues, counts, TSS tables, stage arrays and bound-pointer fields now collected in the layout.

## 2. Object evidence and input shape

The adopted `Class_005f04b8` header and the accepted `D3DStateCache_Flush`/`RenderStateQueue_Reset` evidence
give this shared shape:

- object size `0x2ba0`, vtable `0x005f04b8`;
- Direct3D device COM pointer at `+8`;
- render-state current values `+0x34[256]`, flags `+0x434[256]`, slots `+0x574[256]`, eight-byte pending
  entries `+0x674[256]`, byte count `+0xe74`;
- texture-stage current values `+0xe78[256]`, flags `+0x1278[256]`, dword slots `+0x1378[256]`, eight-byte
  pending entries `+0x1778[256]`, byte count `+0x1f78`;
- stage texture pointers `+0x1f7c[8]`, texture flags `+0x1f9c[8]`, texture-dirty byte `+0x1fa4`;
- stream/index binding state `+0x1fb0/+0x1fc0/+0x1fd0/+0x1fd4`, stage count `+0x559`, TSS defaults
  `+0x55c..+0x568`, shader dword `+0x24a0`.

The layout uses a zero background so the large object is deterministic. Every byte read by the three target
operations is declared and varied. The queue counts are at least three, so slot values 0..2 are in range.
Counts are biased to exactly three and capped at 128, leaving room for `RenderStateQueue_Reset` to append its
worst-case reset burst without wrapping the byte counts. The first three pending entries are coherent
exemplars for render states 7, 0x2f and 0x89 and for stage states (0,1), (0,4) and (1,1). Their slots mix the
valid pre-existing index with the empty marker so both overwrite and append paths occur.

One schema limitation is documented in the layout evidence: the existing layout/corr language cannot express
the exact conditional inverse "slot empty iff its pending entry does not exist" across a whole queue. The
generated states are memory-safe, bounded and centered on coherent count=3 exemplars, and independent slot
variation is still needed to exercise both branches. This is the strongest expressible input family without a
lane A schema change.

`renderqueue_00a4dc28.json` models the singleton pointer separately. Users of `0x00a4dc28` treat the dword as
the object pointer (for example `0x0047b920` reads `[[0x00a4dc28]+4]`), so it is non-null and points to the
same structured instance layout.

## 3. Validation

Original-only probes (`probe-regs.json`/`probe-layout.json` in the scratch directories):

```text
0x0044d290: 200/200 valid, 0 invalid, ni_checked=7, fs_ok
            coverage 6/6 blocks, 6/6 branch directions; warnings none; unvaried inputs none
0x0044d310: 200/200 valid, 0 invalid, ni_checked=7, fs_ok
            coverage 6/6 blocks, 6/6 branch directions; warnings none; unvaried inputs none
0x0044cc80: 200/200 valid, 0 invalid, ni_checked=10, fs_ok
            coverage 26/26 blocks, 30/30 branch directions; warnings none; unvaried inputs none
```

Differential tries of the replacement sources (`try-regs.json`/`try-layout.json`):

```text
0x0044d290: lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
            emu pass 200/200, 0 invalid, ni_checked=7, fs_ok
            warnings none; unvaried inputs none; coverage 6/6 blocks, 6/6 branch directions
0x0044d310: lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
            emu pass 200/200, 0 invalid, ni_checked=7, fs_ok
            warnings none; unvaried inputs none; coverage 6/6 blocks, 6/6 branch directions
```

The first strengthened try of the old accepted `0x0044d290` fastcall body failed before the replacement:

```text
edx (read by a caller): original 0x00000080 vs reconstruction 0x20014000
```

That is a real output-model break exposed by the stronger spec. The replacement in section 5 is a regs
routine, matching the original's edx paths (value on overwrite, index when no append is needed, old queue
count on append) and the final `xor eax,eax` flags.

For `0x0044cc80`, the probe proves the input domain. The scratch body try does not pass yet for the padding
reason given in "For the lead"; no lane C reconstruction fix is supplied because implementing deferred lane B
bodies is outside lane C's scope.

Repository regression:

```text
PYTHONPATH='tests' python -m unittest tests.test_input_layouts tests.test_struct_fill
26 tests, OK
```

## 4. Exact retry spec for `0x0044cc80`

```cpp
"thiscall(ptr[0x2ba0]:layout=renderqueue_005f04b8) -> i32"
```

The object instance is passed in ecx; the singleton global layout is for global readers and does not need to
be added to this method spec.

## 5. Exact replacement sources for the lead

### `src/gp4/c/0044/0044d290.cpp`

```cpp
#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044d290_Pending {  // 8 bytes
    int32_t Value;
    uint8_t Index;
    uint8_t Unknown05[3];
};

struct Unknown_0044d290 {
    uint8_t Unknown00[0x34];
    int32_t Current34[0x100];
    int8_t Flags434[0x140];
    uint8_t Slot574[0x100];
    Unknown_0044d290_Pending Pending674[0x100];
    uint8_t Count0e74;
};
#pragma pack(pop)

// Queues an update for slot `index`: when the slot already has a pending entry (Slot574[index] != 0xff) its
// value is overwritten; otherwise, if the slot's flag byte at +0x434 is negative or the current value at
// +0x34 differs from `value`, a new pending entry (index, value) is appended and the slot points to it.
// Returns 0 in eax. A regs routine: callers read edx (the value on the overwrite path, otherwise the index
// or old queue count by path) and the flags left by the final `xor eax, eax`.
// FUNCTION: GP4 0x0044d290
void __cdecl DeviceQueueRenderState(gp4::Regs* r, int32_t index, int32_t value) {
    Unknown_0044d290* self = reinterpret_cast<Unknown_0044d290*>(r->ecx);
    uint32_t edx = static_cast<uint32_t>(index);
    const uint8_t slot = self->Slot574[index];
    if (slot == 0xff) {
        if (self->Flags434[index] < 0 || self->Current34[index] != value) {
            const uint8_t count = self->Count0e74;
            self->Slot574[index] = count;
            self->Pending674[count].Index = static_cast<uint8_t>(index);
            self->Pending674[count].Value = value;
            self->Count0e74 = static_cast<uint8_t>(count + 1);
            edx = count;
        }
    } else {
        self->Pending674[slot].Value = value;
        edx = static_cast<uint32_t>(value);
    }
    r->eax = 0;
    r->edx = edx;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x0044d290, DeviceQueueRenderState,
         "regs(ecx:ptr[0x2ba0]:layout=renderqueue_005f04b8, eax:u32, edx:u32, arg0:i32{=0,1,2,7,0xe,0xf,0x1a,0x2f,0x34,0x80,0x89,0x8e,0x97,0xa7,0xff}, arg1:i32{=0,1,2,3,4,0xffffffff}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=8")
```

### `src/gp4/c/0044/0044d310.cpp`

```cpp
#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044d310_Pending {  // 8 bytes
    int32_t Value;
    uint8_t Group;
    uint8_t Index;
    uint8_t Unknown06[2];
};
struct Unknown_0044d310 {
    uint8_t Unknown00[0xe78];
    int32_t Current0e78[0x100];
    int8_t Flags1278[0x100];
    int32_t Slot1378[0x100];
    Unknown_0044d310_Pending Pending1778[0x100];
    uint8_t Count1f78;
};
#pragma pack(pop)

// Queues an update for entry (group, index) = group * 0x20 + index: when it already has a pending
// entry its value is overwritten; otherwise, if its flag byte is negative or the current value
// differs from `value`, a new pending entry is appended. Returns 0 in eax. A regs routine: callers
// read edx (slot, flag byte or old count, by path) and the flags left by the final `xor eax, eax`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0044d310
void __cdecl D3DEngine_SetTextureStageState(gp4::Regs* r, int32_t group, int32_t index, int32_t value) {
    Unknown_0044d310* self = reinterpret_cast<Unknown_0044d310*>(r->ecx);
    const int32_t entry = group * 0x20 + index;
    uint32_t edx = static_cast<uint32_t>(self->Slot1378[entry]);
    if (self->Slot1378[entry] == -1) {
        edx = (edx & 0xffffff00u) | static_cast<uint8_t>(self->Flags1278[entry]);
        if (self->Flags1278[entry] < 0 || self->Current0e78[entry] != value) {
            uint8_t count = self->Count1f78;
            self->Slot1378[entry] = count;
            self->Pending1778[self->Count1f78].Group = static_cast<uint8_t>(group);
            edx = self->Count1f78;
            self->Pending1778[edx].Index = static_cast<uint8_t>(index);
            self->Pending1778[self->Count1f78].Value = value;
            self->Count1f78 = static_cast<uint8_t>(self->Count1f78 + 1);
        }
    } else {
        self->Pending1778[self->Slot1378[entry]].Value = value;
    }
    r->eax = 0;
    r->edx = edx;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x0044d310, D3DEngine_SetTextureStageState, "regs(ecx:ptr[0x2ba0]:layout=renderqueue_005f04b8, eax:u32, edx:u32, arg0:i32[0..7], arg1:i32[0..31], arg2:i32{=0,1,2,3,4,0xffffffff}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=12")
```

## Next

1. Item 19b: coherent surface/texture layout for `0x00463160` (read the gp4-decomp format documentation first
   per item 44).
2. Item 36: retry the `0x004c9060` replacement with the MSVC vector-state schema.
3. If lane A extends the layout language with relational integer constraints, tighten the queue slot/count
   invariant in `renderqueue_005f04b8.json`.
