#include <gp4/gp4.h>

// Stores value * [0x00b1bf80] at 0x00831564, then runs the no-op hook 0x0054633d. The original saves
// and restores eax around the body (push eax ... pop eax), so no register is changed: the caller can
// read eax after the call and finds the value it had on entry.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005462f4
void __cdecl Print_SetCursorRow_Stack(gp4::Regs* r, int32_t value) {
    const uint32_t cursorY = static_cast<uint32_t>(value) * GP4_GLOBAL(uint32_t, 0x00b1bf80);
    GP4_GLOBAL(int32_t, 0x00831564) = static_cast<int32_t>(cursorY);
    gp4::Regs hook = *r;
    hook.eax = cursorY;
    gp4::call_regs(0x0054633d, hook);
}
GP4_IMPL(0x005462f4, Print_SetCursorRow_Stack, "regs(eax:u32, arg0:i32) -> (eax); pop=4; globals=fuzz:i32")
