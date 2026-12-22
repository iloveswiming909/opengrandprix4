#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054c8ca
void __cdecl SpeedTest_EmptyCallTarget_PushadPopad(gp4::Regs*) {
    // pushal/popal preserves every register and flag. Its saved register bytes
    // belong to the deallocated callee stack and have no caller-visible effect.
}
GP4_IMPL(0x0054c8ca, SpeedTest_EmptyCallTarget_PushadPopad, "regs() -> ()")
