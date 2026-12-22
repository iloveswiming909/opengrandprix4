#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051b040
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x51bf1f goes on to read eax).
void __cdecl PalHsv_SelfTestStoreRgb_RetStub(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x0051b040, PalHsv_SelfTestStoreRgb_RetStub, "regs(eax:u32) -> (eax)")
