#include <gp4/gp4.h>

// `mov byte [0x00838e3e], 0; ret`: clears the mode byte. Every register and flag comes back as the caller
// left it (hand-written callers keep ecx/edx across the call), so this is in the registers convention.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054ef3e
void __cdecl Tooltip_ResetState(gp4::Regs* r) {
    (void)r;
    GP4_GLOBAL(uint8_t, 0x00838e3e) = 0u;
}
GP4_IMPL(0x0054ef3e, Tooltip_ResetState, "regs(eax:u32) -> (eax); globals=fuzz:i32")
