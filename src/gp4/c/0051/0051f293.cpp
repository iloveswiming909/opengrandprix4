#include <gp4/gp4.h>

// Tail wrapper: `call 0x005146b3 ; ret`. The callee (pushal/popal) preserves every register; the flags
// are those of its `test byte [0x66d7a4], 0xff` or of the last flag writer of its drawing call.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f293
void __cdecl HudSprite_DrawFrameIfCockpitView_Thunk(gp4::Regs* r) {
    gp4::call_regs(0x005146b3, *r);
}
GP4_IMPL(0x0051f293, HudSprite_DrawFrameIfCockpitView_Thunk, "regs(eax:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
