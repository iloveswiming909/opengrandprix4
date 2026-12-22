#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040f93d
void __cdecl SessionLoop_EmptyHook_LinkDriving(gp4::Regs*) {
    // pushal/popal leaves every register and flag unchanged. Its register
    // saves are private, deallocated stack bytes rather than caller state.
}
GP4_IMPL(0x0040f93d, SessionLoop_EmptyHook_LinkDriving, "regs() -> ()")
