#include <gp4/gp4.h>

// Sets the carry flag (`stc; ret`); every other flag is untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00527d03
void __cdecl BmpBank_OpenArchiveFile_RemovedStub_RetCF(gp4::Regs* r) {
    r->eflags |= 1u;
}
GP4_IMPL(0x00527d03, BmpBank_OpenArchiveFile_RemovedStub_RetCF, "regs() -> (cf)")
