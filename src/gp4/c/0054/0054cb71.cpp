#include <gp4/gp4.h>

// push eax; push esi; push edi; pop edi; pop esi; pop eax; ret
// Saves and restores three registers: no effect on registers, flags or memory.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cb71
void __cdecl MenuText_RemovedModeStub_EAX(gp4::Regs* r) {
    (void)r;
}
GP4_IMPL(0x0054cb71, MenuText_RemovedModeStub_EAX, "regs() -> ()")
