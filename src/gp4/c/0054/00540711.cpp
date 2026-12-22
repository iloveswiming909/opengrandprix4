#include <gp4/gp4.h>

// Checks the multiplayer startup state. On the ready path it tail-calls the registration
// sequence at 0x0054075c with the incoming register state; otherwise it reports 0x64
// through 0x00541974.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00540711
void __cdecl NetPkt02_Recv_JoinRequest_HostOnly_ESI(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x00541a0a, c);
    if ((c.eflags & 0x40u) != 0u) {
        c.eax = GP4_GLOBAL(uint32_t, 0x00ae6ca4);
        gp4::call_regs(0x00541d06, c);
        if (c.eax == 0u) {
            const uint32_t offset = GP4_GLOBAL(uint32_t, 0x007a97ac);
            uint32_t* const header = reinterpret_cast<uint32_t*>(0x007a97b0u + offset);
            if (header[-2] == 0x12435687u && header[-1] == 0x66u) {
                gp4::call_regs(0x0054075c, c);
            } else {
                c.eax = 0x64u;
                gp4::call_regs(0x00541974, c);
            }
        }
    }
    *r = c;
}
GP4_IMPL(0x00540711, NetPkt02_Recv_JoinRequest_HostOnly_ESI, "regs(ecx:u32, edx:u32, esi:ptr[0x240]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=slots_00541d5a; gfields={0x00ae6b64:u32{=0,1}, 0x00b1bb40:u32{=0,1}, 0x00ae6ca4:u32{=1,0xffffffff}, 0x00b1b8d8:u32{=1,0xffffffff,0x11111111}, 0x00b1b8f4*21/0x1c:u32{=0x11111111,0x22222222}, 0x0083002a:u8{=0xff}, 0x007a97ac:u32{=0x10,0x14}, 0x007a97b8:u32{=0x12435687,0}, 0x007a97bc:u32{=0x12435687,0x66,0}, 0x007a97c0:u32{=0x66,0}}")
