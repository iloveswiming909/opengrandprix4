#include <gp4/gp4.h>

// Stores its two stack arguments in the globals at 0x00b2dcec and 0x00b2dcf4.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005b4f00
void __cdecl GP2001Menu_SetStartMusicAndSfxVolume(int32_t first, int32_t second) {
    GP4_GLOBAL(int32_t, 0x00b2dcec) = first;
    GP4_GLOBAL(int32_t, 0x00b2dcf4) = second;
}
GP4_IMPL(0x005b4f00, GP2001Menu_SetStartMusicAndSfxVolume, "cdecl(i32, i32) -> void; globals=fuzz:i32")
