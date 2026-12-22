#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531b27
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x52a7db goes on to read eax).
void __cdecl Gfx2D_RemovedHLineStub_531b27(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00531b27, Gfx2D_RemovedHLineStub_531b27, "regs(eax:u32) -> (eax)")
