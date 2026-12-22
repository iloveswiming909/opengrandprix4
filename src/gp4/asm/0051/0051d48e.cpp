#include <gp4/gp4.h>

// Stores al into the byte global at 0x0088fda0 (`mov [0x88fda0], al; ret`).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051d48e
void __cdecl HudText_SetFgColour_AL(gp4::Regs* r) {
    const uint8_t value = static_cast<uint8_t>(r->eax);
    GP4_GLOBAL(uint8_t, 0x0088fda0) = value;
}
GP4_IMPL(0x0051d48e, HudText_SetFgColour_AL, "regs(eax:u32) -> ()")
