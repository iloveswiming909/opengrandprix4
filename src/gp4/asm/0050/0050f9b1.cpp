#include <gp4/gp4.h>

// Distance test between two renderer-block addresses. `a` (eax) and `b` (edx) are first mapped across the wrap
// between the block at 0x00866ef8 (size 0x00866f00 - 0x00866f04) and the block at 0x00891500; eax is left as
// a - b and CF is set when |a - b| >= 0xabe00 (cleared otherwise).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050f9b1
void __cdecl PitLane_SignedVirtualPosDiff_EAXminusEDX_CF(gp4::Regs* r) {
    const uint32_t a = r->eax;
    uint32_t b = r->edx;
    const uint32_t blockA = GP4_GLOBAL(uint32_t, 0x00866ef8);
    const uint32_t blockB = GP4_GLOBAL(uint32_t, 0x00891500);
    const uint32_t span = GP4_GLOBAL(uint32_t, 0x00866f00) - GP4_GLOBAL(uint32_t, 0x00866f04);
    if (a >= blockB) {
        if (a >= blockA && b < blockB) {
            b = span - (blockB - b) + blockA;
        }
    } else if (b >= blockA) {
        b = blockB - (span - (b - blockA));
    }
    const uint32_t diff = a - b;
    const uint32_t dist = static_cast<int32_t>(diff) < 0 ? 0u - diff : diff;
    r->eax = diff;
    r->eflags = (r->eflags & ~1u) | (dist >= 0xabe00u ? 1u : 0u);
}
GP4_IMPL(0x0050f9b1, PitLane_SignedVirtualPosDiff_EAXminusEDX_CF, "regs(eax:u32{=0x00866e00,0x00866f50,0x00867000,0x00891400,0x00891500,0x00891600,0x00940000}, edx:u32{=0x00866e00,0x00866f50,0x00867000,0x00891400,0x00891500,0x00891600,0x00940000,0x008c0000}) -> (eax, cf); gfields={0x00866ef8:u32{=0x00866f00}, 0x00866f00:u32{=0x00867000}, 0x00866f04:u32{=0x00866f00}, 0x00891500:u32{=0x00891500}}")
