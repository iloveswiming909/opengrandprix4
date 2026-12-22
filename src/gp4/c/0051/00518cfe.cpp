#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00518cfe
void __cdecl SoundChan_SetPan_EmptyStub(gp4::Regs*) {
    // push eax / pop eax / ret: every register and flag is preserved.
}
GP4_IMPL(0x00518cfe, SoundChan_SetPan_EmptyStub, "regs() -> ()")
