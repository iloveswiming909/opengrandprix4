#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040f93a
void __cdecl SessionLoop_EmptyHook_Replay(gp4::Regs*) {
    // pushal/popal restores every register without changing flags. The saved
    // register bytes occupy private stack space deallocated before return.
}
GP4_IMPL(0x0040f93a, SessionLoop_EmptyHook_Replay, "regs() -> ()")
