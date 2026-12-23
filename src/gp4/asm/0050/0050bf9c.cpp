#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwTyreMarks_FarBankPtr GP4_GLOBAL(uint32_t, 0x0073d250)
#define g_wViewDir_MainBackward GP4_GLOBAL(int16_t, 0x00875e92)
#define g_nTyreMarks_DeadRowBias_NeverWritten GP4_GLOBAL(uint32_t, 0x009658f8)

// Unused older far-row version: eax = address of the slot in the far bank for row (eax & 0x1ff),
// edx = the negated, biased row (six bits) shifted into the high byte.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050bf9c
void __cdecl TyreMarks_Dead_FarRowSlotToBankPtrOld_EAX(gp4::Regs* r) {
    const uint32_t row = r->eax & 0x1ffu;
    const uint32_t slot = row >> 6;
    const uint32_t offset = ((slot >> 2) << 14) + ((slot & 3u) << 6);
    uint32_t biased = row;
    if (g_wViewDir_MainBackward < 0) {
        biased += 1;
    } else {
        biased += g_nTyreMarks_DeadRowBias_NeverWritten;
    }
    r->eax = offset + g_dwTyreMarks_FarBankPtr;
    r->edx = ((0u - biased) & 0x3fu) << 8;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->edx));
}
GP4_IMPL(0x0050bf9c, TyreMarks_Dead_FarRowSlotToBankPtrOld_EAX, "regs(eax:u32) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
