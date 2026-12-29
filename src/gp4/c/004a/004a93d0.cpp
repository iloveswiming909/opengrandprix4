#include <gp4/gp4.h>

// Builds the shaded copies of the 32 palette colours at 0x00a64808: eight rows of 32, row n scaled by the
// percentage n of the table at 0x0064ad44. Every row is made from the first one, which is scaled in place first.
// FUNCTION: GP4 0x004a93d0
void __cdecl FUN_004a93d0() {
    const uint32_t* base = GP4_ARRAY(const uint32_t, 0x00a64808);
    uint32_t* out = GP4_ARRAY(uint32_t, 0x00a64808);
    const uint32_t* percent = GP4_ARRAY(const uint32_t, 0x0064ad44);
    for (int row = 0; row < 8; row++) {
        const uint32_t scale = percent[row];
        for (int i = 0; i < 32; i++) {
            const uint32_t colour = base[i];
            const uint32_t red = (colour & 0xff0000) * scale / 100 & 0xff0000;
            const uint32_t blue = (colour & 0xff) * scale / 100 & 0xff;
            const uint32_t green = (colour & 0xff00) * scale / 100 & 0xff00;
            *out++ = red | blue | green;
        }
    }
}
GP4_IMPL(0x004a93d0, FUN_004a93d0, "cdecl() -> void; gfields={0x0064ad44*8/4:u32[0..100], 0x00a64808*32/4:u32}")
