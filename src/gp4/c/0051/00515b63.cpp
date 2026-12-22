#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00515b63
// A bare `ret`: every register and flag comes back as the caller passed it (the caller at
// 0x51582d goes on to read eax).
void __cdecl LcdText_DrawTextBlock_Removed_RetStub(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x00515b63, LcdText_DrawTextBlock_Removed_RetStub, "regs(eax:u32) -> (eax)")
