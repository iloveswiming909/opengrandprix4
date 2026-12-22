#include <gp4/gp4.h>

// pushal wrapper: sets the [0x006b35f0] bytes starting at the pointer [0x006975cc] to 1 (rep stosb with
// al = 1, direction flag clear). popal restores every GPR; rep stosb writes no flag.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00541fad
void __cdecl Datalogging_FillWorkspaceWith01(gp4::Regs* /*r*/) {
    uint8_t* cursor = GP4_GLOBAL(uint8_t*, 0x006975cc);
    uint32_t count = GP4_GLOBAL(uint32_t, 0x006b35f0);
    while (count != 0u) {
        *cursor = 1u;
        ++cursor;
        --count;
    }
}
GP4_IMPL(0x00541fad, Datalogging_FillWorkspaceWith01, "regs() -> (); globals=fuzz:i32+layout=fill_00541fad")
