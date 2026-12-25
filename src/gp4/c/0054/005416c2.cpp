#include <gp4/gp4.h>

#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_dwNet_PreviousHostId GP4_GLOBAL(uint32_t, 0x008305b8)
#define g_dwNet_HostPlayerId GP4_GLOBAL(uint32_t, 0x00ae6b64)
#define g_dwNet_LocalPlayerId GP4_GLOBAL(uint32_t, 0x00b1bb40)

// DirectPlay host migration (DPSYS_HOST): this PC becomes the host; the old host leaves with its
// cars. All registers are restored on exit (pushal/popal). (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x005416c2
void __cdecl Net_OnDPlayHostMigration_BecomeHost(gp4::Regs* r) {
    gp4::Regs s = *r;
    gp4::call_regs(0x005419d7, s);
    if ((s.eflags & 0x40u) != 0u && g_dwNet_LocalPlayerId != g_dwNet_HostPlayerId) {
        g_dwNet_PreviousHostId = g_dwNet_HostPlayerId;
        g_dwNet_HostPlayerId = g_dwNet_LocalPlayerId;
        g_bNetLink_ThisMachineHasControl = 0xff;
        s.eax = g_dwNet_PreviousHostId;
        s.ebx = 0x923;
        gp4::call_regs(0x0053efad, s);
        s.eax = g_dwNet_PreviousHostId;
        gp4::call_regs(0x00541a70, s);
        s.eax = g_dwNet_PreviousHostId;
        gp4::call_regs(0x00541a3a, s);
        s.eax = g_dwNet_LocalPlayerId;
        s.ebx = 0x927;
        gp4::call_regs(0x0053efad, s);
        gp4::call_regs(0x00541b03, s);
        gp4::call_regs(0x00541c1f, s);
    }
}
GP4_IMPL(0x005416c2, Net_OnDPlayHostMigration_BecomeHost, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); globals=fuzz:i32+layout=pkt_00830010+blocks_0054045b+items_0054d7c0+script_0054d798+kind_00541cdb+slotsel_00540884+qpc_0054e733+slots_00541d5a+host_00b1bb40; gfields={0x00837cd2:ptr[64]:layout=msgtxt_00536920, 0x00837ce2:ptr[64]:layout=msgtxt_00536920, 0x007ab014:u32,0x0081e5bc:u32, 0x008300db*288/4:u32,0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x0083055b:u32{=0,3,0xe,0xf,0x10,0x12345}, 0x00b1b8f0*22/0x1c:u32{=0,1,2,2,3,0xffffffff,0x80000000,0x7fffffff},0x007ab020:u8{=0,1,2,3}, 0x00ae6b64:u32{=0,1,5,0x1f1f}, 0x00b1bb40:u32{=7,5,1,0x12345678,0}, 0x0083064c:u32[0..0x3ff], 0x00830654:u32[0..0x3ff], 0x00830658:u32[0..0x3ff], 0x00a562e9:u8{=0}}")
