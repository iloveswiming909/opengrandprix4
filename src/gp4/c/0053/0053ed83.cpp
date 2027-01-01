#include <gp4/gp4.h>
#include <gp4/flags.h>

static __declspec(noinline) uint32_t codeAddr(uint32_t base, uint32_t offset) {
    return base + offset;
}

// FUNCTION: GP4 0x0053ed83
void __cdecl Sound_AskAutoConfigureIfNeeded(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    gp4::call_regs(0x00509ca0, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xbu));
    if (c.eax != 0xbu) {
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 9u));
        if (c.eax != 9u) {
            *r = c;
            return;
        }
    }
    c.eax = 0x321;
    gp4::call_regs(0x00527f80, c);
    c.esi = codeAddr(0x0053ed00u, 0x15u);
    gp4::call_regs(0x0053c8c8, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
    if (c.eax == 0) {
        c.esi = codeAddr(0x0053ed00u, 0x09u);
        c.eax = (c.eax & 0xffffff00u) | 1u;
        gp4::call_regs(0x0054faff, c);
        gp4::call_regs(0x00509d80, c);
        gp4::call_regs(0x0054fb87, c);
        GP4_GLOBAL(uint8_t, 0x0082fd6c) = 0;
    } else {
        c.esi = codeAddr(0x0053ed00u, 0x29u);
        gp4::call_regs(0x0053c8c8, c);
    }
    *r = c;
}
GP4_IMPL(0x0053ed83, Sound_AskAutoConfigureIfNeeded,
    "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=case_0054fd4d+list_00549db9+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70; gfields={0x00b1d3d8:ptr[0x10]:{4:ptr[0x240]:{0x238:nptr[0x290]:{*bytes, 0:ptr[0x140]:{0x2c:u32{=0x005a8270}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a8270}, 0x80:u32{=0x005a8270}, 0x84:u32{=0x005a8350}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}, 0xac:u32{=0x005ae580}, 0xbc:u32{=0x005cb680}}, 0x1a4:u32{=0,1,1,1}, 0x274:u8{=0,1}}}}, 0x00a562e9:u8{=0}, 0x0083586a:ptr[64]:layout=msgtxt_00536920, 0x0083586e:ptr[64]:layout=msgtxt_00536920, 0x00837066:ptr[64]:layout=msgtxt_00536920, 0x008384b6:ptr[64]:layout=msgtxt_00536920, 0x008384ba:ptr[64]:layout=msgtxt_00536920, 0x008384be:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; env=dsound:usable+tick:wide; cases=8; maxinsn=8000000; wall=600")