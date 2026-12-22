#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531b2b
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x53b850 goes on to read eax).
void __cdecl Gfx2D_RemovedRetStub_531b2b(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00531b2b, Gfx2D_RemovedRetStub_531b2b, "regs(eax:u32) -> (eax)")
