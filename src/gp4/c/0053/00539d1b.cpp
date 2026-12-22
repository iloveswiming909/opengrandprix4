#include <gp4/gp4.h>

// Returns edx = 0 (`mov edx, 0; ret`); no flags are touched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00539d1b
void __cdecl MenuItem_NoOp_Handler(gp4::Regs* r) {
    r->edx = 0u;
}
GP4_IMPL(0x00539d1b, MenuItem_NoOp_Handler, "regs() -> (edx)")
