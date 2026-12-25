#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

// Fills five 6-float records describing a closed rectangle outline (x, y, 1, 1, colour),
// forcing a minimum extent on each axis. Returns the end of the written data.
// FUNCTION: GP4 0x00464190
float* __cdecl FUN_00464190(float* out, float x0, float x1, float y0, float y1, float colour) {
    if (!(x1 > x0 + DAT_005f0428)) {
        x1 = x0 + DAT_005f0428;
    }
    if (!(y1 > y0 + DAT_005f0428)) {
        y1 = y0 + DAT_005f0428;
    }
    out[5] = x1;
    out[6] = y0;
    out[10] = x0;
    out[11] = y1;
    out[15] = x1;
    out[16] = y0;
    out[20] = x1;
    out[0] = x0;
    out[21] = y1;
    out[1] = y0;
    out[25] = x0;
    out[4] = colour;
    out[2] = 1.0f;
    out[3] = 1.0f;
    out[7] = 1.0f;
    out[8] = 1.0f;
    out[9] = colour;
    out[12] = 1.0f;
    out[13] = 1.0f;
    out[14] = colour;
    out[17] = 1.0f;
    out[18] = 1.0f;
    out[19] = colour;
    out[22] = 1.0f;
    out[23] = 1.0f;
    out[24] = colour;
    out[26] = y1;
    out[27] = 1.0f;
    out[28] = 1.0f;
    out[29] = colour;
    return out + 30;
}
GP4_IMPL(0x00464190, FUN_00464190, "cdecl(ptr[0x80]:bytes, f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100]) -> i32")
