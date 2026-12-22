#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531b34
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x54d173 goes on to read eax).
void __cdecl Gfx2D_RemovedGraphicSizeStub_531b34_EDX(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00531b34, Gfx2D_RemovedGraphicSizeStub_531b34_EDX, "regs(eax:u32) -> (eax)")
