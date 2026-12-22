#include <gp4/gp4.h>

// Clears byte [eax] of the byte table at 0x00866e47 (eax = index in a byte
// register, see the caller 0x004440be).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051fc58
void __cdecl Particles_ClearLoosePartTrackerDone_EAX(gp4::Regs* r) {
    const uint32_t index = r->eax;
    GP4_ARRAY(uint8_t, 0x00866e47)[index] = 0u;
}
GP4_IMPL(0x0051fc58, Particles_ClearLoosePartTrackerDone_EAX, "regs(eax:u32[0..63]) -> ()")
