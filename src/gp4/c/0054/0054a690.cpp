#include <gp4/gp4.h>
#include <gp4/flags.h>

// Advances the 3-bit counter with 0x0054ba6b, marks the link lost (0x0054a3ba), then disconnects
// (0x0054a25d). Registers and flags are those the last call leaves, with CF cleared.
// FUNCTION: GP4 0x0054a690
void __cdecl FUN_0054a690(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0054ba6b, c);
    gp4::call_regs(0x0054a3ba, c);
    gp4::call_regs(0x0054a25d, c);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags & ~static_cast<uint32_t>(gp4::flags::CF));
}
GP4_IMPL(0x0054a690, FUN_0054a690, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=case_0054fd4d+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+list_0054eaf7+links_0054eaf7+tail_0054eb10+keyq_008245c0+state_0054b978+mode_007aafd3; gfields={0x008331b0:u32{=0xffffffff,0,1}, 0x008331b8:u32[0..0x3ff], 0x008331bc:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; emu=skip:win32 PeekMessageA")
