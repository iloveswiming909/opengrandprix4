#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054d70a
// A bare `ret`: every register and flag comes back as the caller passed it (the callers at
// 0x52aa3f.. go on to read eax).
void __cdecl MenuText_RemovedRetStub_54d70a(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x0054d70a, MenuText_RemovedRetStub_54d70a, "regs(eax:u32) -> (eax)")
