#include <gp4/gp4.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_LinkLostFlag GP4_GLOBAL(uint8_t, 0x007aafd8)
#define g_dwNetLink_ConnectionType GP4_GLOBAL(uint32_t, 0x007ab4b4)

static __declspec(noinline) void RunModemMenu(gp4::Regs& c) {
    c.esi = 0x0084be42u;
    gp4::call_regs(0x0053c8af, c);
}

static __declspec(noinline) void RunAbandonedMsgBox(gp4::Regs& c) {
    c.esi = 0x008331fcu;
    gp4::call_regs(0x0053c8c8, c);
}

// FUNCTION: GP4 0x0054aec8
void __cdecl NetLink_DisconnectAndShowMessage(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    g_bNetLink_IsConnected = 0;
    g_bNetLink_LinkLostFlag = 0xffu;
    gp4::call_regs(0x0053c374, c);

    const uint32_t ebx = c.ebx;
    const uint32_t ecx = c.ecx;
    const uint32_t edx = c.edx;
    gp4::call_regs(0x005072f0, c);
    c.ebx = ebx;
    c.ecx = ecx;
    c.edx = edx;

    c.eax = 7u;
    gp4::call_regs(0x0054eb33, c);
    c.eax = 0x302u;
    gp4::call_regs(0x00527f80, c);

    if (g_dwNetLink_ConnectionType == 1u) {
        RunModemMenu(c);
    } else {
        RunAbandonedMsgBox(c);
    }
    gp4::call_regs(0x00530737, c);

    *r = c;
}
GP4_IMPL(0x0054aec8, NetLink_DisconnectAndShowMessage, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; gfields={0x007ab4b4:u32{=0,1}}; model=0x53c8af+0x53c8c8")
