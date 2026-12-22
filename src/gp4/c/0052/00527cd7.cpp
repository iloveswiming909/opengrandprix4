#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00527cd7
// Sets the carry flag (`stc; ret`); every other flag and register is untouched.
void __cdecl BmpBank_Init_RemovedStub_RetCF(gp4::Regs* r) {
    r->eflags |= 1u;
}
GP4_IMPL(0x00527cd7, BmpBank_Init_RemovedStub_RetCF, "regs() -> (cf)")
