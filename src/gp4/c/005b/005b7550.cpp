#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7550_Obj { uint8_t Unknown00[4]; int32_t Kind04; };
#pragma pack(pop)

// Handles object `index` of the table at 0x00b471c4 when its kind (+4) is 3: marks the index in 0x00b36aa0 (0x005bb230),
// runs 0x005cb5b0 on the object with `arg`, sets the counter 0x00b2f494[index] = 9999 and the flag 0x00b304d4[index] = 1,
// pushes it in 0x00b348f8 (0x005bb130). Returns 1 (al), else 0 (al).
// The 0x00b36aa4 child is pinned null (skips todo 0x005ccf40): strengthen when it is accepted.
// Callers read eax, ecx, edx afterwards: they are threaded through the callees via call_regs.
// FUNCTION: GP4 0x005b7550
void __cdecl FUN_005b7550(gp4::Regs* r, int32_t index, int32_t arg) {
    gp4::Regs c = *r;
    c.ecx = GP4_GLOBAL(uint32_t, 0x00b471c4);
    {
        const uint32_t a[1] = {(uint32_t)index};
        gp4::call_regs_stdcall(0x005bcd00, c, a);
    }
    Unknown_005b7550_Obj* obj = (Unknown_005b7550_Obj*)c.eax;
    if (obj == nullptr || obj->Kind04 != 3) {
        c.eax = c.eax & ~0xffu;
        *r = c;
        return;
    }
    {
        c.ecx = 0x00b36aa0;
        const uint32_t a[1] = {(uint32_t)index};
        gp4::call_regs_stdcall(0x005bb230, c, a);
    }
    {
        c.ecx = (uint32_t)obj;
        const uint32_t a[2] = {(uint32_t)arg, 0};
        gp4::call_regs_stdcall(0x005cb5b0, c, a);
    }
    GP4_ARRAY(int32_t, 0x00b2f494)[index] = 9999;
    GP4_ARRAY(uint8_t, 0x00b304d4)[index] = 1;
    {
        c.ecx = 0x00b348f8;
        const uint32_t a[2] = {(uint32_t)index, 1};
        gp4::call_regs_stdcall(0x005bb130, c, a);
    }
    c.eax = (c.eax & ~0xffu) | 1u;
    *r = c;
}
GP4_IMPL(0x005b7550, FUN_005b7550, "regs(edx:u32, arg0:i32[1..30], arg1:ptr[0x40]:u8{=0,0x41,0x7f,0xff,0x20,0x61}) -> (eax, ecx, edx); pop=8; gfields={0x00b471c4:ptr[0x200]:{0x10*31/4:nptr[0x40]:{4:u32{=3,5,0}, 8:u32[0..1], 0x18:i32[-2..8], 0x20:i32[-2..10], 0x24:ptr[0x40]:bytes}}, 0x00b36aa4:u32{=0}}")
