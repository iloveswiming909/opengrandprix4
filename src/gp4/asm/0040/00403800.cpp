#include <gp4/gp4.h>

static inline uint32_t addFlags32(uint32_t left, uint32_t right) {
    const uint32_t result = left + right;
    uint32_t parity = result & 0xffu;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    return (result < left ? 1u : 0u)
        | ((parity & 1u) == 0u ? 4u : 0u)
        | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
        | (result == 0u ? 0x40u : 0u)
        | ((result & 0x80000000u) != 0u ? 0x80u : 0u)
        | ((~(left ^ right) & (left ^ result) & 0x80000000u) != 0u ? 0x800u : 0u);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwTrackSeg_MainHalfLapSegPtr, g_dwTrackSeg_MainLastSegOffsetFromBase, g_dwTrackSeg_PitFirstSegPtr, g_nPitLine_EntryEdgeMargin, g_nPitLine_ExitEdgeMargin, g_pPitSeg_ZoneEnd.
// FUNCTION: GP4 0x00403800
// edi is a position in a wrapping array whose wrap threshold is g_dwTrackSeg_MainHalfLapSegPtr and wrap length
// g_dwTrackSeg_MainLastSegOffsetFromBase; the block at g_pPitSeg_ZoneEnd - 0x2940 holds the other bound at +0x44. eax is
// g_nPitLine_EntryEdgeMargin + 0x50 when edi lies before that bound (or before the block itself when edi is at
// or past g_dwTrackSeg_PitFirstSegPtr), else g_nPitLine_ExitEdgeMargin + 0x50. Flags are those of the final add; edi is preserved.
void __cdecl PitLine_GetEdgeMarginPlus50ForSeg_EDI(gp4::Regs* r) {
    uint32_t position = r->edi;
    const uint32_t block = GP4_GLOBAL(uint32_t, 0x00866ed4) - 0x2940u;

    bool before;
    if (position < GP4_GLOBAL(uint32_t, 0x00891500)) {
        if (position < GP4_GLOBAL(uint32_t, 0x00866f10)) {
            position += GP4_GLOBAL(uint32_t, 0x00866ec4);
        }
        uint32_t bound = GP4_FIELD(uint32_t, (uint8_t*)(uintptr_t)block, 0x44);
        if (bound < GP4_GLOBAL(uint32_t, 0x00866f10)) {
            bound += GP4_GLOBAL(uint32_t, 0x00866ec4);
        }
        before = position < bound;
    } else {
        before = position < block;
    }

    const uint32_t value = before ? GP4_GLOBAL(uint32_t, 0x00852c44) : GP4_GLOBAL(uint32_t, 0x00852c48);
    r->eax = value + 0x50u;
    r->eflags = (r->eflags & ~0x8d5u) | addFlags32(value, 0x50u);
}
GP4_IMPL(0x00403800, PitLine_GetEdgeMarginPlus50ForSeg_EDI, "regs(edi:u32) -> (eax, cf, pf, af, zf, sf, of); globals=layout=state_00403800")
