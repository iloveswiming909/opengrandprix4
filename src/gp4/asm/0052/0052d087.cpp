#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws one entry row for the menu record at esi (words +4, +6, +8, +0xa: x0, y0, x1, y1; byte +0xc:
// item number; dword +0xe: pointer into g_abEntry_CarIdWithFlags; bit 4 of +0x1f hides it). The row is
// added to the copy rectangles, the focused item gets draw colour 0x4100, the entry is passed to
// 0x004fe9a0, and the race number is printed when the slot status is 1. pushal/popal keeps every
// register; the flags are those of the final colour setter.
// FUNCTION: GP4 0x0052d087
void __cdecl FUN_0052d087(gp4::Regs* r) {
    const uint32_t rec = r->esi;
    const uint32_t hidden = GP4_FIELD(uint8_t, rec, 0x1f) & 0x10u;
    if (hidden != 0u) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(static_cast<uint8_t>(hidden)));
        return;
    }

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.ebx = GP4_FIELD(uint16_t, rec, 4);
    c.eax = GP4_FIELD(uint16_t, rec, 6);
    c.ebp = GP4_FIELD(uint16_t, rec, 8);
    c.ecx = GP4_FIELD(uint16_t, rec, 0xa);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b3d, c);

    const uint8_t item = GP4_FIELD(uint8_t, rec, 0xc);
    if (item == GP4_GLOBAL(uint8_t, 0x0082fd45)) {
        const uint32_t saved = c.eax;
        c.eax = 0x4100u;
        gp4::call_regs(0x00531af4, c);
        c.eax = saved;
        gp4::call_regs(0x00531b2b, c);
    }
    gp4::call_regs(0x0054d70a, c);

    c.ebx = (c.ebx + c.ebp) >> 1;
    const uint32_t entry = GP4_FIELD(uint32_t, rec, 0xe);
    c.ecx = entry;
    {
        gp4::Regs d = c;
        const uint32_t index = entry - 0x007c2a48u;
        d.eax = (index & 0xffffff00u) | GP4_FIELD(uint8_t, entry, 0);
        const uint32_t args[2] = { d.eax, index };
        gp4::call_regs_stdcall(0x004fe9a0, d, args);
    }

    c.eax = 0x7fffu;
    if ((GP4_FIELD(uint8_t, entry, 0) & 0x80u) != 0u) c.eax = 0x7e00u;
    if ((GP4_FIELD(uint8_t, entry, 0) & 0x40u) != 0u) c.eax = 0x5298u;
    gp4::call_regs(0x0054cc96, c);

    c.ecx -= 0x007c2a48u;
    if (GP4_FIELD(uint8_t, c.ecx, 0x007c2a74) == 1u) {
        c.eax = GP4_FIELD(uint8_t, c.ecx, 0x007c2a5e);
        c.edi = 0x00823100u;
        gp4::call_regs(0x0054dac1, c);
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d707, c);
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d211, c);
    }
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0052d087, FUN_0052d087, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32, esi:ptr[0x28]:{4:u16,6:u16,8:u16,0xa:u16,0xc:u8{0,1},0xe:u32{=0x007c2a48,0x007c2a49,0x007c2a50,0x007c2a5d},0x1f:u8{0,1,0,0x10}}) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+pool_00549db9+textout_0054d211+gadgets_00b3d52c; gfields={0x0082fd45:u8{0,1}, 0x00aa2d48:u32, 0x00aa357c:u32, 0x007c2a48*22/1:u8{0,1,0x41,0x80,0xc5,7}, 0x007c2a5e*22/1:u8, 0x007c2a74*22/1:u8{0,1,1}, 0x00822248:i32{=0,100,0x4000,0x8000,0x10000,0x10100}, 0x007ad898:u32{=4,4,4,0,3}, 0x00b2dd0c:nptr[0x2800]:{0x26c8:u32{=0}}, 0x00669fa0*22/4:u32{=0,1,2,3,0x7aa}, 0x00669ff8*22/4:u32{=0,1,2,3,0x13df}, 0x0066a050*22/4:u32{=0,1,2,3,0xec6}}")
