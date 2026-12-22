#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00527f80
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x5330b5 goes on to read eax).
void __cdecl MenuBg_RemovedLoadBitmapStub_EAX(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00527f80, MenuBg_RemovedLoadBitmapStub_EAX, "regs(eax:u32) -> (eax)")
