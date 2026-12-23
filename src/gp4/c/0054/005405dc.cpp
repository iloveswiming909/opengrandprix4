#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Packet 1 handler: writes each block of the copy list back from the payload at esi
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005405dc
void __cdecl NetPkt01_Recv_SessionState_ESI(gp4::Regs* r) {
    const uint32_t* entry = GP4_ARRAY(const uint32_t, 0x008306d0);
    const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    uint32_t count = r->ecx;
    while (entry[0] != 0) {
        uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(entry[0]));
        count = entry[1];
        if (dst != reinterpret_cast<uint8_t*>(0x007c2b3c) || GP4_GLOBAL(uint8_t, 0x00830028) == 0xff) {
            for (; count != 0; --count) {
                *dst++ = *src++;
            }
        }
        entry += 2;
    }
    r->ebx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
    r->ecx = count;
    r->edi = 0;
    r->esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
    gp4::call_regs(0x00540648, *r);
    GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;
    GP4_GLOBAL(uint8_t, 0x0081e4fe) = 0xff;
    if (GP4_GLOBAL(uint8_t, 0x0082fffd) == 0xff) {
        r->eax = GP4_GLOBAL(uint32_t, 0x00b1bb40);
        gp4::call_regs(0x00541d06, *r);
        if (r->eax != 0) {
            r->eax = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->eax))[0x17];
            GP4_GLOBAL(uint32_t, 0x0066707c) = r->eax;
        } else {
            gp4::call_regs(0x00540054, *r);
        }
    }
    gp4::Regs saved = *r;
    gp4::call_regs(0x005030a0, saved);
}
GP4_IMPL(0x005405dc, NetPkt01_Recv_SessionState_ESI, "regs(esi:ptr[0x1000]:bytes) -> (eax, ecx, edx); gfields={0x00830028:u8{0xff,0}, 0x0082fffd:u8{0xff,0}, 0x00b1bb40:u32{=0,1,7}}")
