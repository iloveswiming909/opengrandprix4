#include <gp4/gp4.h>

// Loads esi from the (unaligned) dword at 0x0082ff0f (`mov esi, [0x82ff0f]; ret`); flags untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053ee49
void __cdecl MenuMouse_GetSoftCursorGraphic_RetESI(gp4::Regs* r) {
    r->esi = GP4_GLOBAL(uint32_t, 0x0082ff0f);
}
GP4_IMPL(0x0053ee49, MenuMouse_GetSoftCursorGraphic_RetESI, "regs() -> (esi); globals=fuzz:i32")
