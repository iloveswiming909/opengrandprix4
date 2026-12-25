#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)

// Own id no longer in the slot table (state 1 or 2 only). A non-host ends the session and runs the
// "removed by host" message box (state 4); the host only gets a debug stub. All registers are
// restored (pushal/popal); only the flags change. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00540054
void __cdecl Net_OnRemovedFromSessionByHost(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    uint8_t state = g_bNet_SessionState;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(state, 1u));
    if (state != 1) {
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(state, 2u));
        if (state != 2) {
            r->eflags = c.eflags;
            return;
        }
    }
    gp4::call_regs(0x00541a0a, c);
    if ((c.eflags & gp4::ZF) != 0u) {
        gp4::Regs d = c;
        d.esi = 0x00540070u;
        gp4::call_regs(0x0054e232, d);
    } else {
        g_bNet_SessionState = 4;
        gp4::call_regs(0x0053f6d6, c);
        g_bNet_SessionState = 0;
        c.esi = 0x00830648u;
        gp4::call_regs(0x0053c8c8, c);
        g_bNet_SessionState = 4;
    }
    r->eflags = c.eflags;
}
GP4_IMPL(0x00540054, Net_OnRemovedFromSessionByHost, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846; gfields={0x007ab020:u8{=0,1,2,2,1,3}, 0x00a562e9:u8{=0}, 0x00b1bb40:u32{=0,1}, 0x00ae6b64:u32{=0,1}}; emu=skip:win32 PeekMessageA")
