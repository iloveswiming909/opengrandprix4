# Lane C batch 15 (2026-12-22) - item 25 menu-volume hidden inputs for `0x005bc080`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-15`, merged through `origin/main` `40544991` (after #187).
Lane C scope only: evidence entries in `specs/constants.json` and `specs/runtime_state.json`, plus this note.
No accepted source under `src/` was edited, no lane A gate/schema file was changed, and no command touched the
live ledger. Probing and the differential try used the scratch ledger home `build/scratch/verifyhome13` and
the install's `GP4.exe` read-only. Scratch candidates, scans and JSON under `build/scratch/005bc080/` are
evidence, not PR content.

## For the lead

1. The item-25 strengthen row for `0x005bc080` is closed. The exact strengthened spec is:

   ```text
   regs(ecx:ptr[0x100]:{0:f32, 4:f32, 0x10:f32, 0x14:f32, 0x28:u8{=0,1}, 0x30:i32{=0,1,2,3}}, arg0:i32{=-1,0,1,2,0x100,0x301}, arg1:u8{=0,1}, arg2:u8{=0,1}) -> (edx); pop=12; gfields={0x00b471c4:ptr[0x100]:{0x14*3/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:i32{=4,4,3}, 8:i32[0..7], 0x20:i32[-1..4], 0x28:nptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b36b0c*8/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3ab10:i32[0..40], 0x00b2dce8:nptr[0x40]:{0:u32{=0}}, 0x00b2dce4:nptr[0x40]:{0:u32{=0}}, 0x00b2f494*8/4:u32, 0x00b47670:nptr[0x18]:{0:u32{=0}, 4:u32, 8:u32, 0xc:u32, 0x10:u32, 0x14:u32}}
   ```

2. The unchanged accepted reconstruction passes this stronger input domain. Copy the exact replacement source
   in section 4 and re-verify/accept it as the no-model batch. On this branch the differential try passes all
   gates: lint pass, build pass, shape pass tier A (`globals_jaccard=1.0`), emu pass, **200/200 valid,
   0 invalid, ni_checked=10, fs_ok, no warnings and no unvaried inputs**. Coverage remains the full
   **13/13 blocks and 14/14 branch directions** (`code_sha b865bb6a683824ec`).
3. No real break was exposed. The source body is byte-for-byte the accepted reconstruction; only its
   `GP4_IMPL` input specification is strengthened.
4. The constants/runtime entries are intentionally separate kinds:
   - the `"Volume = %d - "` bytes and the static C-locale ctype table are image constants;
   - the two ctype table pointers are mutable CRT locale state;
   - `0x00b2f494` and `0x00b47670` are game-owned menu state and are therefore strengthened in the input
     spec rather than exempted.

## 1. CRT and string classification

The format bytes at `0x009ed72c..0x009ed73a` are exactly the NUL-terminated literal
`"Volume = %d - "`. The only two executable-byte references are pushes of the string address as the
sprintf-style format argument at `0x005bc002` (sibling `0x005bbf70`) and `0x005bc0e5` (`0x005bc080`). The
byte-reference plus owner-instruction scan found zero writes
(`build/scratch/005bc080/write-scan-format.txt`).

The ctype evidence is split at the correct boundary:

- `0x009f05f8..0x009f05ff` are the CRT `_pctype`/`_pwctype` pointer pair. Locale updater `0x005e83f1`
  writes both to newly allocated locale tables at `0x005e8591/0x005e859a` on a non-C-locale path and resets
  both to `0x009f0602` at `0x005e8609/0x005e860e` on the C-locale path. The function-aware scan found those
  four writes (`build/scratch/005bc080/write-scan-ctype-pointers.txt`), so these eight bytes are in
  `specs/runtime_state.json`, not constants.
- `0x009f0600..0x009f0801` are the static 0x202-byte C-locale table itself (the EOF word followed by 256
  unsigned-short entries). The non-C locale path allocates and fills heap tables; it does not overwrite this
  image table. A one-pass scan of the whole table found only references to base+2. The two owner functions
  were decoded: `0x005e83f1` uses the address only as the value stored into the runtime pointers, and
  `0x005ead8d` only reads with `movzx eax, word ptr [eax*2 + 0x9f0602]` at `0x005eada5`. There are zero
  memory-write operands into the range (`build/scratch/005bc080/write-scan-ctype-table.txt`), so the table is
  in `specs/constants.json`.

## 2. Game-state strengthening

The two remaining 4-byte warnings were not CRT state:

- Virtual slot +0x18 of the generated object is `0x005cb9c0`. At `0x005cb9ec..0x005cb9fd` it reads the
  object index at `+8`, reads `0x00b2f494[index]`, and queues those values through `0x005b7bf0`. The accepted
  sibling specs for `0x005cb9c0`/`0x005cba10` already treat `0x00b2f494` as an eight-dword table and constrain
  this index to `0..7`; the strengthened spec now does the same.
- `0x005b7bf0` allocates a 0x18-byte record, stores five argument dwords at `+4..+0x14`, reads the current
  record-list head at `0x00b47670` into `+0`, and stores the new record back to `0x00b47670`. The strengthened
  spec therefore models that head as nullable and, when non-null, as one coherent 0x18-byte record with a null
  next pointer. This models the exact use on this call path; it makes no claim about the separately indexed
  CRT/menu stream tables that share the same base address in other functions.

The spec also makes the object index at object `+8` explicit as `i32[0..7]`. Before this change that byte
generation was incidental, so only the first volume-table entry was ever observed.

