#include <gp4/gp4.h>

// `call 0x005468bb ; ret`: tail wrapper. The callee builds the screen state (0x00548e66, 0x00548e0b,
// 0x00548cec), sets [0x0084954f] = 1 and loops on 0x0053c8af, dispatching through a three-entry
// jump table; the poll reaches the message pump 0x00509b50 (via 0x0053d350 / 0x0054a2c3) and so
// PeekMessageA. Registers and flags come back as the callee leaves them.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053350f
void __cdecl Menu_Op67_ShowChampionship(gp4::Regs* r) {
    gp4::call_regs(0x005468bb, *r);
}
GP4_IMPL(0x0053350f, Menu_Op67_ShowChampionship, "regs(ebp:u32, edi:u32, esi:u32, edx:u32, ecx:u32, ebx:u32, eax:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x5468bb")
