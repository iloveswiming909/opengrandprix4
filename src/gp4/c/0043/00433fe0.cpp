#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00433fe0
void __cdecl CoreCarEvt_GetRawMaskArrayPtr(gp4::Regs* r) {
    r->eax = 0x0062ff6c;
}
GP4_IMPL(0x00433fe0, CoreCarEvt_GetRawMaskArrayPtr, "regs() -> (eax)")
