# Lane C batch 17 (2026-12-22) - item 25 gadget hit/current state for `0x005c1f20`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-17`, based on `origin/main` `40544991` (after #187).
Lane C scope only: `specs/layouts/gadgethit_005c1f20.json` and this note. No accepted source under `src/`
was edited, no lane A gate/schema file was changed, and no command touched the live ledger. Probing and the
differential try used the scratch ledger home `build/scratch/verifyhome15` and the install's `GP4.exe`
read-only. Scratch candidates and JSON under `build/scratch/005c1f20/` are evidence, not PR content.

## For the lead

1. The item-25 strengthen row for `0x005c1f20` is closed. The exact strengthened `GP4_IMPL` line is:

   ```cpp
   GP4_IMPL(0x005c1f20, FUN_005c1f20, "regs(ecx:ptr[0x40]:{0x1c:nptr[0x200]:layout=gadget_005ce930}, edx:u32, arg0:ptr[0x200]:layout=gadgethit_005c1f20, arg1:f32{=1,1,1,5}, arg2:f32{=1,1,1,5}) -> (eax, edx); pop=12; gfields={0x009ed5b4:u32{=0,1}}; corr={ecx+0x1c:copy[arg0+0x1fc]}")
   ```

   Copy the exact replacement source in section 5 and re-verify/accept it as the no-model batch.
2. The unchanged accepted reconstruction passes the stronger input domain: lint pass, build pass, shape pass
   tier A (`globals_jaccard=1.0`), emu pass, **200/200 valid, 0 invalid, ni_checked=16, fs_ok, no warnings and
   no unvaried inputs**. Coverage is **21/21 blocks and 27/28 branch directions**
   (`code_sha fdef8477ccb71bd8`). The only missing direction is the dead null-gadget jump described in
   section 3, so every memory-safe reachable block and branch direction is covered.
3. No real break was exposed.
4. The branch adds `specs/layouts/gadgethit_005c1f20.json`. Its `self` dword at `+0x1fc` is deliberately
   outside every byte this call chain reads; it is a correlation carrier, not a behavioural field. It lets
   `corr=` copy the gadget argument's own address into the holder's `Current1c` in about half the cases,
   expressing the real already-current state that independently allocated inputs cannot express.

## 1. Baseline gap

The old spec used a mostly random rectangle and independently allocated current gadget. Its original-only
probe (`build/scratch/005c1f20/probe-base.json`) was valid but branch-poor:

```text
209/209 valid, 0 invalid
coverage: 21/21 blocks, 20/28 branch directions
missing branch directions:
  0x5c1f65:taken   State4c == 0
  0x5c1f6e:taken   State4c == 1
  0x5c1f80:taken   State4c == 0xb
  0x5c1f8d:taken   Current1c == null
  0x5c1f91:taken   Current1c == gadget
  0x5c1fb6:taken   gadget == null
  0x5c1fc7:taken   move-handler slot +0x48 returns true
  0x5c1fcc:taken   Current1c == gadget after the move handler
warnings/unvaried inputs: none
```

The state branches were present in the value set but were sampled only after the strict rectangle hit test;
the random `[-4,4]` coordinates and random rectangle made that test too selective. The current-gadget null
and aliasing states were not expressible well enough: independent allocations never alias, while the nullable
independent current gadget was only rarely reached. The hit list at `+0x170` was zero in every case, so move
handler `0x005bfc30` always returned false.

## 2. Strengthened input shape

`gadgethit_005c1f20.json` models the valid prefix of the `Class_005fa138` gadget:

- vtable `0x005fa138`, so slot +0x54 is hit test `0x005ce1f0`, slot +0x48 is move handler `0x005bfc30`, and
  slot +0x60 is state handler `0x005ce930`;
- type values 0/3/4 with 4 repeated, retaining both type families while making the type-4 direct-return path
  statistically reachable;
- enabled and mask-flag bits 0/1;
- states 0, 1, 5, 6, 10 and 11, with the two valid states repeated so the downstream gadget-transition logic
  is reached often while every invalid-state branch remains present;
- a fixed valid rectangle origin `(0,0)` and size `(4,4)`; x/y are exclusively 1 or 5 with 1 repeated, so
  strict inside and outside hit-test states both occur frequently;
- the nullable hit-node chain at `+0x170` and id-node chain at `+0x174` already validated for `0x005bfc30`
  and `0x005c0200`. A null hit list makes slot +0x48 false; a non-null chain makes its true paths valid;
- the correlation-carrier self dword at `+0x1fc`.

The holder still uses the existing `gadget_005ce930` layout for its independent current gadget. The new
correlation `ecx+0x1c:copy[arg0+0x1fc]` overwrites that field with the argument gadget's own address in
about half the cases. Because `copy` is intentionally not `copy_always`, the distribution contains all three
relevant current states: null, non-null different gadget, and the same gadget.

## 3. `0x5c1fb6:taken` is dead

The branch tests `esi` (the gadget pointer) only after the function has already read `[esi+0x38]`, `[esi]`,
`[esi+0x4c]` and made virtual calls through it. A null gadget cannot reach `0x005c1fb6` in a memory-safe
input; it faults at the first dereference. The taken direction is therefore dead control flow, not missing
input coverage. The strengthened probe covers the other 27 branch directions and all 21 blocks.

## 4. Validation

Original-only probe of the strengthened spec (`build/scratch/005c1f20/probe-hit3.json`):

