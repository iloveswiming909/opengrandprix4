#include <gp4/gp4.h>

// Copies the dword at 0x00891504 to the global at 0x00679d20; eax keeps the value.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051ff93
void __cdecl Cam_ResetMainTrackSegToFirstSeg(gp4::Regs* r) {
    const uint32_t value = GP4_GLOBAL(uint32_t, 0x00891504);
    GP4_GLOBAL(uint32_t, 0x00679d20) = value;
    r->eax = value;
}
GP4_IMPL(0x0051ff93, Cam_ResetMainTrackSegToFirstSeg, "regs() -> (eax); globals=fuzz:i32")
