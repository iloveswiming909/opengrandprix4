#include <gp4/gp4.h>
#include <gp4/flags.h>

// `pushal`; tests the device bitmap with 0x00531847 (CF = selected bit). When it is set runs
// 0x00531803, 0x00477d70, 0x005303f7 and 0x004781b0 with the registers flowing from call to call.
// `popal` restores the registers but not the flags, which stay those of the last flag writer.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053162a
void __cdecl GfxDetail_RebuildAutoProfileAndApply(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x00531847, c);
    if (c.eflags & gp4::CF) {
        gp4::call_regs(0x00531803, c);
        gp4::call_regs(0x00477d70, c);
        gp4::call_regs(0x005303f7, c);
        gp4::call_regs(0x004781b0, c);
    }
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0053162a, GfxDetail_RebuildAutoProfileAndApply, "regs() -> (cf, pf, af, zf, sf, of); globals=layout=cb_00531648+bits_007ad844+sel_00531859+rsrec_007ad638; gfields={0x00ae673c:u32[0..4], 0x0066b9b0:i32[0..3], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], 0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, 0x00a4a2d0:i32, 0x00a709a8*15/4:i32, 0x0065f038*7/4:i32, 0x00a69538:i32, 0x009fa948*20/4:i32{0,1}, 0x009fa9e0*3/4:i32{0,1}, 0x008339ae:u8{=0,1,2}, 0x00a662bc*286/4:i32, 0x00a662b8:u32{=0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, 0x00a4a2e0*8/4:u32, 0x007ad824:u8{=0,1,2,3}, 0x007ad825:u8{=0,1,2,3}, 0x007ad826:u8{=0,1,2,3,4}, 0x007ad827:u8, 0x007ad828:u8{=0,1,2,3,255}, 0x007ad829:u8{=0,1,2,3,255}, 0x007ad82a:u8, 0x007ad82b:u8{=0,1,2,3}, 0x007ad82c:u8, 0x007ad82d:u8{=0,1,2,3}, 0x007ad82e:u8{=0,1,2,3,4,5}}; maxinsn=100000000; wall=3600")
