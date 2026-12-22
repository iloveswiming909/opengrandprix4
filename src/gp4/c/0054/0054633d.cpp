#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054633d
void __cdecl Print_CursorMovedHook_EmptyStub(gp4::Regs*) {
    // push eax / push ebx / pop ebx / pop eax / ret: every register and flag is preserved.
}
GP4_IMPL(0x0054633d, Print_CursorMovedHook_EmptyStub, "regs() -> ()")
