#include <gp4/gp4.h>
#include <gp4/x87.h>

// 4x4 matrix product out = a * b for affine matrices (last column set to 0,0,0,1).
// FUNCTION: GP4 0x004f3c60
void __stdcall FUN_004f3c60(float* out, const float* a, const float* b) {
    out[0] = a[0] * b[0] + a[2] * b[8] + b[4] * a[1];
    out[4] = a[6] * b[8] + b[0] * a[4] + a[5] * b[4];
    out[8] = a[9] * b[4] + a[8] * b[0] + a[10] * b[8];
    out[12] = a[14] * b[8] + b[4] * a[13] + a[12] * b[0] + b[12];
    out[1] = a[0] * b[1] + b[5] * a[1] + b[9] * a[2];
    out[5] = b[5] * a[5] + b[1] * a[4] + b[9] * a[6];
    out[9] = b[9] * a[10] + b[5] * a[9] + a[8] * b[1];
    out[13] = a[14] * b[9] + b[5] * a[13] + a[12] * b[1] + b[13];
    out[2] = b[10] * a[2] + b[2] * a[0] + b[6] * a[1];
    out[6] = a[5] * b[6] + b[2] * a[4] + b[10] * a[6];
    out[10] = b[10] * a[10] + a[8] * b[2] + a[9] * b[6];
    float t = a[12] * b[2] + a[14] * b[10] + a[13] * b[6] + b[14];
    out[15] = 1.0f;
    out[11] = 0.0f;
    out[7] = 0.0f;
    out[3] = 0.0f;
    out[14] = t;
}
GP4_IMPL(0x004f3c60, FUN_004f3c60, "stdcall(ptr[0x40]:f32, ptr[0x40]:f32, ptr[0x40]:f32) -> void")
