#include <gp4/gp4.h>

// Copies the dword at 0x00838e50 to the (unaligned) global at 0x00833cc5; eax keeps the value.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054d2d2
void __cdecl MenuTextCtrl_Op0C_XToLeftMargin(gp4::Regs* r) {
    const uint32_t value = GP4_GLOBAL(uint32_t, 0x00838e50);
    GP4_GLOBAL(uint32_t, 0x00833cc5) = value;
    r->eax = value;
}
GP4_IMPL(0x0054d2d2, MenuTextCtrl_Op0C_XToLeftMargin, "regs() -> (eax); globals=fuzz:i32")
