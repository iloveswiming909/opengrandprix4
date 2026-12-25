#include <gp4/gp4.h>

#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)

// Ends a link session (states 3 and 4), then restores the track variables and hides the link items.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053f6d6
void __cdecl Net_EndSession(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    if (g_bNet_SessionState == 3 || g_bNet_SessionState == 4) {
        gp4::call_regs(0x00541a0a, c);
        if ((c.eflags & 0x40u) == 0u && g_bNet_SessionState == 3) {
            g_bNet_SessionState = 0;
            c.esi = 0x00830634u;
            gp4::call_regs(0x0053c8c8, c);
        }
        const uint32_t ebx = c.ebx;
        const uint32_t ecx = c.ecx;
        const uint32_t edx = c.edx;
        gp4::call_regs(0x005072f0, c);
        c.ebx = ebx;
        c.ecx = ecx;
        c.edx = edx;
        g_bNet_SessionState = 5;
    }
    gp4::call_regs(0x00541dfe, c);
    c.eax = 7u;
    gp4::call_regs(0x0054eb33, c);

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0053f6d6, Net_EndSession, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); gfields={0x007ab020:u8{=0,3,4,5}, 0x00b1bb40:u32{=0,1}, 0x00ae6b64:u32{=0,1}, 0x00a562e9:u8{=0}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00830640:u32[0..0x3ff], 0x00830644:u32[0..0x3ff]}")
