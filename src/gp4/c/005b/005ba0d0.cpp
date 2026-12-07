#include <gp4/gp4.h>

// Widens count signed bytes from source into 16-bit words at dest; returns count (0 when count <= 0).
// FUNCTION: GP4 0x005ba0d0
int32_t __stdcall FUN_005ba0d0(int16_t* dest, const int8_t* source, int32_t count) {
    int32_t i = 0;
    if (count > 0) {
        do {
            dest[i] = (int16_t)source[i];
            i++;
        } while (i < count);
    }
    return i;
}
GP4_IMPL(0x005ba0d0, FUN_005ba0d0, "stdcall(ptr[0x80]:bytes, ptr[0x40]:bytes, i32[-2..30]) -> i32")
