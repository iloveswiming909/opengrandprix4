#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7730 { uint8_t Unknown00[4]; int32_t Kind04; int32_t Index08; };
#pragma pack(pop)

#define DAT_00b2f494 GP4_ARRAY(int32_t, 0x00b2f494)
#define DAT_00b304d4 GP4_ARRAY(uint8_t, 0x00b304d4)

// Looks up the entry for `index` in the table at 0x00b471c4; for an entry of kind 4 it sets the
// entry's slot data (0x005cba80 with the value from 0x005b8d30 on the object at 0x00b36ac0), marks
// its per-index globals (9999 / 1) and calls 0x005bb130 on the object at 0x00b348f8. Returns 1, else 0.
// A regs routine: callers read eax, ecx and edx, which the lookup and 0x005bb130 leave behind.
// FUNCTION: GP4 0x005b7730
void __cdecl Menu_SetObjectSlot(gp4::Regs* r, int32_t index, int32_t arg1, int32_t arg2) {
    gp4::Regs lr = {};
    lr.edx = r->edx;
    lr.ecx = GP4_GLOBAL(uint32_t, 0x00b471c4);
    const uint32_t largs[1] = {static_cast<uint32_t>(index)};
    gp4::call_regs_stdcall(0x005bcd00, lr, largs);
    Unknown_005b7730* entry = reinterpret_cast<Unknown_005b7730*>(lr.eax);
    if (entry == nullptr || entry->Kind04 != 4) {
        r->eax = lr.eax & ~0xffu;
        r->ecx = lr.ecx;
        r->edx = lr.edx;
        return;
    }
    int32_t v = gp4::thiscall_<0x005b8d30, int32_t>(reinterpret_cast<void*>(0x00b36ac0), arg2);
    gp4::thiscall_<0x005cba80, void>(entry, arg1, v);
    DAT_00b2f494[entry->Index08] = 9999;
    DAT_00b304d4[entry->Index08] = 1;
    gp4::Regs br = {};
    br.eax = static_cast<uint32_t>(entry->Index08);
    br.ecx = 0x00b348f8;
    br.edx = static_cast<uint32_t>(entry->Index08);
    const uint32_t bargs[2] = {static_cast<uint32_t>(index), 0};
    gp4::call_regs_stdcall(0x005bb130, br, bargs);
    r->eax = (br.eax & ~0xffu) | 1u;
    r->ecx = br.ecx;
    r->edx = br.edx;
}
GP4_IMPL(0x005b7730, Menu_SetObjectSlot, "regs(edx:u32, arg0:i32[0..0x38], arg1:i32[-1..8], arg2:i32) -> (eax, ecx, edx); pop=12; gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:nptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b3ab10:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff},0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
