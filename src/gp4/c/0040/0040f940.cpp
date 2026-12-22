#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040f940
void __cdecl SessionLoop_EmptyHook_LinkReplay(gp4::Regs*) {
    // pushal/popal preserves all registers and flags. Its saved register
    // bytes are on private stack space discarded before control returns.
}
GP4_IMPL(0x0040f940, SessionLoop_EmptyHook_LinkReplay, "regs() -> ()")
