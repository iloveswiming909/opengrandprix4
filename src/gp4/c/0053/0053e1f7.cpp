#include <gp4/gp4.h>

// `call 0x0053e202 ; call 0x00549e2c ; ret`: shows the type 1 text popup for the definition at esi,
// then runs one menu frame sync. Registers and flags come straight back from the calls. The second
// callee reaches PeekMessageA, so the emulator cannot run it.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053e1f7
void __cdecl Unref_Call53e202ThenFrameSync(gp4::Regs* r) {
    gp4::call_regs(0x0053e202, *r);
    gp4::call_regs(0x00549e2c, *r);
}
GP4_IMPL(0x0053e1f7, Unref_Call53e202ThenFrameSync, "regs(esi:ptr[0x20]:{0:u32{=0xffffffff,0,0x20,0x101},4:u32{=0xffffffff,0,0x20,0x101},8:u32{=0,1}}) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=list_00549db9; gfields={0x00835846:ptr[0x40]:{0:u8{0x41,0x20,0},1:u8{=0x42},2:u8{=0}}, 0x0083584a:ptr[0x40]:{0:u8{0x41,0x20},1:u8{=0}}, 0x00abc07c:u32{=0,1}}; emu=skip:win32 PeekMessageA")
