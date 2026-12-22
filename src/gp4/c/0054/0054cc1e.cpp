#include <gp4/gp4.h>

// Loads the (unaligned) dword at 0x00833cc5 into ebx and the dword at 0x00833cc9 into eax.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cc1e
void __cdecl MenuText_GetCursorXY_RetEBX_EAX(gp4::Regs* r) {
    r->ebx = GP4_GLOBAL(uint32_t, 0x00833cc5);
    r->eax = GP4_GLOBAL(uint32_t, 0x00833cc9);
}
GP4_IMPL(0x0054cc1e, MenuText_GetCursorXY_RetEBX_EAX, "regs() -> (eax, ebx); globals=fuzz:i32")
