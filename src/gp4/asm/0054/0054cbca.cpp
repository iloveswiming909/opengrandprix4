#include <gp4/gp4.h>

// Stores ebx at the (unaligned) dword 0x00833cc5 (`mov [0x833cc5], ebx; ret`).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cbca
void __cdecl MenuText_SetCursorX_EBX(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00833cc5) = r->ebx;
}
GP4_IMPL(0x0054cbca, MenuText_SetCursorX_EBX, "regs(ebx:u32) -> ()")
