#include <gp4/gp4.h>
#include <gp4/flags.h>

// Polls the receive side: when the local player is the session host CF is cleared and eax is
// preserved. Otherwise Net_PollPerFrame runs; CF is set when g_nMemXfer_RecvChunksDone differs from
// g_nMemXfer_RecvChunkCountExpected (flags from that compare), or the counters are reset and CF
// cleared when they match. eax is preserved by push/pop around the body.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005418dd
void __cdecl MemBlockXfer_PollReceive_CFmore(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    const uint32_t savedEax = c.eax;
    gp4::call_regs(0x00541a0a, c);
    c.eflags &= ~static_cast<uint32_t>(gp4::flags::CF);
    if ((c.eflags & gp4::flags::ZF) == 0u) {
        gp4::call_regs(0x0054032a, c);
        const uint32_t done = GP4_GLOBAL(uint32_t, 0x00830828);
        const uint32_t expected = GP4_GLOBAL(uint32_t, 0x00830824);
        const uint32_t carry = (done == expected) ? 0u : 1u;
        if (carry == 0u) {
            GP4_GLOBAL(uint32_t, 0x00830828) = 0u;
            GP4_GLOBAL(uint32_t, 0x00830824) = 0xffffffffu;
        }
        c.eflags = gp4::flags::merge(c.eflags, (gp4::flags::sub32(done, expected) & ~static_cast<uint32_t>(gp4::flags::CF)) | carry);
        c.eax = savedEax;
    }
    *r = c;
}
GP4_IMPL(0x005418dd, MemBlockXfer_PollReceive_CFmore, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00830824:u32{=0,1,0xffffffff}, 0x00830828:u32{=0,1,0xffffffff}, 0x00b1bb40:u32{=0,1}, 0x00ae6b64:u32{=0,1}, 0x007ab020:u8{=0}}")
