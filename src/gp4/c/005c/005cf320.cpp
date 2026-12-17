#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cf320 { void** Child00; uint8_t Unknown04[4]; int32_t Value08; int32_t Value0c; uint8_t Unknown10[0xf0]; };
#pragma pack(pop)

// Copies the field at +8 into +0xc, then calls virtual slot +0x30 of the child object at +0
// (passing the child) when there is one; callers read edx as the call leaves it.
// FUNCTION: GP4 0x005cf320
void __cdecl FUN_005cf320(gp4::Regs* r) {
    Unknown_005cf320* self = (Unknown_005cf320*)r->ecx;
    self->Value0c = self->Value08;
    void** child = self->Child00;
    r->ecx = (uint32_t)child;
    if (child == nullptr) {
        return;
    }
    uint32_t* vtbl = (uint32_t*)child[0];
    r->edx = (uint32_t)vtbl;
    const uint32_t args[1] = {(uint32_t)child};
    gp4::Regs c = *r;
    gp4::call_regs_stdcall(vtbl[0x30 / 4], c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005cf320, FUN_005cf320, "regs(ecx:ptr[0x100]:{0:nptr[0x10]:{0:u32{=0x005fa62c}}, 8:u32}) -> (edx)")
