#include <gp4/gp4.h>

// `call 0x00546a8c ; ret`: tail wrapper. The callee builds the screen state (0x00548e66, 0x00548e0b,
// 0x00548cec), sets [0x00849781] = 1 and loops on 0x0053c8af, dispatching through a three-entry
// jump table; the poll reaches the message pump 0x00509b50 (via 0x0053d350 / 0x0054a2c3) and so
// PeekMessageA. Registers and flags come back as the callee leaves them.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005335a6
void __cdecl Menu_Op69_SeasonComplete(gp4::Regs* r) {
    gp4::call_regs(0x00546a8c, *r);
}
GP4_IMPL(0x005335a6, Menu_Op69_SeasonComplete, "regs(ebp:u32, edi:u32, esi:u32, edx:u32, ecx:u32, ebx:u32, eax:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x546a8c")
