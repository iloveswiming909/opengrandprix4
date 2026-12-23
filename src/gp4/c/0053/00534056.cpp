#include <gp4/gp4.h>

// Zeroes the twelve smoothed axis values, polls 256 times with the given axis mask in edx, then sets
// each axis's seen minimum/maximum to value -/+ 0x28. The poll mask is restored; edx is left as the
// last poll left it. Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00534056
void __cdecl JoyCal_ResetSmoothingAndMinMax_StdMask(gp4::Regs* r, uint32_t mask) {
    const uint32_t saved = GP4_GLOBAL(uint32_t, 0x007a93c8);
    GP4_GLOBAL(uint32_t, 0x008281d4) = 0;
    GP4_GLOBAL(uint32_t, 0x008281d8) = 0;
    GP4_GLOBAL(uint32_t, 0x008281dc) = 0;
    GP4_GLOBAL(uint32_t, 0x008281e0) = 0;
    GP4_GLOBAL(uint32_t, 0x008281e4) = 0;
    GP4_GLOBAL(uint32_t, 0x008281e8) = 0;
    GP4_GLOBAL(uint32_t, 0x008281ec) = 0;
    GP4_GLOBAL(uint32_t, 0x008281f0) = 0;
    GP4_GLOBAL(uint32_t, 0x008281f4) = 0;
    GP4_GLOBAL(uint32_t, 0x008281f8) = 0;
    GP4_GLOBAL(uint32_t, 0x008281fc) = 0;
    GP4_GLOBAL(uint32_t, 0x00828200) = 0;
    gp4::Regs c = *r;
    c.edx = mask;
    uint32_t count = 0x100;
    do {
        c.ecx = count;
        gp4::call_regs(0x00534896, c);
    } while (--count != 0);
    int32_t* out = GP4_ARRAY(int32_t, 0x00828174);
    const int32_t* in = GP4_ARRAY(int32_t, 0x007ab02c);
    for (int i = 0; i < 12; ++i) {
        out[i * 2] = in[i * 4] - 0x28;
        out[i * 2 + 1] = in[i * 4] + 0x28;
    }
    GP4_GLOBAL(uint32_t, 0x007a93c8) = saved;
    r->eax = saved;
    r->ecx = 0;
    r->edx = c.edx;
    r->ebx = 0x007ab02c + 12 * 0x10;
    r->esi = 0x00828174 + 12 * 8;
}
GP4_IMPL(0x00534056, JoyCal_ResetSmoothingAndMinMax_StdMask, "regs(arg0:u32{=0xfff,0,1,0x3f,0xfc0}) -> (eax, ecx, edx, ebx, esi); pop=4; globals=fuzz:i32")
