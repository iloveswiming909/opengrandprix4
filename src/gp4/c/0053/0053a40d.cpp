#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws a menu item (esi) with a slider bar and the mean of the record words +4/+8: the colour is
// 0x7fff, or 0x5298 when bit 5 of the flag byte [esi + 0x1f] is set; the value is left out when bit 4
// is set. A value of 0 shows the text id 0x0d instead of the number (after gp4-decomp's note, deoka31).
// pushal/popal restore every register; the flags are those the last callee leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053a40d
void __cdecl MenuDraw_SliderWithNumberOrText0D(gp4::Regs* r) {
    const uint32_t record = r->esi;
    const uint32_t bits = GP4_FIELD(uint8_t, record, 0x1f);

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0u;
    gp4::call_regs(0x0054cb71, c);

    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(bits & 0x20u));
    c.eax = (bits & 0x20u) != 0u ? 0x5298u : 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    gp4::call_regs(0x0053a805, c);

    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(bits & 0x10u));
    if ((bits & 0x10u) == 0u) {
        c.ebp = GP4_FIELD(uint16_t, record, 8);
        const uint32_t mean = (GP4_FIELD(uint16_t, record, 4) + c.ebp) >> 1;
        c.ebx = GP4_FIELD(uint32_t, record, 0xe);
        gp4::call_regs(0x00539944, c);
        c.edi = 0x00823100u;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
        if (c.eax == 0u) {
            c.esi = 0xdu;
            gp4::call_regs(0x0054d798, c);
        } else {
            c.ebx &= ~0xff00u;
            gp4::call_regs(0x0054dad5, c);
            c.esi = GP4_FIELD(uint32_t, record, 0x12);
            gp4::call_regs(0x0054d798, c);
        }
        c.ebx = mean;
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d707, c);
        gp4::call_regs(0x0054d211, c);
    }
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);

    r->eflags = c.eflags;
}
GP4_IMPL(0x0053a40d, MenuDraw_SliderWithNumberOrText0D, "regs(ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:{4:u16,8:u16,0xe:ptr[8]:bytes,0x12:u32[0..0xc3f],0x1f:u8{=0,0x10,0x20,0x30,0x80,0x90,0xa0,0xb0}}) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+pool_00549db9+textout_0054d211+script_all_00835846; gfields={0x00822248:i32{=0,100,0x4000,0x8000,0x10000,0x10100}}")
