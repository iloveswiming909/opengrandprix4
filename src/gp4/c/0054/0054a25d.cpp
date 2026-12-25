#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054a25d
// `call 0x0054aec8 ; call 0x005ae990 ; ret`: drops the link and shows the message, then an
// empty hook. Registers and flags come straight back from the calls.
void __cdecl NetLink_DisconnectAndShowMessage_PlusEmptyHook(gp4::Regs* r) {
    gp4::call_regs(0x0054aec8, *r);
    gp4::call_regs(0x005ae990, *r);
}
GP4_IMPL(0x0054a25d, NetLink_DisconnectAndShowMessage_PlusEmptyHook, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846; gfields={0x00a562e9:u8{=0}, 0x007ab4b4:u32{=0,2}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}")
