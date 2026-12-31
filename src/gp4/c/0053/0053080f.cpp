#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu setup pass: marks the slot records (0x0053090c), loads gconfig.txt (0x00530931) and runs the
// confirmation menu loop (0x0053081f, which waits through the menu runner and the message pump). The
// registers and flags carry from one call to the next; everything comes back from the last one.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053080f
void __cdecl Menu_Op7C_GfxCalib_LoadGconfigAndPrompt(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0053090c, c);
    gp4::call_regs(0x00530931, c);
    gp4::call_regs(0x0053081f, c);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0053080f, Menu_Op7C_GfxCalib_LoadGconfigAndPrompt, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=count_007a97a4+upper_00833d18+lower_00833e18+pool_005389b9+cb_00531648+bits_007ad844+sel_00531859+rsrec_007ad638+script_all_00835846+surfcopy_00549d55+items_0054d7c0; gfields={0x008272bb:u32{=0x00822300}, 0x008272c3:i32{=0,5,0x20,0x100}, 0x008272c7:i32{=0,5,0x20}, 0x008272cb:i32{=0x20,0x100,0x1000}, 0x008272d6:u8{=0,0xff}, 0x008272d7:u8{=0,0xff}, 0x008272d8:u8{=0,1,2,3,4,5,6,0xff}, 0x0081ea40:u32{=0,0,1}, 0x007aafd3:u8{=0,1,2}, 0x007a97a4:u32{=0,1,2}, 0x007ad848:u32{=0,0xffffffff}, 0x007ad87c:u32{=0,1,2,3}, 0x00838786*8/4:ptr[0x40]:{0:u8{=0x41,0x42}, 1:u8{=0}}, 0x0082724b*2/8:ptr[2]:u8{=0x61,0x62}, 0x0082724f*2/8:u32{=1,2,3,4,4}, 0x00a562e9:u8{=0}, 0x008293ec:u32{=0xffffffff,0,1}, 0x008293f4:u32[0..0x3ff], 0x008293f8:u32[0..0x3ff], 0x008272e3:u32{=0xffffffff,0,1}, 0x008272eb:u32[0..0x3ff], 0x008272ef:u32[0..0x3ff], 0x0082730b:u32{=0xffffffff,0,1}, 0x00827313:u32[0..0x3ff], 0x00827317:u32[0..0x3ff], 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00a662b8:u32{=0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00829704:u32{=0xfffffffe}, 0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{0xb80:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}}; files={gconfig.txt:text[1..6]{[A]~aa~128~0~#~1~#|[B]~ab~#~#|[A]~ba~128~2~#|[B]~bb~0~#|#}}; maxinsn=100000000; wall=3600")
