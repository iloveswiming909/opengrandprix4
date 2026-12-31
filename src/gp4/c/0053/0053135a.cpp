#include <gp4/gp4.h>
#include <gp4/flags.h>

// Device-record gate followed by a screen run: 0x00531381 (CF = 1 exits at once). Otherwise
// eax = 0x2de is passed to the bare `ret` 0x00527f80, esi = the record 0x008272f3 goes to the screen
// runner 0x0053c8c8, and when that returns eax == 0 the pushal/popal routine 0x005313ed runs.
// Registers and flags thread through the callees.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053135a
void __cdecl GfxCalib_PromptIfCurrentModeUncalibrated(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x00531381, c);
    if ((c.eflags & gp4::CF) == 0u) {
        c.eax = 0x2deu;
        gp4::call_regs(0x00527f80, c);
        c.esi = 0x008272f3u;
        gp4::call_regs(0x0053c8c8, c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
        if (c.eax == 0u) {
            gp4::call_regs(0x005313ed, c);
        }
    }
    *r = c;
}
GP4_IMPL(0x0053135a, GfxCalib_PromptIfCurrentModeUncalibrated, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=cb_00531648+bits_007ad844+sel_00531859+flag_007ab020+mask6_00531381+rsrec_007ad638+script_all_00835846+surfcopy_00549d55+items_0054d7c0+pool_005389b9; gfields={0x007aafd3:u8{=0}, 0x007ab020:u8{=0,0,0,0,0,1}, 0x007ad848:u32{=0xffffffff}, 0x007ad87c:u32{=0}, 0x00827174:u32{=0}, 0x007a97a4:u32{=0,1,2}, 0x00827165*3/0x3c:u8{=0,1,2,3}, 0x00827166*3/0x3c:u8{=0,0,0,2,1}, 0x008272f7:u32{=0xffffffff,0,1}, 0x008272ff:u32[0..0x3ff], 0x00827303:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00a662b8:u32{=0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00829704:u32{=0xfffffffe}, 0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{0xb80:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}}; maxinsn=100000000; wall=3600")
