# Lane C batch 16 (2026-12-22) - item 25 real object-table enumeration for `0x004d4dc0`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-16`, based on `origin/main` `40544991` (after #187).
Lane C scope only: this note. No accepted source under `src/` was edited, no lane A gate/schema file was
changed, and no command touched the live ledger. Probing and the differential try used the scratch ledger
home `build/scratch/verifyhome15` and the install's `GP4.exe` read-only. Scratch candidates, scans and JSON
under `build/scratch/004d4dc0/` are evidence, not PR content.

## For the lead

1. The item-25 strengthen row for `0x004d4dc0` is closed. The exact strengthened spec is:

   ```text
   thiscall(ptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0,1,2,3}, 6:u16{=3}, 8:ptr[0xc]:{0*3/4:nptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}, 6:u16{=0}, 8:ptr[0x20]:bytes, 0xc:ptr[0x20]:bytes}, 0x60:ptr[0x20]:u32{=0}, 0x64:u8{=0}, 0x66:u8{=0,1,2}}}, 0xc:ptr[6]:{0*3/2:u16}}, 0x60:ptr[0x20]:{0*4/4:nptr[0x90]:bytes}, 0x64:u8{=0,1,2}, 0x66:u8{=0,1,2}}, i32{=0,1,2}) -> i32
   ```

2. The unchanged accepted reconstruction passes this stronger input domain. Copy the exact replacement source
   in section 4 and re-verify/accept it as the no-model batch. On this branch the differential try passes all
   gates: lint pass, build pass, shape pass tier A (`globals_jaccard=1.0`), emu pass, **200/200 valid,
   0 invalid, ni_checked=7, fs_ok, no warnings and no unvaried inputs**. Coverage is the full **10/10 blocks
   and 14/14 branch directions** (`code_sha 76d7634256602f65`).
3. No real break was exposed. In particular, the live enumeration's write of the metadata word through the
   third output pointer does not create an original/reconstruction difference under the emulator's stack-frame
   rules.
4. The scratch ledger backup predates the accepted `ObjectTree_SetFlagRecursive` rename. Lane C added the
   same provisional name only inside the throwaway scratch ledger, then validated the exact named replacement
   source below; the live ledger was not touched.

## 1. Why the old input could not reach the recursive call

The baseline spec constructed a fake vtable whose slot +8 was `0x005a8350`. That stub is only:

```asm
005a8350 mov eax, 1
005a8355 ret 0xc
```

It does not write the output object pointer. `0x004d4dc0` zeroes that output before the call, so the post-call
`test ecx, ecx` never fell through into `0x004d4e24`. Baseline probe evidence
(`build/scratch/004d4dc0/probe-base.json`):

```text
200/200 valid, 0 invalid
coverage: 9/10 blocks, 13/14 branch directions
missing block: 0x4d4e24
missing branch direction: 0x4d4e22:fallthrough
warnings: none
```

## 2. Real container shape

The real vtable is `0x005f9c4c`; slot +8 is `0x005a7c10`. For an in-capacity index it reads the object pointer
from the dword array at container `+8`, writes it through the second output pointer, reads the corresponding
word from the array at container `+0xc`, and writes that word through the third output pointer.

Constructor evidence fixes the container layout:

- derived constructor `0x005ac700` calls base constructor `0x005a7ab0` and then installs `0x005f9c4c` at
  object `+0`;
- `0x005a7ab0` stores the capacity word at `+6`, allocates capacity dwords for `+8`, allocates capacity words
  for `+0xc`, zeroes both arrays, and zeroes the count word at `+4`.

The strengthened parent table therefore uses capacity 3, count `0..3`, an exact three-dword backing array and
an exact three-word backing array. Entries are nullable because the constructor zero-initialises unused slots
and the caller explicitly tests the enumerated object pointer for zero. Non-null entries are valid terminating
object-tree nodes: their own child count is zero and their list count is zero, so recursion is finite whether
or not their `+0x66` byte already equals the value being propagated.

