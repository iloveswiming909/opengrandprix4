#include <gp4/gp4.h>

// mov ebx, [0x00833cc5] ; ret: loads the (unaligned) dword at 0x00833cc5 into ebx.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cc2a
void __cdecl MenuText_GetCursorX_RetEBX(gp4::Regs* r) {
    r->ebx = GP4_GLOBAL(uint32_t, 0x00833cc5);
}
GP4_IMPL(0x0054cc2a, MenuText_GetCursorX_RetEBX, "regs() -> (ebx); globals=fuzz:i32")
