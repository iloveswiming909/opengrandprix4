#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531b3b
// A bare `ret`: every register and flag comes back as the caller passed it (the frame-cell caller
// 0x0052822a goes on to read edx, its cell pointer, after the call).
void __cdecl Gfx2D_RemovedBitmapStub_531b3b(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00531b3b, Gfx2D_RemovedBitmapStub_531b3b, "regs(edx:u32) -> (edx)")
