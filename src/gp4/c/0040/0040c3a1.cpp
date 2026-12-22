#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nTrackWet_ForcedRainLevel_Debug.
// FUNCTION: GP4 0x0040c3a1
// Tail wrapper: `call 0x0040c3a7 ; ret` (clamps eax to 0..11 into g_nTrackWet_ForcedRainLevel_Debug; eax and the
// flags come straight back from the callee).
void __cdecl Weather_SetForcedRainLevel_Thunk_Unused(gp4::Regs* r) {
    gp4::call_regs(0x0040c3a7, *r);
}
GP4_IMPL(0x0040c3a1, Weather_SetForcedRainLevel_Thunk_Unused, "regs(eax:i32[-4..20]) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
