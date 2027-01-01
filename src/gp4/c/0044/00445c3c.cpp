#include <gp4/gp4.h>
#include <gp4/flags.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00445c3c
// Once per session: start handshake (part 3). CF = 1 while waiting.
void __cdecl NetSync_StartupHandshake_CF(gp4::Regs* r) {
    const uint32_t ecx = r->ecx;
    uint32_t edx = r->edx;
    uint32_t eax = r->eax;
    const uint32_t stateBits = GP4_GLOBAL(uint32_t, 0x0062f8bc);

    if ((stateBits & 1u) == 0u) {
        if (GP4_GLOBAL(uint8_t, 0x007a8df8) == 0xffu) {
            const uint32_t node = GP4_GLOBAL(uint8_t, 0x007ab022);
            GP4_GLOBAL(uint32_t, 0x0062f8c0) |= (1u << node);
            eax = GP4_GLOBAL(uint32_t, 0x0062f8c0);
            if (eax != GP4_GLOBAL(uint32_t, 0x007ab018)) {
                for (;;) {
                    gp4::Regs call = *r;
                    call.eax = eax;
                    call.edx = edx;
                    call.st_in = 0;
                    call.st_out = 0;
                    gp4::call_regs(0x00445a59, call);
                    if ((call.eflags & 1u) == 0u) {
                        r->ecx = ecx;
                        r->edx = edx;
                        r->eflags = (call.eflags & ~1u) | 1u;
                        return;
                    }
                    if (GP4_GLOBAL(uint8_t, 0x0062f8eb) != 2u)
                        continue;
                    edx = GP4_GLOBAL(uint8_t, 0x0062f8ea) & 0x1fu;
                    eax = 0u;
                    eax |= (1u << edx);
                    GP4_GLOBAL(uint32_t, 0x0062f8c0) |= eax;
                    eax = GP4_GLOBAL(uint32_t, 0x0062f8c0);
                    if (eax != GP4_GLOBAL(uint32_t, 0x007ab018))
                        continue;
                    GP4_GLOBAL(uint8_t, 0x007a8e00) = 0xffu;
                    GP4_GLOBAL(uint32_t, 0x0062f8f4) = 0u;
                    eax = 3u;
                    {
                        gp4::Regs send = *r;
                        send.eax = eax;
                        send.edx = edx;
                        send.st_in = 0;
                        send.st_out = 0;
                        gp4::call_regs(0x0044587c, send);
                    }
                    GP4_GLOBAL(uint8_t, 0x007a8e00) = 0u;
                    break;
                }
            }
        } else {
            GP4_GLOBAL(uint32_t, 0x0062f8f4) = 0u;
            eax = 2u;
            {
                gp4::Regs send = *r;
                send.eax = eax;
                send.edx = edx;
                send.st_in = 0;
                send.st_out = 0;
                gp4::call_regs(0x0044587c, send);
            }
            for (;;) {
                gp4::Regs call = *r;
                call.eax = eax;
                call.edx = edx;
                call.st_in = 0;
                call.st_out = 0;
                gp4::call_regs(0x00445a59, call);
                if ((call.eflags & 1u) == 0u) {
                    r->ecx = ecx;
                    r->edx = edx;
                    r->eflags = (call.eflags & ~1u) | 1u;
                    return;
                }
                const uint8_t msg = GP4_GLOBAL(uint8_t, 0x0062f8eb);
                if (msg == 3u || msg == 1u)
                    break;
            }
        }
        const uint32_t active = GP4_GLOBAL(uint32_t, 0x007ab018);
        GP4_GLOBAL(uint32_t, 0x0062f8c8) = active;
        const uint32_t started = GP4_GLOBAL(uint32_t, 0x0062f8bc) | 1u;
        GP4_GLOBAL(uint32_t, 0x0062f8bc) = started;
        r->ecx = ecx;
        r->edx = edx;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(started));
        return;
    }
    r->ecx = ecx;
    r->edx = edx;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(stateBits & 1u));
}
GP4_IMPL(0x00445c3c, NetSync_StartupHandshake_CF,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x445a59+0x44587c; gfields={0x0062f8bc:u32{=0,0,0,1,2}, 0x0062f8c0:u32{=0,1,2,4}, 0x007ab018:u32{=1,2,7,0xf}, 0x007a8df8:u8{=0,0xff}, 0x007ab022:u8{=0,1,2,3}}")
