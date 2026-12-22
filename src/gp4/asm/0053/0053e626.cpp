#include <gp4/gp4.h>

// Stores eax into the dword global at 0x0082fd70 (`mov [0x82fd70], eax; ret`).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053e626
void __cdecl MenuBg_SetBitmapNo_EAX(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x0082fd70) = r->eax;
}
GP4_IMPL(0x0053e626, MenuBg_SetBitmapNo_EAX, "regs(eax:u32) -> ()")
