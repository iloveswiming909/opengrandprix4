#include <gp4/gp4.h>

// Clears the carry flag (`clc; ret`); every other flag is untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531741
void __cdecl GfxDetailStepCheck_Always_CF(gp4::Regs* r) {
    r->eflags &= ~1u;
}
GP4_IMPL(0x00531741, GfxDetailStepCheck_Always_CF, "regs() -> (cf)")
