#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040c544
int __cdecl SkyLight_GetLevel0to255_RetEAX() {
    int value = static_cast<int>(GP4_GLOBAL(uint32_t, 0x0063b838) >> 8);
    if (value > 0xff) {
        value = 0xff;
    }
    return value;
}
GP4_IMPL(0x0040c544, SkyLight_GetLevel0to255_RetEAX, "cdecl() -> i32; globals=fuzz:i32")
