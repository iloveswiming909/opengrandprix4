#include <gp4/gp4.h>

// `pushfw ; push eax ; <compare chain> ; pop eax ; popfw ; ret` (66 9c .. 66 9d): the chain only
// compares the word at 0x006f3c80 and the dwords 0x00874fb4, 0x006f2c04 and 0x00679d30; eax and
// the low 16 flag bits (every arithmetic flag) are restored by the pops, so no register, flag or
// memory changes. The reads are dead (lead shape exemption), so the body is empty.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00551f83
void __cdecl RemovedCheck_FocusCarTest_NoEffect_Unreferenced(gp4::Regs*) {
}
GP4_IMPL(0x00551f83, RemovedCheck_FocusCarTest_NoEffect_Unreferenced, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
