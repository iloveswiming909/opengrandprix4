#include <gp4/gp4.h>

// Resets four 16-bit words at 0x0066d882..0x0066d888: [0x66d888] = 0, the other three = 0x8000.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051ffe2
void __cdecl PitAnim_ResetAllOff() {
    GP4_GLOBAL(uint16_t, 0x0066d888) = 0u;
    GP4_GLOBAL(uint16_t, 0x0066d884) = 0x8000u;
    GP4_GLOBAL(uint16_t, 0x0066d882) = 0x8000u;
    GP4_GLOBAL(uint16_t, 0x0066d886) = 0x8000u;
}
GP4_IMPL(0x0051ffe2, PitAnim_ResetAllOff, "cdecl() -> void; globals=fuzz:i32")
