#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054d6f4
void __cdecl MenuText_RemovedTextSizeStub_54d6f4(gp4::Regs*) {
    // push edx / push esi / pop esi / pop edx / ret: every register and flag is preserved.
}
GP4_IMPL(0x0054d6f4, MenuText_RemovedTextSizeStub_54d6f4, "regs() -> ()")
