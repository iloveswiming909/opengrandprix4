#include <gp4/gp4.h>

#define DAT_00645950 GP4_GLOBAL(uint32_t, 0x00645950)
#define DAT_0073d241 GP4_GLOBAL(uint8_t, 0x0073d241)
#define DAT_0073d250 GP4_GLOBAL(uint32_t, 0x0073d250)
#define DAT_0073d254 GP4_GLOBAL(uint32_t, 0x0073d254)
#define DAT_0073d258 GP4_GLOBAL(uint32_t, 0x0073d258)

// Selects one of two sets of table pointers (+0x73d250/254/258) and the flag byte at 0x0073d241
// (0xff when the carry flag is set on entry, 0 otherwise); the second pair depends on whether
// currentView (0x00645950) is 1. eax is left holding the last pointer written (0x73d250's value).
// FUNCTION: GP4 0x0050f924
void __cdecl FUN_0050f924(gp4::Regs* r) {
    const bool carry = (r->eflags & 1u) != 0;
    const bool view1 = DAT_00645950 == 1;
    uint32_t last;
    if (carry) {
        DAT_0073d241 = 0xff;
        DAT_0073d258 = 0x007738dc;
        if (view1) {
            DAT_0073d254 = 0x00783adc;
            last = 0x00787cdc;
        } else {
            DAT_0073d254 = 0x0079c4dc;
            last = 0x007a06dc;
        }
    } else {
        DAT_0073d241 = 0;
        DAT_0073d258 = 0x007572dc;
        if (view1) {
            DAT_0073d254 = 0x007674dc;
            last = 0x0076b6dc;
        } else {
            DAT_0073d254 = 0x007900dc;
            last = 0x007942dc;
        }
    }
    DAT_0073d250 = last;
    r->eax = last;
}
GP4_IMPL(0x0050f924, FUN_0050f924, "regs(cf:u32[0..1]) -> (eax); gfields={0x00645950:u32{=0,1,2}}")