## 3. Validation

Original-only probe of the strengthened spec (`build/scratch/005bc080/probe-final200.json`):

```text
200/200 valid, 0 invalid, ni_checked=10, fs_ok
coverage: 13/13 blocks, 14/14 branch directions
missing blocks/branch directions: none
warnings: none
unvaried inputs: none
```

Differential try of the unchanged reconstruction under the strengthened spec
(`build/scratch/005bc080/try-postmerge.json`):

```text
lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
emu pass: 200/200, 0 invalid, ni_checked=10, fs_ok
warnings: none
unvaried inputs: none
coverage: 13/13 blocks, 14/14 branch directions
```

Regression suite (`build/scratch/005bc080/unittests-postmerge.txt`):

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_struct_fill tests.test_emu_soundness -v
89 tests, OK
```

## 4. Exact replacement source for the lead

```cpp
#include <gp4/gp4.h>
#include <gp4/x87.h>

struct Object_005bc080;
typedef void(__fastcall* Slot18_005bc080)(Object_005bc080* self, void* /*edx*/, int32_t a, int32_t b, int32_t c);

#pragma pack(push, 1)
struct Object_005bc080 { const uint32_t* Vptr00; };
struct Unknown_005bc080 {
    float Factor00;
    float Scaled04;
    uint8_t Unknown08[8];
    float Factor10;
    float Scaled14;
    uint8_t Unknown18[8];
    int32_t Result20;
    uint8_t Unknown24[4];
    uint8_t Active28;
    uint8_t Unknown29[7];
    int32_t Slot30;
};
#pragma pack(pop)

static void queue(gp4::Regs* r, uint32_t id, const void* block) {
    const uint32_t args[5] = {id, 0, (uint32_t)(uintptr_t)block, 0, 0};
    gp4::call_regs_cdecl(0x005b4500, *r, args);
}

// Sibling of 0x005bc180 for a second object layout: stores (float)count * (float at 0x005fa12c) at +0x14 when
// `second` is set, else at +0x04 (and, when `notify` is set and the slot at +0x30 is nonzero, calls virtual method
// +0x18 of that table entry with (count, 1, 0)). A count below 1 stores 0x2710 in the result, which is then
// recomputed through 0x005bbea0 from the four floats; the result is queued (0x005b4500 id 0xd) and the active flag
// at +0x28 follows whether it equals 0x2710 (ids 0xb / 0xc). A regs routine: callers read edx as left here.
// FUNCTION: GP4 0x005bc080
void __cdecl FUN_005bc080(gp4::Regs* r, int32_t count, uint8_t second, uint8_t notify) {
    using namespace gp4::x87;
    Unknown_005bc080* self = reinterpret_cast<Unknown_005bc080*>(r->ecx);
    char text[0x100];
    const float scaled = narrow_f32(ext_i32(count) * ext_f32(GP4_GLOBAL(float, 0x005fa12c)));
    if (second != 0) {
        self->Scaled14 = scaled;
    } else {
        self->Scaled04 = scaled;
        if (notify != 0 && self->Slot30 != 0) {
            Object_005bc080* object = reinterpret_cast<Object_005bc080*>(
                gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Slot30));
            reinterpret_cast<Slot18_005bc080>(object->Vptr00[0x18 / 4])(object, nullptr, count, 1, 0);
        }
    }
    if (count < 1) {
        self->Result20 = 0x2710;
    }
    gp4::cdecl_<0x005db088, int>(text, &GP4_ARRAY(const char, 0x009ed72c)[0], count);
    const float product = narrow_f32(ext_f32(self->Scaled14) * ext_f32(self->Factor10) * ext_f32(self->Scaled04) * ext_f32(self->Factor00));
    self->Result20 = gp4::stdcall_<0x005bbea0, int32_t>(product);
    queue(r, 0xd, &self->Result20);
    if (self->Result20 == 0x2710) {
        if (self->Active28 != 0) {
            queue(r, 0xc, nullptr);
            self->Active28 = 0;
        }
    } else if (self->Active28 == 0) {
        queue(r, 0xb, nullptr);
        self->Active28 = 1;
    }
    queue(r, 0xd, &self->Result20);
}
GP4_IMPL(0x005bc080, FUN_005bc080, "regs(ecx:ptr[0x100]:{0:f32, 4:f32, 0x10:f32, 0x14:f32, 0x28:u8{=0,1}, 0x30:i32{=0,1,2,3}}, arg0:i32{=-1,0,1,2,0x100,0x301}, arg1:u8{=0,1}, arg2:u8{=0,1}) -> (edx); pop=12; gfields={0x00b471c4:ptr[0x100]:{0x14*3/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:i32{=4,4,3}, 8:i32[0..7], 0x20:i32[-1..4], 0x28:nptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b36b0c*8/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3ab10:i32[0..40], 0x00b2dce8:nptr[0x40]:{0:u32{=0}}, 0x00b2dce4:nptr[0x40]:{0:u32{=0}}, 0x00b2f494*8/4:u32, 0x00b47670:nptr[0x18]:{0:u32{=0}, 4:u32, 8:u32, 0xc:u32, 0x10:u32, 0x14:u32}}")
```

## Next

Remaining item-25 strengthen rows after this batch: `0x005c1f20`, `0x004d4dc0`, the
`0x00487750/0x004877e0/0x0048b1f0` record-list row, and the dead/missing-branch-only row `0x004a1e40`.
`0x0048aa70` is covered separately by lane C batch 14 / PR #185.
