#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kSize = 0x100 };

// Draws one of the noise pictures, its lines from the bottom up. Nothing calls it.
// FUNCTION: GP4 0x0051c9cb
void __cdecl NoiseTex_FillSlot_EDX_Unused(gp4::Regs* r)
{
    gp4::Regs c = *r;
    c.esi = r->edx << 8;
    uint8_t* line = GP4_ARRAY(uint8_t*, 0x00811928)[r->edx] + kSize * kSize;
    c.ecx = GP4_GLOBAL(uint32_t, 0x00811904) << 16;
    const uint32_t first = c.esi;
    for (c.ebp = kSize; c.ebp != 0; c.ebp--) {
        line -= kSize;
        for (uint32_t x = 0; x < kSize; x++) {
            c.ebx = kSize - x;
            c.esi = first + x;
            c.edi = reinterpret_cast<uint32_t>(line + x);
            gp4::call_regs(0x0051c977, c);  // NoiseTex_CalcPixel_Unused
            line[x] = static_cast<uint8_t>(c.eax);
        }
        const uint32_t step = GP4_GLOBAL(uint32_t, 0x00811908);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(c.ebp, gp4::flags::sub32(c.ecx, step)));
        c.ecx -= step;
    }
    r->eax = c.eax;
    r->ebx = 0;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = first;
    r->edi = reinterpret_cast<uint32_t>(line);
    r->ebp = 0;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0051c9cb, NoiseTex_FillSlot_EDX_Unused, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32[0..3], esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); gfields={0x00811928*4/4:ptr[0x10000]:zero, 0x00811904:u32, 0x00811908:u32}; model=0x51c977; maxinsn=20000000; wall=3600")
