#include <gp4/gp4.h>

// Stores 0xff into the byte flag at 0x007a9794; registers and flags are untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053edda
void __cdecl MenuMouse_SetMouseAvailable(gp4::Regs*) {
    GP4_GLOBAL(uint8_t, 0x007a9794) = 0xff;
}
GP4_IMPL(0x0053edda, MenuMouse_SetMouseAvailable, "regs() -> ()")
