#include <gp4/gp4.h>

// Copies the 6 bytes at 0x00831d07 over the 6 bytes at 0x00831cfd (`rep movsb`, direction flag
// clear). ecx/esi/edi are saved and restored; the flags are untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00549811
void __cdecl LapChart_SelectHighlight_TopGrid(gp4::Regs* /*r*/) {
    const uint8_t* src = &GP4_GLOBAL(uint8_t, 0x00831d07);
    uint8_t* dst = &GP4_GLOBAL(uint8_t, 0x00831cfd);
    for (int i = 0; i < 6; ++i) {
        dst[i] = src[i];
    }
}
GP4_IMPL(0x00549811, LapChart_SelectHighlight_TopGrid, "regs() -> (); globals=fuzz:i32+layout=src_00831d07")
