#include <gp4/gp4.h>

// pushal wrapper: copies the dword at +0x24 of the selected car record [0x00679d30] to
// 0x00a6987c. Every register is restored by popal and no flag is written.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005166c5
void __cdecl HudBridge_GetViewCarCurLapSplit2Ms(gp4::Regs* /*r*/) {
    const uint32_t car = GP4_GLOBAL(uint32_t, 0x00679d30);
    GP4_GLOBAL(uint32_t, 0x00a6987c) = GP4_FIELD(uint32_t, car, 0x24);
}
GP4_IMPL(0x005166c5, HudBridge_GetViewCarCurLapSplit2Ms, "regs() -> (); globals=layout=carbg_0066fef0+state_0044334d")
