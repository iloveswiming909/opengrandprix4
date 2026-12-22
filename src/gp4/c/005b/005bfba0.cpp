#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry_005bfba0 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    uint32_t Value14;
    uint32_t Value18;
};
struct Widget_005bfba0 {
    uint8_t Unknown00[0x78];
    uint32_t Colour78;
    uint8_t Unknown7c[0xbc];
    uint32_t Value138;
    uint8_t Unknown13c[0x10];
    Entry_005bfba0* Selected14c;
};
#pragma pack(pop)

// Clears the selected entry at +0x14c: restyles it through 0x005cf650 (list at +0xf4) and returns its
// id; with no selection returns 0. Regs routine: callers read eax, ecx and edx as left here.
// FUNCTION: GP4 0x005bfba0
void __cdecl MenuEntry_ClearSelected(gp4::Regs* r) {
    Widget_005bfba0* self = (Widget_005bfba0*)r->ecx;
    Entry_005bfba0* entry = self->Selected14c;
    r->eax = 0;
    r->ecx = (uint32_t)(uintptr_t)entry;
    if (entry != nullptr) {
        uint32_t id = entry->Id00;
        r->eax = entry->Value18;
        r->edx = self->Colour78;
        r->ecx = (uint32_t)(uintptr_t)self + 0xf4;
        const uint32_t args[4] = {entry->Value14, entry->Value18, self->Colour78, self->Value138};
        gp4::call_regs_stdcall(0x005cf650, *r, args);
        r->eax = id;
    }
    self->Selected14c = nullptr;
}
GP4_IMPL(0x005bfba0, MenuEntry_ClearSelected, "regs(ecx:ptr[0x160]:{0x14c:nptr[0x20]:{0:u32, 0x14:u32{=1,2,3}, 0x18:u32}, 0xfc:nptr[0x60]:{0:u32{=1,2}, 0x50:nptr[0x60]:{0:u32{=1,2}, 0x50:nptr[0x60]:{0:u32{=1,2}, 0x50:u32{=0}}}}}, edx:u32) -> (eax, ecx, edx); pop=0")
