#include <gp4/gp4.h>

#define g_bNetLink_LocalMachineRole GP4_GLOBAL(uint8_t, 0x007aafdb)

// Exchanges the car setups of the current track over the link: packs them into the buffer at
// 0x00822300 (22 * 0x3c = 0x528 bytes), sends host -> joiner (the joiner unpacks), packs again and
// sends joiner -> host (the host unpacks). Stops when a transfer fails (carry set).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054b772
void __cdecl NetLink_ExchangeBlock528_BothWays(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x0054b7c3, c);
    c.ebx = 0x00822300;
    c.ecx = 0x528;
    c.eax &= 0xffffff00u;
    c.edx = (c.edx & 0xffffff00u) | 0x1a;
    gp4::call_regs(0x0054b10c, c);
    if ((c.eflags & 1u) == 0) {
        if (g_bNetLink_LocalMachineRole == 1) {
            gp4::call_regs(0x0054b81c, c);
        }
        gp4::call_regs(0x0054b7c3, c);
        c.ebx = 0x00822300;
        c.ecx = 0x528;
        c.eax = (c.eax & 0xffffff00u) | 1;
        c.edx = (c.edx & 0xffffff00u) | 0x1a;
        gp4::call_regs(0x0054b10c, c);
        if ((c.eflags & 1u) == 0) {
            if (g_bNetLink_LocalMachineRole == 0) {
                gp4::call_regs(0x0054b81c, c);
            }
        }
    }
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
}
GP4_IMPL(0x0054b772, NetLink_ExchangeBlock528_BothWays, "regs() -> (ecx, edx); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3+drv22_0052d402+trk_007ad894+circ_007adb50+stamp_00535a20; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0},0x007aafd9:u8{=0xff},0x007aafdb:u8{=0,1},0x007ab1a0:u8{=0,0xff},0x00b1c8c8:u32{=1},0x007ab4b8:u32{=1},0x007aafd0:u8{=0},0x007a97b0:u8{=0},0x007aafda:u8{=0,0,0,1},0x007aafe0:u8{=0,0,0,0xff},0x00b1bb4c:u32{=0},0x00824570*4/4:u32,0x0083321d:u32{=0x0054ac83},0x00833239:u32{=0x0054ba6b,0x0054a5c9}}; emu=skip:win32 PeekMessageA; maxinsn=3000000")
