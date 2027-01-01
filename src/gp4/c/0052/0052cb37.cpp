#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_wMenuTimer_TickCountdown GP4_GLOBAL(uint16_t, 0x007a9470)
#define g_wTimer_Countdown4Ticks GP4_GLOBAL(uint16_t, 0x007a9476)
#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)

// Waits ax ticks (pushal/popal keeps every register). Without a link it pumps messages until the counter
// runs out; with a link the controlling PC sends an idle packet every 4 ticks, then both sides meet at the
// sync barrier. The flags are those of the last compare or callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052cb37
void __cdecl MenuWait_AXticks_LinkAware(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x00509b50, c);
    g_wMenuTimer_TickCountdown = static_cast<uint16_t>(c.eax);
    if (g_bNetLink_IsConnected != 0xffu) {
        uint32_t counter;
        do {
            gp4::call_regs(0x005ae990, c);
            gp4::call_regs(0x00509b50, c);
            gp4::call_regs(0x00549e2c, c);
            counter = g_wMenuTimer_TickCountdown;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub16(counter, 0u));
        } while (static_cast<int16_t>(counter) > 0);
    } else {
        if (g_bNetLink_ThisMachineHasControl == 0xffu) {
            for (;;) {
                gp4::call_regs(0x005ae990, c);
                gp4::call_regs(0x0054a848, c);
                if (c.eflags & 1u) {
                    goto done;
                }
                g_wTimer_Countdown4Ticks = 4u;
                do {
                    gp4::call_regs(0x00509b50, c);
                    if (g_wMenuTimer_TickCountdown == 0u) {
                        goto barrier;
                    }
                } while (g_wTimer_Countdown4Ticks != 0u);
                gp4::call_regs(0x0054ac83, c);
                gp4::call_regs(0x0054a2c3, c);
                if (c.eflags & 1u) {
                    goto done;
                }
            }
        }
    barrier:
        gp4::call_regs(0x0054aff0, c);
    }
done:
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0052cb37, MenuWait_AXticks_LinkAware, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x509b50+0x549e2c+0x54a848+0x54ac83+0x54a2c3+0x54aff0; gfields={0x007aafd3:u8{=0,0xff,0xff}, 0x007ab1a0:u8{=0,0xff,0xff}}")
