#include <gp4/gp4.h>
#include <gp4/flags.h>

// "Disconnect - This will end the link." question (Cancel / Disconnect). AL at entry is the machine
// that controls the box. The dialog flags, barrier phase and control flag are saved around the box.
// Disconnect (al != 0 from the box): idle packet, resend, wait, disconnect; CF = 1. Cancel: CF = 0.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0054aab4
void __cdecl NetLink_DisconnectQuestion_ALcontrol_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint32_t before = GP4_GLOBAL(uint8_t, 0x0082fd6c);
    c.eflags = gp4::flags::merge(c.eflags, (gp4::flags::add(before, 1u, 8) & ~gp4::flags::CF) | (c.eflags & gp4::flags::CF));
    GP4_GLOBAL(uint8_t, 0x0082fd6c) = static_cast<uint8_t>(before + 1u);
    gp4::call_regs(0x0054eb70, c);

    const uint8_t localActive = GP4_GLOBAL(uint8_t, 0x007aafe0);
    const uint32_t savedEdx = (c.edx & 0xffffff00u) | localActive;
    GP4_GLOBAL(uint8_t, 0x007aafe0) = 0u;
    GP4_GLOBAL(uint8_t, 0x007aafe1) = 0u;
    const uint8_t phase = GP4_GLOBAL(uint8_t, 0x007aafde);
    const uint8_t control = GP4_GLOBAL(uint8_t, 0x007ab1a0);
    c.edx = (c.edx & 0xffffff00u) | control;
    GP4_GLOBAL(uint8_t, 0x007ab1a0) = static_cast<uint8_t>(c.eax);
    c.esi = 0x0083318cu;
    gp4::call_regs(0x0053c8c8, c);

    GP4_GLOBAL(uint8_t, 0x007ab1a0) = control;
    GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x007aafde) = phase;
    c.edx = savedEdx;
    GP4_GLOBAL(uint8_t, 0x007aafe0) = localActive;
    GP4_GLOBAL(uint8_t, 0x007aafe1) = localActive;

    const uint32_t answer = c.eax & 0xffu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub(answer, 0u, 8));
    if (answer != 0u) {
        gp4::call_regs(0x0054ac83, c);
        gp4::call_regs(0x0054ab3b, c);
        gp4::call_regs(0x0054a2c3, c);
        gp4::call_regs(0x0054a25d, c);
        c.eflags |= gp4::flags::CF;
    } else {
        c.eflags &= ~gp4::flags::CF;
    }

    const uint32_t depth = GP4_GLOBAL(uint8_t, 0x0082fd6c);
    c.eflags = gp4::flags::merge(c.eflags, (gp4::flags::sub(depth, 1u, 8) & ~gp4::flags::CF) | (c.eflags & gp4::flags::CF));
    GP4_GLOBAL(uint8_t, 0x0082fd6c) = static_cast<uint8_t>(depth - 1u);
    gp4::call_regs(0x0054eb70, c);
    *r = c;
}
GP4_IMPL(0x0054aab4, NetLink_DisconnectQuestion_ALcontrol_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3; gfields={0x00833190:i32{=-1,0}, 0x00833198:u32[0..0x3ff], 0x0083319c:u32[0..0x3ff], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00a562e9:u8{=0}, 0x007aafd3:u8{=0,1,2},0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}")
