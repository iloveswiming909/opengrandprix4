#include <gp4/gp4.h>

// Opcode handler: runs HotLap_RunSaveLapChoiceMenu_RetEAX (0x00531b41) and returns its eax and flags.
// FUNCTION: GP4 0x00532a1f
void __cdecl FUN_00532a1f(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x00531b41, c);
    *r = c;
}
GP4_IMPL(0x00532a1f, FUN_00532a1f, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846+sel_00531859; gfields={0x007a9124:u32{=0}, 0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}")
