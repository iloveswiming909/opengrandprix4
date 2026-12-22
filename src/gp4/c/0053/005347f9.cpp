#include <gp4/gp4.h>
#include <gp4/flags.h>

// If the control check 0x005345c1 passes (CF clear), tries up to four times (0x00534896 then
// 0x0053438f, which reports success in dl); after four failures it raises the byte 0x007ab17e,
// shows the message 0x8d6/0x837, clears 0x007ab544 and runs 0x0052b942 / 0x0052b96d. Finally
// 0x00503670 is called with (0x007ab17e == 0), all registers saved around it.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005347f9
void __cdecl JoyMenu_DisableIfJoystickStuck(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x005345c1, c);
    if ((c.eflags & gp4::flags::CF) == 0u) {
        uint32_t counter = 4;
        for (;;) {
            c.ecx = counter;
            c.edx = GP4_GLOBAL(uint32_t, 0x007a93c8);
            gp4::call_regs(0x00534896, c);
            gp4::call_regs(0x0053438f, c);
            c.ecx = counter;
            if ((c.edx & 0xffu) == 0u) {
                goto done;
            }
            c.eax = 3;
            if (--counter == 0u) {
                break;
            }
        }
        c.ecx = 0;
        GP4_GLOBAL(uint8_t, 0x007ab17e) = 0xff;
        c.eax = 0xffffffffu;
        c.esi = 0x8d6;
        c.edi = 0x837;
        gp4::call_regs(0x00536920, c);
        c.eax = 0;
        GP4_GLOBAL(uint8_t, 0x007ab544) = 0;
        gp4::call_regs(0x0052b942, c);
        gp4::call_regs(0x0052b96d, c);
    }
done:
    {
        gp4::Regs s = c;
        const uint32_t args[1] = {GP4_GLOBAL(uint8_t, 0x007ab17e) == 0u ? 1u : 0u};
        gp4::call_regs_stdcall(0x00503670, s, args);
        c.eflags = s.eflags;
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebx = c.ebx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x005347f9, JoyMenu_DisableIfJoystickStuck, "regs() -> (eax, ebx, ecx, edx, esi, edi); globals=fuzz:i32+layout=ctl_007ab548+mask_005345c1; gfields={0x00837b9e:ptr[64]:layout=msgtxt_00536920, 0x00837922:ptr[64]:layout=msgtxt_00536920, 0x007ab17e:u8{=0,0,0xff}, 0x00828168:u8{=0,0,0xff}, 0x007ab0ec:u32{=0xffffffff,0xffffffff,0xffffffff,0}}")
