#include <gp4/gp4.h>

// Reads the low two bits of the dword at 0x007ab0ec and returns 3 when both are set, else 0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052beab
uint32_t __cdecl JoyCal_GetDevA_XYCalibrated_RetEAX() {
    uint32_t bits = GP4_GLOBAL(uint32_t, 0x007ab0ec) & 3u;
    if (bits != 3u) {
        bits = 0u;
    }
    return bits;
}
GP4_IMPL(0x0052beab, JoyCal_GetDevA_XYCalibrated_RetEAX, "cdecl() -> i32; globals=fuzz:i32")
