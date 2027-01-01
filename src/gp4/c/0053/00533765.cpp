#include <gp4/gp4.h>

// Menu opcode 7Ch: forwarder to the graphics-calibration setup pass. The input domain is the
// coherent already-calibrated path: gconfig.txt contains one device section whose name is the
// string-table entry 0xbd0, and the status word is "good". The pass therefore loads the file and
// returns before the interactive calibration/menu pump. The forwarder itself has no branches; the
// menu path belongs to 0x0053080f/0x0053081f.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00533765
void __cdecl Menu_Op7C_GfxCalibPrompt(gp4::Regs* r) {
    gp4::Regs call = *r;
    call.st_in = 0;
    call.st_out = 0;
    call.st_xin_mask = 0;
    call.st_xout_mask = 0;
    gp4::call_regs(0x0053080f, call);
    *r = call;
}
GP4_IMPL(0x00533765, Menu_Op7C_GfxCalibPrompt, "regs() -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=count_007a97a4+upper_00833d18+lower_00833e18+pool_005389b9+surfcopy_00549d55; gfields={0x008272bb:u32{=0x00822300}, 0x008272c3:u32{=0}, 0x008272c7:u32{=1}, 0x008272cb:u32{=0xdfe}, 0x008272d6:u8{=0}, 0x008272d7:u8{=0}, 0x008272d8:u8{=1}, 0x0081ea40:u32{=0,0,1}, 0x007aafd3:u8{=0,1,2}, 0x00838786:ptr[0x10]:{0:u8{=0x64}, 1:u8{=0x65}, 2:u8{=0x76}, 3:u8{=0x30}, 4:u8{=0}}, 0x008293ec:u32{=0xffffffff,0,1}, 0x008293f4:u32[0..0x3ff], 0x008293f8:u32[0..0x3ff]}; files={gconfig.txt!:buf[12]:{0:u8{=0x5b}, 1:u8{=0x64}, 2:u8{=0x65}, 3:u8{=0x76}, 4:u8{=0x30}, 5:u8{=0x5d}, 6:u8{=0x20}, 7:u8{=0x67}, 8:u8{=0x6f}, 9:u8{=0x6f}, 10:u8{=0x64}, 11:u8{=0x0a}}}; cases=8")
