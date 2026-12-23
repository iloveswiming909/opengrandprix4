#include <gp4/gp4.h>
#include <gp4/flags.h>

// Resets the joystick calibration screen: all axes polled, no current device/axis, prompts cleared, menu
// items locked and redrawn, focus moved; then the script step advances (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00534bd5
void __cdecl JoyCalOp_InitScreen(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00828297) = 0u;
    GP4_GLOBAL(uint32_t, 0x007a93c8) = 0xfffu;
    GP4_GLOBAL(uint32_t, 0x0082816c) = 0xffffffffu;
    GP4_GLOBAL(uint32_t, 0x00828170) = 0xffffffffu;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    const uint32_t args[1] = {0xfffu};
    gp4::call_regs_stdcall(0x00534056, c, args);
    gp4::call_regs(0x0053414a, c);
    c.eax = 3u;
    c.esi = 0x00852837u;
    gp4::call_regs(0x0053e4db, c);
    c.esi = 0x00852837u;
    c.eax = 7u;
    gp4::call_regs(0x0053e612, c);
    gp4::call_regs(0x0053cc19, c);
    const uint32_t before = GP4_GLOBAL(uint32_t, 0x00828293);
    GP4_GLOBAL(uint32_t, 0x00828293) = before + 1u;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(before, 1u));
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
}
GP4_IMPL(0x00534bd5, JoyCalOp_InitScreen, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (ebx, esi);globals=fuzz:i32+layout=menu_0084300a+sel_0053cc19+head_00852837")
