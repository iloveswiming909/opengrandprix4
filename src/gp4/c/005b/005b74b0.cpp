#include <gp4/gp4.h>

#define DAT_00b471c4 GP4_GLOBAL(uint32_t, 0x00b471c4)

#pragma pack(push, 1)
struct Unknown_005b74b0 {
    uint32_t* Vtable;
    int32_t Kind04;
};
#pragma pack(pop)

// Kind 1 or 4 channel object of slot `index`: runs 0x005bb230, calls the object's slot 6 with `param`, then
// sets the 9999 counter and flag byte of the slot and calls 0x005bb130. Returns 1 when handled, else 0.
// Callers read eax, ecx and edx, which come from the last callee that ran.
// FUNCTION: GP4 0x005b74b0
void __cdecl FUN_005b74b0(gp4::Regs* r, int32_t index, uint32_t param) {
    uint32_t bl = 0;
    gp4::Regs c = *r;
    c.ecx = DAT_00b471c4;
    const uint32_t lookup[1] = {(uint32_t)index};
    gp4::call_regs_stdcall(0x005bcd00, c, lookup);
    Unknown_005b74b0* obj = (Unknown_005b74b0*)c.eax;
    if (obj != nullptr) {
        bl = 1;
        int32_t kind = obj->Kind04;
        if (kind != 1 && kind != 4) {
            c.eax = c.eax;
            *r = c;
            r->eax = (uint32_t)kind & ~0xffu;
            return;
        }
        gp4::thiscall_<0x005bb230, int>((void*)0x00b36aa0, index);
        gp4::Regs v = c;
        v.ecx = (uint32_t)obj;
        const uint32_t vargs[3] = {param, 0, 0};
        gp4::call_regs_stdcall(obj->Vtable[0x18 / 4], v, vargs);
        GP4_ARRAY(uint32_t, 0x00b2f494)[index] = 9999;
        GP4_ARRAY(uint8_t, 0x00b304d4)[index] = (uint8_t)bl;
        v.ecx = 0x00b348f8;
        const uint32_t bargs[2] = {(uint32_t)index, bl};
        gp4::call_regs_stdcall(0x005bb130, v, bargs);
        *r = v;
        r->eax = (v.eax & ~0xffu) | bl;
        return;
    }
    *r = c;
    r->eax = 0;
}
GP4_IMPL(0x005b74b0, FUN_005b74b0, "regs(edx:u32, arg0:i32[1..0x38], arg1:i32) -> (eax, ecx, edx); pop=8; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5,4}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
