#include <gp4/gp4.h>

// One sim-step phase. The callees see (and 0x0051f849's pushal/popal pass on) the registers the
// caller left, so the registers are threaded through every call.
// FUNCTION: GP4 0x00436458
void __cdecl CoreCarEvt_ExchangeWithAnimPerFrame(gp4::Regs* r) {
    gp4::Regs c = *r;
    if (GP4_GLOBAL(uint8_t, 0x00852d8c) == 0 || (GP4_GLOBAL(uint8_t, 0x00852d98) & 2) == 0) {
        gp4::call_regs(0x00433d8d, c);
        c.eax = GP4_GLOBAL(uint32_t, 0x00603854);
        gp4::call_regs(0x0051f849, c);
        if (GP4_GLOBAL(uint8_t, 0x006f29a1) != 0) {
            gp4::call_regs(0x00434594, c);
            gp4::call_regs(0x004343f3, c);
        }
    }
    if (GP4_GLOBAL(uint8_t, 0x00852d8c) == 0) {
        gp4::call_regs(0x004420b2, c);
    } else {
        gp4::call_regs(0x00434594, c);
        gp4::call_regs(0x0044226c, c);
    }
    gp4::call_regs(0x00432dcf, c);
    gp4::call_regs(0x004340bd, c);
    gp4::call_regs(0x004340d3, c);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebx = c.ebx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x00436458, CoreCarEvt_ExchangeWithAnimPerFrame, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x433d8d+0x51f849+0x434594+0x4343f3+0x44226c+0x4420b2+0x432dcf+0x4340bd+0x4340d3; gfields={0x00852d8c:u8{=0,0,1}, 0x00852d98:u8{=0,1,2}, 0x006f29a1:u8{=0,1}}")
