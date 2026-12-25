#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005be2f0 {
    uint8_t Unknown00[0x140];
    uint32_t Value140;
    uint8_t Unknown144[0x5c4 - 0x144];
    uint32_t Value5c4;
};
#pragma pack(pop)

// Stores the first stack argument at +0x140 and the second at +0x5c4 (`ret 8`).
// The original leaves the two values in eax and edx, and a caller reads edx afterwards.
// FUNCTION: GP4 0x005be2f0
void __cdecl FUN_005be2f0(gp4::Regs* r, uint32_t first, uint32_t second) {
    Unknown_005be2f0* self = reinterpret_cast<Unknown_005be2f0*>(r->ecx);
    r->eax = first;
    r->edx = second;
    self->Value140 = r->eax;
    self->Value5c4 = r->edx;
}
GP4_IMPL(0x005be2f0, FUN_005be2f0, "regs(ecx:ptr[0x5c8]:bytes, arg0:u32, arg1:u32) -> (eax, edx); pop=8")
