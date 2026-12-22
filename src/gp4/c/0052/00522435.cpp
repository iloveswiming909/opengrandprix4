#include <gp4/gp4.h>

// Stores the word [0x007ad892] & [0x00679b5a] to the word 0x0066d8b4. eax is saved and restored
// (push/pop) and ecx/edx are untouched, so callers see all three registers as they came in.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00522435
void __cdecl DrvAid_RecalcActiveMask(gp4::Regs* r) {
    (void)r;
    GP4_GLOBAL(uint16_t, 0x0066d8b4) = (uint16_t)(GP4_GLOBAL(uint16_t, 0x007ad892) & GP4_GLOBAL(uint16_t, 0x00679b5a));
}
GP4_IMPL(0x00522435, DrvAid_RecalcActiveMask, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32")
