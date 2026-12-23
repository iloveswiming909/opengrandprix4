#include <gp4/gp4.h>

// Adds a point to the lap chart line: stores the value at 0x00abbc80, then converts 0x23b - y to float
// and appends it to the float array at 0x00aa35a0 (count at 0x00abbc74). The first call of a line stores
// two points (from the 4th and 2nd arguments) and sets the count to 2.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fe8e0
void __stdcall LapChartGui_AddLinePoint(uint32_t value, int32_t y, int32_t unused, int32_t startY) {
    GP4_GLOBAL(uint32_t, 0x00abbc80) = value;
    uint32_t count = GP4_GLOBAL(uint32_t, 0x00abbc74);
    if (count == 0) {
        GP4_GLOBAL(uint32_t, 0x00abbc74) = 2;
        GP4_GLOBAL(float, 0x00aa35a0) = (float)(uint32_t)(0x23b - startY);
        GP4_GLOBAL(float, 0x00aa35a4) = (float)(uint32_t)(0x23b - y);
    } else {
        ++count;
        GP4_GLOBAL(uint32_t, 0x00abbc74) = count;
        GP4_ARRAY(float, 0x00aa359c)[count] = (float)(uint32_t)(0x23b - y);
    }
}
GP4_IMPL(0x004fe8e0, LapChartGui_AddLinePoint,
         "stdcall(i32, i32, i32, i32) -> void; globals=fuzz:i32; gfields={0x00abbc74:u32[0..40]}")
