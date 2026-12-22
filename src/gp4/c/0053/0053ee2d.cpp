#include <gp4/gp4.h>

// Calls the empty routine 0x00531b3f, then stores 0xff into the byte flag at 0x0082ff13.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053ee2d
void __cdecl MenuMouse_SoftCursorSaveBackground_EBX_EAX() {
    gp4::cdecl_<0x00531b3f, void>();
    GP4_GLOBAL(uint8_t, 0x0082ff13) = 0xff;
}
GP4_IMPL(0x0053ee2d, MenuMouse_SoftCursorSaveBackground_EBX_EAX, "cdecl() -> void; globals=fuzz:i32")
