#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00513ce1
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x405e79 goes on to read eax).
void __cdecl GameFlow_EmptyHook_RetStub(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00513ce1, GameFlow_EmptyHook_RetStub, "regs(eax:u32) -> (eax)")