This is the same real container family already used by accepted `0x004d4ab0`; the difference here is that the
entries must be object-tree nodes rather than objects with a release-style slot +4.

## 3. Validation

Original-only probe of the strengthened spec (`build/scratch/004d4dc0/probe-final.json`):

```text
200/200 valid, 0 invalid, fs_ok
coverage: 10/10 blocks, 14/14 branch directions
missing blocks/branch directions: none
warnings: none
unvaried inputs: none
```

Differential try of the unchanged reconstruction under the strengthened spec
(`build/scratch/004d4dc0/try-final.json`):

```text
lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
emu pass: 200/200, 0 invalid, ni_checked=7, fs_ok
warnings: none
unvaried inputs: none
coverage: 10/10 blocks, 14/14 branch directions
```

Regression suite (`build/scratch/004d4dc0/unittests.txt`):

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_struct_fill -v
26 tests, OK
```

## 4. Exact replacement source for the lead

```cpp
#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4dc0_Child {
    uint8_t Unknown00[0x8c];
    uint8_t Value8c;
};
struct Unknown_004d4dc0_List {
    void** Vtable00;
    uint16_t Count04;
};
struct Unknown_004d4dc0 {
    uint8_t Unknown00[0x54];
    Unknown_004d4dc0_List* List54;
    uint8_t Unknown58[8];
    Unknown_004d4dc0_Child** Children60;
    uint8_t ChildCount64;
    uint8_t Unknown65;
    uint8_t Value66;
};
#pragma pack(pop)

typedef int(__fastcall* ListEnumFn)(Unknown_004d4dc0_List* list, void* edx, int index, int* outItem, int* arg);

// Sets the byte value (0x66) on this node, on every child in the pointer array at +0x60, and recurses
// into each item the list at +0x54 reports through its enumeration slot (+8); skipped if unchanged.
// FUNCTION: GP4 0x004d4dc0
int __fastcall ObjectTree_SetFlagRecursive(Unknown_004d4dc0* self, void* /*edx*/, int value) {
    gp4::cdecl_<0x005ae990, void>();
    const uint8_t b = (uint8_t)value;
    if (b != self->Value66) {
        int i = 0;
        if (self->ChildCount64 != 0) {
            do {
                Unknown_004d4dc0_Child* child = self->Children60[i];
                if (child != 0) {
                    child->Value8c = b;
                }
                ++i;
            } while (i < (int)self->ChildCount64);
        }
        Unknown_004d4dc0_List* list = self->List54;
        uint16_t idx = 0;
        if (list->Count04 != 0) {
            do {
                int item = 0;
                int arg = value;
                ((ListEnumFn)list->Vtable00[2])(list, 0, idx, &item, &arg);
                if (item != 0) {
                    gp4::thiscall_<0x004d4dc0, int>((void*)(uintptr_t)item, value);
                }
                list = self->List54;
                ++idx;
            } while (idx < list->Count04);
        }
    }
    self->Value66 = b;
    return 0;
}
GP4_IMPL(0x004d4dc0, ObjectTree_SetFlagRecursive, "thiscall(ptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0,1,2,3}, 6:u16{=3}, 8:ptr[0xc]:{0*3/4:nptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}, 6:u16{=0}, 8:ptr[0x20]:bytes, 0xc:ptr[0x20]:bytes}, 0x60:ptr[0x20]:u32{=0}, 0x64:u8{=0}, 0x66:u8{=0,1,2}}}, 0xc:ptr[6]:{0*3/2:u16}}, 0x60:ptr[0x20]:{0*4/4:nptr[0x90]:bytes}, 0x64:u8{=0,1,2}, 0x66:u8{=0,1,2}}, i32{=0,1,2}) -> i32")
```

## Next

Remaining item-25 strengthen rows after this batch: `0x005c1f20`, the
`0x00487750/0x004877e0/0x0048b1f0` record-list row, and the missing-branch-only row `0x004a1e40`.
`0x005bc080` is covered separately by lane C batch 15 / PR #188.
