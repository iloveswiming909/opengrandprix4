#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c43e0_Obj {
    void** vtable;
};
struct Unknown_005c43e0 {
    uint8_t Unknown00[0x2c];
    Unknown_005c43e0_Obj* Child2c;
};
#pragma pack(pop)

typedef uint64_t(__fastcall* Slot_t)(void* self, uint32_t edx);
typedef uint64_t(__fastcall* Delete_t)(void* self, uint32_t edx, int flags);

// Destructor body: releases (slot +0x1c) and deletes the child object at +0x2c, then runs the base destructor
// 0x005bc2f0. The original has a compiler exception frame, so on return ecx holds the previous head of the
// exception chain (fs:[0]), which a caller reads; eax and edx are what the base destructor leaves.
// FUNCTION: GP4 0x005c43e0
void __cdecl FUN_005c43e0(gp4::Regs* r) {
    Unknown_005c43e0* self = reinterpret_cast<Unknown_005c43e0*>(r->ecx);
    uint32_t edx = r->edx;
    const uint32_t seh = gp4::seh_head();
    if (self->Child2c != 0) {
        reinterpret_cast<Slot_t>(self->Child2c->vtable[7])(self->Child2c, edx);
        if (self->Child2c != 0) {
            edx = static_cast<uint32_t>(
                reinterpret_cast<Delete_t>(self->Child2c->vtable[0])(self->Child2c, 0, 1) >> 32);
        }
        self->Child2c = 0;
    }
    const uint64_t left = reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005bc2f0)(self, edx);
    r->eax = static_cast<uint32_t>(left);
    r->ecx = seh;
    r->edx = static_cast<uint32_t>(left >> 32);
}
GP4_IMPL(0x005c43e0, FUN_005c43e0, "regs(ecx:ptr[0x100]:{*bytes, 0x20:nptr[16]:com=IDirect3DVertexBuffer8, 0x2c:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}}, edx:u32) -> (eax, ecx, edx); gfields={0x00b2e808:ptr[16]:com=IDirect3DDevice8}")
