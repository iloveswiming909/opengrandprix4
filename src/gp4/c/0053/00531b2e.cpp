#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531b2e
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x52a8c3 goes on to read eax).
void __cdecl Gfx2D_RemovedFillRectStub_531b2e(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00531b2e, Gfx2D_RemovedFillRectStub_531b2e, "regs(eax:u32) -> (eax)")
