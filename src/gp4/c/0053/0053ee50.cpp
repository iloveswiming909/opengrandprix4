#include <gp4/gp4.h>

// Loads the (unaligned) dword at 0x0082ff0f into edx, then calls the empty routine 0x00531b32.
// Flags are untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053ee50
void __cdecl MenuMouse_SoftCursorDraw_EBX_EAX(gp4::Regs* r) {
    r->edx = GP4_GLOBAL(uint32_t, 0x0082ff0f);
    gp4::cdecl_<0x00531b32, void>();
}
GP4_IMPL(0x0053ee50, MenuMouse_SoftCursorDraw_EBX_EAX, "regs() -> (edx); globals=fuzz:i32")
