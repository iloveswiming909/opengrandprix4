#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define g_bNet_JoinDisabled GP4_GLOBAL(uint8_t, 0x00830001)

// Host only: switches joining off with 22 players or during session state 2, on again otherwise;
// DirectPlay is only called on a change (after gp4-decomp's note, deoka31).
// All registers are saved and restored (pushal/popal); only the flags come out.
// FUNCTION: GP4 0x00541c1f
void __cdecl Net_Host_UpdateJoinAllowed(gp4::Regs* r) {
    gp4::Regs host = *r;
    gp4::call_regs(0x00541a0a, host);
    uint32_t flags = host.eflags;
    if (flags & gp4::flags::ZF) {
        gp4::Regs count = host;
        gp4::call_regs(0x005419ea, count);
        if (count.eax == 0x16u || g_bNet_SessionState == 2) {
            uint8_t disabled = g_bNet_JoinDisabled;
            flags = gp4::flags::merge(count.eflags, gp4::flags::sub8(disabled, 0));
            if (disabled != 0) {
                gp4::Regs call = count;
                call.eflags = flags;
                gp4::call_regs(0x00507930, call);
                flags = call.eflags;
                g_bNet_JoinDisabled = 0;
            }
        } else {
            uint8_t disabled = g_bNet_JoinDisabled;
            flags = gp4::flags::merge(count.eflags, gp4::flags::sub8(disabled, 0));
            if (disabled == 0) {
                gp4::Regs call = count;
                call.eflags = flags;
                gp4::call_regs(0x00507960, call);
                flags = call.eflags;
                g_bNet_JoinDisabled = 0xff;
            }
        }
    }
    r->eflags = flags;
}
GP4_IMPL(0x00541c1f, Net_Host_UpdateJoinAllowed, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x007ab020:u8{=0,1,2}, 0x00830001:u8{=0,0xff}}")
