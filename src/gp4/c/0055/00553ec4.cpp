#include <gp4/gp4.h>

#define g_dwTrackBuild_ArrayEndPtr GP4_ARRAY(uint8_t, 0x00866eb8)  // first byte of the build state
#define DAT_00874e04 GP4_ARRAY(uint8_t, 0x00874e04)                // its end
#define DAT_00894240 GP4_ARRAY(uint8_t, 0x00894240)                // first byte of the segment records
#define g_abPalShadeD3D_DarkestRepeat_10x32 GP4_ARRAY(uint8_t, 0x009221c0)  // their end

// Clears the track build state and the segment records; ebx is the write cursor and leaves at the
// end of the segment records.
// FUNCTION: GP4 0x00553ec4
void __cdecl TrackBuild_ClearSessionWorkAreas(gp4::Regs* r) {
    uint32_t& cursor = r->ebx;
    for (cursor = (uint32_t)g_dwTrackBuild_ArrayEndPtr; cursor != (uint32_t)DAT_00874e04; cursor++) {
        *(uint8_t*)cursor = 0;
    }
    for (cursor = (uint32_t)DAT_00894240; cursor != (uint32_t)g_abPalShadeD3D_DarkestRepeat_10x32; cursor++) {
        *(uint8_t*)cursor = 0;
    }
}
GP4_IMPL(0x00553ec4, TrackBuild_ClearSessionWorkAreas, "regs() -> (eax, ecx, edx, ebx); maxinsn=8000000; gfields={0x00866eb8*4083/14:u32, 0x00894240*4095/142:u32}")
