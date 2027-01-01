#include <gp4/gp4.h>

// `call 0x00548cd7 ; ret`: tail wrapper. The callee is `call 0x00527f80 ; call 0x0053c8af ; ret`: a
// single wait for the front-end screen; the poll reaches the message pump 0x00509b50 (via
// 0x0053d350 / 0x0054a2c3) and so PeekMessageA. Registers and flags come back as the callee leaves
// them.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005335c1
void __cdecl Menu_Op6B_RacePositionsScreen(gp4::Regs* r) {
    gp4::call_regs(0x00548cd7, *r);
}
GP4_IMPL(0x005335c1, Menu_Op6B_RacePositionsScreen, "regs(edx:u32, ebx:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x548cd7")
