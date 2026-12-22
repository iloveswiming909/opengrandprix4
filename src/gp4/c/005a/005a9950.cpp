#include <gp4/gp4.h>
#include <gp4/x87.h>

// Builds a 4x4 (rows of 4 floats, last row column zero) view-style matrix from a position (p1..p3), a
// first axis (p4..p6) and a second axis (p7..p9): the first column holds the cross product of the two
// axes, then the axes; the last row holds minus the position projected on each column.
// FUNCTION: GP4 0x005a9950
int32_t __stdcall Matrix_BuildViewBasis(float p1, float p2, float p3, float p4, float p5, float p6, float p7, float p8, float p9, float* out) {
    using namespace gp4::x87;
    if (out == 0) {
        return 0;
    }
    out[3] = 0.0f;
    out[1] = p7;
    Ext a = ext_f32(p6) * ext_f32(p8) - ext_f32(p5) * ext_f32(p9);
    out[2] = p4;
    out[5] = p8;
    Ext b = ext_f32(p4) * ext_f32(p9) - ext_f32(p6) * ext_f32(p7);
    out[6] = p5;
    out[9] = p9;
    Ext c = ext_f32(p5) * ext_f32(p7) - ext_f32(p4) * ext_f32(p8);
    out[7] = 0.0f;
    out[10] = p6;
    out[11] = 0.0f;
    out[0] = narrow_f32(a);
    out[4] = narrow_f32(b);
    out[8] = narrow_f32(c);
    out[12] = narrow_f32(fchs(a * ext_f32(p1) + b * ext_f32(p2) + c * ext_f32(p3)));
    out[13] = narrow_f32(fchs(ext_f32(p1) * ext_f32(p7) + ext_f32(p2) * ext_f32(p8) + ext_f32(p3) * ext_f32(p9)));
    out[14] = narrow_f32(fchs(ext_f32(p1) * ext_f32(p4) + ext_f32(p2) * ext_f32(p5) + ext_f32(p3) * ext_f32(p6)));
    return (int32_t)(((uint32_t)(uintptr_t)out & ~0xffu) | 1u);
}
GP4_IMPL(0x005a9950, Matrix_BuildViewBasis, "stdcall(f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], nptr[0x40]:bytes) -> i32")