```text
200/200 valid, 0 invalid, fs_ok
coverage: 21/21 blocks, 27/28 branch directions
missing: only 0x5c1fb6:taken (dead, above)
warnings: none
unvaried inputs: none
```

Differential try of the unchanged reconstruction under the strengthened spec
(`build/scratch/005c1f20/try-hit.json`):

```text
lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
emu pass: 200/200, 0 invalid, ni_checked=16, fs_ok
warnings: none
unvaried inputs: none
coverage: 21/21 blocks, 27/28 branch directions
```

Repository regression (`build/scratch/005c1f20/unittests.txt`):

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_struct_fill tests.test_correlated_inputs -v
37 tests, OK
```

## 5. Exact replacement source for the lead

```cpp
#include <gp4/gp4.h>

#define DAT_009ed5b4 GP4_GLOBAL(uint32_t, 0x009ed5b4)

#pragma pack(push, 1)
struct Gadget {
    uint32_t* vtbl;
    uint8_t Unknown04[0x2c];
    int32_t Type30;
    uint8_t Unknown34[4];
    int32_t Enabled38;
    uint8_t Unknown3c[0x10];
    int32_t State4c;
    uint32_t Flags50;
};
struct GadgetHolder {
    uint8_t Unknown00[9];
    uint8_t Flag09;
    uint8_t Unknown0a[0xa];
    Gadget* Previous14;
    uint8_t Unknown18[4];
    Gadget* Current1c;
};
#pragma pack(pop)

// Call a gadget's virtual slot (byte offset into the vtable) with live registers; the slot pops its arguments.
// The callers of the holder method read eax and edx, so the registers each slot leaves are kept.
static void CallSlot(gp4::Regs& c, Gadget* g, uint32_t slotOffset, bool loadEdx, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    c.ecx = (uint32_t)(uintptr_t)g;
    if (loadEdx) c.edx = (uint32_t)(uintptr_t)g->vtbl;
    const uint32_t args[4] = {a, b, d, e};
    uint32_t fn = *(uint32_t*)((uint8_t*)g->vtbl + slotOffset);
    if (slotOffset == 0x60) {
        gp4::call_regs_stdcall(fn, c, args);
    } else {
        const uint32_t two[2] = {a, b};
        gp4::call_regs_stdcall(fn, c, two);
    }
}

// Makes `gadget` the holder's current gadget when it is enabled, not masked by the global flag bits, accepts the
// event (slot 0x54) and its state is not 0, 1, 10 or 11. The old current gadget gets slot 0x60(6) first; the new one
// gets slot 0x60(5) unless it declines slot 0x48 and is already current. Returns al = 1 when the gadget was taken.
// FUNCTION: GP4 0x005c1f20
void __cdecl FUN_005c1f20(gp4::Regs* r, Gadget* gadget, uint32_t a, uint32_t b) {
    GadgetHolder* self = (GadgetHolder*)r->ecx;
    uint32_t result = 0;
    uint32_t eax = (uint32_t)gadget->Enabled38;
    gp4::Regs c = {};
    c.edx = r->edx;
    if (gadget->Enabled38 != 0) {
        eax = DAT_009ed5b4;
        if ((DAT_009ed5b4 & gadget->Flags50) == 0) {
            CallSlot(c, gadget, 0x54, true, a, b, 0, 0);
            eax = c.eax;
            if ((uint8_t)c.eax != 0) {
                eax = (uint32_t)gadget->State4c;
                int st = gadget->State4c;
                if (st != 0 && st != 1 && st != 10 && st != 11) {
                    Gadget* cur = self->Current1c;
                    result = 1;
                    if (cur != nullptr && cur != gadget) {
                        self->Flag09 = 0;
                        eax = (uint32_t)cur->Type30;
                        if (cur->Type30 == 3) {
                            c.ecx = (uint32_t)(uintptr_t)cur;
                            gp4::call_regs(0x005bfba0, c);
                            eax = c.eax;
                        }
                        CallSlot(c, self->Current1c, 0x60, true, 6, 0, 0, 0);
                        eax = c.eax;
                    }
                    CallSlot(c, gadget, 0x48, false, a, b, 0, 0);
                    eax = c.eax;
                    if ((uint8_t)c.eax == 0 && self->Current1c != gadget) {
                        CallSlot(c, gadget, 0x60, gadget->Type30 == 4, 5, 0, 0, 0);
                        eax = c.eax;
                        if (gadget->Type30 == 4) {
                            self->Previous14 = gadget;
                            self->Current1c = gadget;
                            r->eax = (eax & 0xffffff00u) | 1;
                            r->edx = c.edx;
                            return;
                        }
                    }
                    self->Previous14 = gadget;
                    self->Current1c = gadget;
                }
            }
        }
        r->edx = c.edx;
    } else {
        r->edx = c.edx;
    }
    r->eax = (eax & 0xffffff00u) | result;
}
GP4_IMPL(0x005c1f20, FUN_005c1f20, "regs(ecx:ptr[0x40]:{0x1c:nptr[0x200]:layout=gadget_005ce930}, edx:u32, arg0:ptr[0x200]:layout=gadgethit_005c1f20, arg1:f32{=1,1,1,5}, arg2:f32{=1,1,1,5}) -> (eax, edx); pop=12; gfields={0x009ed5b4:u32{=0,1}}; corr={ecx+0x1c:copy[arg0+0x1fc]}")
```

## Next

Remaining item-25 strengthen rows after this batch: the `0x00487750/0x004877e0/0x0048b1f0` record-list row
and the missing-branch-only row `0x004a1e40`.
