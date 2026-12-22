#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7620_Obj { const uint32_t* Vptr00; };
#pragma pack(pop)

// Looks up object `index` in the table at 0x00b471c4 (0x005bcd00); when found, calls its virtual method at
// vtable +4 with `arg`, marks the index in 0x00b36aa0 (0x005bb230), sets the counter 0x00b2f494[index] = 9999
// and the flag 0x00b304d4[index] = 1, pushes it in 0x00b348f8 (0x005bb130). Returns 1 (al), else 0 (al).
// Callers read eax, ecx, edx afterwards: they are threaded through the callees via call_regs.
// The 0x00b36aa4 child is pinned null (skips todo 0x005ccf40): strengthen when it is accepted.
// FUNCTION: GP4 0x005b7620
void __cdecl Menu_ActivateObject(gp4::Regs* r, int32_t index, int32_t arg) {
    gp4::Regs c = *r;
    c.ecx = GP4_GLOBAL(uint32_t, 0x00b471c4);
    {
        const uint32_t a[1] = {(uint32_t)index};
        gp4::call_regs_stdcall(0x005bcd00, c, a);
    }
    Unknown_005b7620_Obj* obj = (Unknown_005b7620_Obj*)c.eax;
    if (obj == nullptr) {
        c.eax = c.eax & ~0xffu;
        *r = c;
        return;
    }
    {
        const uint32_t target = obj->Vptr00[1];
        c.edx = (uint32_t)obj->Vptr00;
        c.ecx = (uint32_t)obj;
        const uint32_t a[1] = {(uint32_t)arg};
        gp4::call_regs_stdcall(target, c, a);
    }
    {
        c.ecx = 0x00b36aa0;
        const uint32_t a[1] = {(uint32_t)index};
        gp4::call_regs_stdcall(0x005bb230, c, a);
    }
    GP4_ARRAY(int32_t, 0x00b2f494)[index] = 9999;
    GP4_ARRAY(uint8_t, 0x00b304d4)[index] = 1;
    {
        c.ecx = 0x00b348f8;
        const uint32_t a[2] = {(uint32_t)index, 0};
        gp4::call_regs_stdcall(0x005bb130, c, a);
    }
    c.eax = (c.eax & ~0xffu) | 1u;
    *r = c;
}
GP4_IMPL(0x005b7620, Menu_ActivateObject, "regs(edx:u32, arg0:i32[0..0x38], arg1:i32) -> (eax, ecx, edx); pop=8; gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=0,1,2,3,4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b36aa4:u32{=0}, 0x00b348f8*64/4:u32}")
