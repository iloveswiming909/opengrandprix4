#include <gp4/gp4.h>

// Applies the current resolution/profile settings, recalculates the memory
// block sizes and the time step, runs the graphics-calibration test replay
// (menu opcode 0x23, measured frame time left at 0x007a8df0) and calls the
// C++ cleanup/debug routine 0x00500e50 with argument 0. EAX, ECX and EDX
// flow from call to call and are the values 0x00500e50 leaves behind;
// callers read ECX (for the frame-time clamp) and EDX after the call.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052fc9e
void __cdecl GfxCalib_ApplySettingsAndRunTest(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x00530774, c);
    gp4::call_regs(0x0053162a, c);
    gp4::call_regs(0x00538a96, c);
    gp4::call_regs(0x00530012, c);
    gp4::call_regs(0x005134c4, c);
    const uint32_t args[1] = {0u};
    gp4::call_regs_stdcall(0x00500e50, c, args);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0052fc9e, GfxCalib_ApplySettingsAndRunTest, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); maxinsn=16000000; wall=1200; globals=fuzz:i32+layout=cb_00531648+bits_007ad844+sel_00531859+rsrec_007ad638+script_all_00835846+surfcopy_00549d55+items_0054d7c0; gfields={0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00a662b8:u32{=0,1,1,1}, 0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{0xb80:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}}")
