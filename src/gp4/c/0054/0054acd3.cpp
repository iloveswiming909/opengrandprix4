#include <gp4/gp4.h>
#include <gp4/flags.h>

// Start of a "busy section" while link is active. Increments busy depth; if this machine does not
// have control it shows "other machine is busy" on first entry and runs the link/menu frame until
// the section ends (depth becomes 0), then pops the popup and resets menu input. CF=1 when skipped
// (no link, or this machine has control), CF=0 after the busy section ran.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054acd3
void __cdecl NetLink_EnterBusySection_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    uint32_t mode = GP4_GLOBAL(uint8_t, 0x007aafd3);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mode, 0xffu));
    if (mode < 0xffu) {
        c.eflags |= gp4::flags::CF;
        *r = c;
        return;
    }

    const uint32_t prevDepth = GP4_GLOBAL(uint8_t, 0x007aafda);
    GP4_GLOBAL(uint8_t, 0x007aafda) = static_cast<uint8_t>(prevDepth + 1u);

    const uint32_t control = GP4_GLOBAL(uint8_t, 0x007ab1a0);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(control, 0xffu));
    if (control == 0xffu) {
        c.eflags |= gp4::flags::CF;
        *r = c;
        return;
    }

    const uint32_t depth = GP4_GLOBAL(uint8_t, 0x007aafda);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(depth, 1u));
    if (depth == 1u) {
        c.esi = 0x008334a7u;
        c.eax = (c.eax & 0xffffff00u) | 1u;
        gp4::call_regs(0x0054faff, c);
    }

    for (;;) {
        mode = GP4_GLOBAL(uint8_t, 0x007aafd3);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mode, 0xffu));
        if (mode < 0xffu) {
            break;
        }
        gp4::call_regs(0x00509b50, c);
        gp4::call_regs(0x0054a894, c);
        gp4::call_regs(0x0054a2c3, c);
        gp4::call_regs(0x00549e2c, c);
        const uint32_t d = GP4_GLOBAL(uint8_t, 0x007aafda);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(d, 0u));
        if (d == 0u) {
            break;
        }
    }

    gp4::call_regs(0x0054fb87, c);
    gp4::call_regs(0x0053c374, c);
    GP4_GLOBAL(uint8_t, 0x007aafda) = 0u;
    c.eflags &= ~gp4::flags::CF;
    *r = c;
}
GP4_IMPL(0x0054acd3, NetLink_EnterBusySection_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54faff+0x509b50+0x54a894+0x54a2c3+0x549e2c+0x54fb87+0x53c374; gfields={0x007aafd3:u8{=0,0xff,0xff,0xff}, 0x007aafda:u8{=0,0,1,2,0xff}, 0x007ab1a0:u8{=0,0,0xff}}")
