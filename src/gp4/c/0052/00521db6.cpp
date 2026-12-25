#include <gp4/gp4.h>

// Toggles the pit board's frozen-game state: opens screen 9, or, when that screen is active, runs
// the frozen-game loop and returns to the parent screen. pushal/popal: registers unchanged.
// Name: provisional, from gp4-decomp (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00521db6
void __cdecl PitLcd_ToggleFreezeGameScreen(gp4::Regs* r) {
    if (GP4_GLOBAL(uint8_t, 0x007aafd4) != 0) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x00852d6a) == 0) {
        if (GP4_GLOBAL(uint8_t, 0x00852d94) != 0 || GP4_GLOBAL(uint8_t, 0x0066d8a1) == 0) {
            return;
        }
    }
    if ((GP4_GLOBAL(uint8_t, 0x00852d6a) ^= 0x80) == 0) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x00852d99) != 0xff) {
        GP4_GLOBAL(uint8_t, 0x00852d6a) ^= 0x80;
        GP4_GLOBAL(uint32_t, 0x0066d8d8) = 9;
        GP4_GLOBAL(uint32_t, 0x008660a0) = 9;
        GP4_GLOBAL(uint32_t, 0x008660a4) = 0;
        GP4_GLOBAL(uint32_t, 0x0066d8dc) = 0;
        GP4_GLOBAL(uint32_t, 0x0066d8e0) = 0;
        GP4_GLOBAL(uint8_t, 0x0066d8e6) = 0xff;
        GP4_FIELD(uint8_t, r->esi, 0x88) |= 0x80;
        GP4_GLOBAL(uint8_t, 0x0066d8e6) = 0xff;
        GP4_GLOBAL(uint8_t, 0x00852d99) = 0xff;
        GP4_GLOBAL(uint8_t, 0x006f3b7d) = 0xff;
        GP4_GLOBAL(uint8_t, 0x00852d70) = 0x80;
        GP4_GLOBAL(uint32_t, 0x00852d64) = 0;
        GP4_GLOBAL(uint32_t, 0x0088ff40) = 0;
        GP4_GLOBAL(uint8_t, 0x0088ff45) = 0;
        return;
    }
    gp4::Regs c = *r;
    gp4::call_regs(0x005188bc, c);
    GP4_GLOBAL(uint8_t, 0x00852d99) = 0;
    gp4::call_regs(0x00524273, c);
    gp4::call_regs(0x005204d0, c);
    GP4_GLOBAL(uint8_t, 0x00852d6a) = 0;
    if (GP4_GLOBAL(uint8_t, 0x00852d99) != 0xff) {
        gp4::call_regs(0x00521d6f, c);
    }
}
GP4_IMPL(0x00521db6, PitLcd_ToggleFreezeGameScreen, "regs(esi:ptr[0x90]:bytes) -> (); globals=fuzz:i32+layout=rows_00520584+fill_005204d0+links_00521d6f;gfields={0x007aafd4:u8{=0,0,0,1}, 0x00852d6a:u8{=0,0,0x80,1}, 0x00852d94:u8{=0,0,1}, 0x0066d8a1:u8{=0,1,1}, 0x00852d99:u8{=0,0xff}}")
