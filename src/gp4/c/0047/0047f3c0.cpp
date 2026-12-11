#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0047f3c0_Item { const uint32_t* Vtable00; };
struct Unknown_0047f3c0 { uint8_t Unknown00[0xc]; Unknown_0047f3c0_Item* Items0c[20]; int32_t Count5c; uint8_t Unknown60[0xa4]; };
#pragma pack(pop)

// Calls virtual method +0x1c (argument 0) on each of the list's child objects, in order.
// Callers read eax (the count, reloaded after each call) and edx (as the last slot call left it).
// FUNCTION: GP4 0x0047f3c0
void __cdecl FUN_0047f3c0(gp4::Regs* r) {
    Unknown_0047f3c0* self = reinterpret_cast<Unknown_0047f3c0*>(r->ecx);
    gp4::Regs c = *r;
    int32_t eax = self->Count5c;
    for (int32_t i = 0; i < eax; ++i) {
        Unknown_0047f3c0_Item* item = self->Items0c[i];
        const uint32_t args[1] = {0};
        c.ecx = reinterpret_cast<uint32_t>(item);
        gp4::call_regs_stdcall(item->Vtable00[7], c, args);
        eax = self->Count5c;
    }
    r->eax = static_cast<uint32_t>(eax);
    r->edx = c.edx;
}
GP4_IMPL(0x0047f3c0, FUN_0047f3c0, "regs(ecx:ptr[0x68]:layout=list_0047f3a0, edx:u32) -> (eax, edx)")
