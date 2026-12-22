#include <gp4/gp4.h>

// Stores al into the byte global at 0x0088fd9f (`mov [0x88fd9f], al; ret`).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051d494
void __cdecl HudText_SetBgColour_AL(gp4::Regs* r) {
    const uint8_t value = static_cast<uint8_t>(r->eax);
    GP4_GLOBAL(uint8_t, 0x0088fd9f) = value;
}
GP4_IMPL(0x0051d494, HudText_SetBgColour_AL, "regs(eax:u32) -> ()")
