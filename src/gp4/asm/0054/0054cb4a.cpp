#include <gp4/gp4.h>

// Stores al into the byte global at 0x00833cf3 (`mov [0x833cf3], al; ret`).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cb4a
void __cdecl MenuText_SetModeByte_AL_NoReader(gp4::Regs* r) {
    const uint8_t value = static_cast<uint8_t>(r->eax);
    GP4_GLOBAL(uint8_t, 0x00833cf3) = value;
}
GP4_IMPL(0x0054cb4a, MenuText_SetModeByte_AL_NoReader, "regs(eax:u32) -> ()")
