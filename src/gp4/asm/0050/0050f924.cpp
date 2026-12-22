#include <gp4/gp4.h>

#define DAT_00645950 GP4_GLOBAL(uint32_t, 0x00645950)
#define g_bTyreMarks_BankIsPitLane GP4_GLOBAL(uint8_t, 0x0073d241)
#define g_dwTyreMarks_FarBankPtr GP4_GLOBAL(uint32_t, 0x0073d250)
#define g_dwTyreMarks_MidBankPtr GP4_GLOBAL(uint32_t, 0x0073d254)
#define g_dwTyreMarks_NearBankPtr GP4_GLOBAL(uint32_t, 0x0073d258)

// Selects one of two sets of table pointers (+0x73d250/254/258) and the flag byte at 0x0073d241
// (0xff when the carry flag is set on entry, 0 otherwise); the second pair depends on whether
// currentView (0x00645950) is 1. eax is left holding the last pointer written (0x73d250's value).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bTyreMarks_BankIsPitLane, g_dwTyreMarks_FarBankPtr, g_dwTyreMarks_MidBankPtr, g_dwTyreMarks_NearBankPtr.
// FUNCTION: GP4 0x0050f924
void __cdecl TyreMarks_SelectBankPtrsForView_CF(gp4::Regs* r) {
    const bool carry = (r->eflags & 1u) != 0;
    const bool view1 = DAT_00645950 == 1;
    uint32_t last;
    if (carry) {
        g_bTyreMarks_BankIsPitLane = 0xff;
        g_dwTyreMarks_NearBankPtr = 0x007738dc;
        if (view1) {
            g_dwTyreMarks_MidBankPtr = 0x00783adc;
            last = 0x00787cdc;
        } else {
            g_dwTyreMarks_MidBankPtr = 0x0079c4dc;
            last = 0x007a06dc;
        }
    } else {
        g_bTyreMarks_BankIsPitLane = 0;
        g_dwTyreMarks_NearBankPtr = 0x007572dc;
        if (view1) {
            g_dwTyreMarks_MidBankPtr = 0x007674dc;
            last = 0x0076b6dc;
        } else {
            g_dwTyreMarks_MidBankPtr = 0x007900dc;
            last = 0x007942dc;
        }
    }
    g_dwTyreMarks_FarBankPtr = last;
    r->eax = last;
}
GP4_IMPL(0x0050f924, TyreMarks_SelectBankPtrsForView_CF, "regs(cf:u32[0..1]) -> (eax); gfields={0x00645950:u32{=0,1,2}}")
