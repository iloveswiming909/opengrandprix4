#include <gp4/gp4.h>

// Forwards to Savegame_MenuSave_LocalOrLinked. The registers pass through.
// FUNCTION: GP4 0x00532424
void __cdecl FUN_00532424(gp4::Regs* r) {
    GP4_GLOBAL(uint8_t, 0x008293fc) = 0x0;  // g_bSaveHdr_InSessionFlag
    gp4::call_regs(0x00535afe, *r);  // Savegame_MenuSave_LocalOrLinked
}
GP4_IMPL(0x00532424, FUN_00532424, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x52e1bc+0x53c8c8+0x54ad3c+0x54acd3+0x54b6be+0x54b6d5+0x54adb1; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8}")
