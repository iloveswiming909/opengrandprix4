#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bJoyMenu_Disabled GP4_GLOBAL(uint8_t, 0x007ab17e)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_bMenu_PopupNestDepth GP4_GLOBAL(uint8_t, 0x0082fd6c)
#define g_bMenu_PopupNestDelta GP4_GLOBAL(uint8_t, 0x0082fd6d)

// Front-end redraw/queue pass gated by the byte at 0x0082fd6c, then a guarded tail.
//
// While the gate byte is zero: [0x0082fd6d] = 1 around 0x0054a78b + 0x0053c374; edx picks a
// small code (0x37e default, or 0x37c/0x37a/0x37b when 0x007aafd3 != 0xff or 0x007ab1a0 != 0 and
// the poll 0x005345dc returns CF clear, complementing 0x007ab17e) that is stored at
// [0x0082fe94] (esi = 0x0082fe84) before 0x0053c8c8, 0x0053c374, [0x0082fd6d] = 0xff and
// 0x0054a78b again. The tail is a pushal/popal pair: it calls the stdcall 0x00503670 with
// (0x007ab17e == 0), so the registers come back as they were at the pushal and the flags are
// whatever 0x00503670 leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bJoyMenu_Disabled, g_bMenu_PopupNestDelta, g_bMenu_PopupNestDepth, g_bNetLink_IsConnected, g_bNetLink_ThisMachineHasControl.
// FUNCTION: GP4 0x0053d636
void __cdecl MenuHotkey_CtrlJ_ToggleJoystickMenuControl(gp4::Regs* r) {
    const uint8_t gate = g_bMenu_PopupNestDepth;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(gate, 0u));
    if (gate == 0u) {
        g_bMenu_PopupNestDelta = 1u;
        gp4::call_regs(0x0054a78b, c);
        gp4::call_regs(0x0053c374, c);
        c.edx = 0x37e;
        const uint8_t a = g_bNetLink_IsConnected;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(a, 0xffu));
        bool middle = (a != 0xffu);
        if (!middle) {
            const uint8_t b = g_bNetLink_ThisMachineHasControl;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(b, 0u));
            middle = (b != 0u);
        }
        if (middle) {
            c.edx = 0x37c;
            gp4::call_regs(0x005345dc, c);
            if (!(c.eflags & gp4::CF)) {
                g_bJoyMenu_Disabled = (uint8_t)~g_bJoyMenu_Disabled;   // `not`: no flag change
                c.edx = 0x37a;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(g_bJoyMenu_Disabled, 0u));
                if (g_bJoyMenu_Disabled != 0u) {
                    c.edx = 0x37b;
                }
            }
        }
        c.esi = 0x0082fe84;
        GP4_GLOBAL(uint32_t, 0x0082fe94) = c.edx;
        gp4::call_regs(0x0053c8c8, c);
        gp4::call_regs(0x0053c374, c);
        g_bMenu_PopupNestDelta = 0xffu;
        gp4::call_regs(0x0054a78b, c);
    }
    // pushal: the callee's register changes are thrown away by popal; its flags survive.
    gp4::Regs d = c;
    const uint8_t t = g_bJoyMenu_Disabled;
    d.eflags = gp4::flags::merge(d.eflags, gp4::flags::logic8(t));
    d.eax = (t == 0u) ? 1u : 0u;
    const uint32_t args[1] = {d.eax};
    gp4::call_regs_stdcall(0x00503670, d, args);
    c.eflags = d.eflags;
    *r = c;
}
GP4_IMPL(0x0053d636, MenuHotkey_CtrlJ_ToggleJoystickMenuControl, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); gfields={0x0082fd6c:u8{=0,0,1}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x007ab1a0:u8{=0,1}, 0x007ab17e:u8{=0,0xff,1}, 0x0082fe88:u32{=0xffffffff,0,1}, 0x0082fe90:u32[0..0x3ff], 0x0082fe94:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x007ab54a:u8{=0x11,0x11,0x22}, 0x007ab550:u8{=0x11,0x11,0x22}, 0x007ab553:u8{=0x11,0x11,0x22}, 0x0081d891:u8{=1}, 0x0081d892:u8{=0x11}, 0x0081d893:u8{=0}, 0x0081d894:u8{=0}, 0x0081d895:u8{=0}, 0x007ab0ec:u32{=0,0xfff,0x40,0x1000,0xffffffff}}; emu=skip:win32 PeekMessageA")
