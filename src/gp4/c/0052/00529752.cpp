#include <gp4/gp4.h>

// Draws a spring slider item (esi): the slider bar, then the item's value with a "0" and the unit text
// (id at +0x12) appended. The original wraps it in pushal/popal, so only the flags change.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00529752
void __cdecl CarSetupAdv_SpringSlider_Draw_x10LbIn(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.eax = 0u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    gp4::call_regs(0x0053a805, c);
    c.ebx = GP4_FIELD(uint16_t, r->esi, 4);
    c.ebp = GP4_FIELD(uint16_t, r->esi, 8);
    const uint32_t middle = (c.ebx + c.ebp) >> 1;
    c.ebx = GP4_FIELD(uint32_t, c.esi, 0xe);
    gp4::call_regs(0x00539944, c);
    c.edi = 0x00823100u;
    c.ebx &= 0xffff00ffu;
    gp4::call_regs(0x0054dad5, c);
    c.eax = (c.eax & 0xffffff00u) | 0x30u;
    GP4_FIELD(uint8_t, c.edi, 0) = 0x30;
    c.edi += 1u;
    c.esi = GP4_FIELD(uint32_t, c.esi, 0x12);
    gp4::call_regs(0x0054d798, c);
    c.ebx = middle;
    c.esi = 0x00823100u;
    gp4::cdecl_<0x0054d707, void>();
    gp4::call_regs(0x0054d211, c);
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);
    r->eflags = c.eflags;
}
GP4_IMPL(0x00529752, CarSetupAdv_SpringSlider_Draw_x10LbIn, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32, esi:ptr[0x40]:layout=rec_005297ba+item_0053a393) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_0054d798+textout_0054d211")
