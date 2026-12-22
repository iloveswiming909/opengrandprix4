#include <gp4/gp4.h>
#include <gp4/x87.h>

// Barycentric test: is the point (x5, z5)-(x6,z6) offset inside the triangle spanned by the first
// four points' deltas, i.e. both coordinates strictly between DAT_005f0420 and DAT_005f0428.
// Returns the last x87 status bits in the high half like the original (low byte is the result).
// FUNCTION: GP4 0x004dedf0
int32_t __stdcall Geom_PointInTriangle2D(float p1, float p2, float p3, float p4, float p5, float p6, float p7, float p8) {
    using namespace gp4::x87;
    Ext a = ext_f32(p3) - ext_f32(p1);
    Ext b = ext_f32(p8) - ext_f32(p6);
    float c = narrow_f32(ext_f32(p4) - ext_f32(p2));
    Ext d = ext_f32(p7) - ext_f32(p5);
    Ext den = b * a - d * ext_f32(c);
    float e = narrow_f32(ext_f32(p2) - ext_f32(p6));
    float g = narrow_f32(ext_f32(p1) - ext_f32(p5));
    float r = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) / den);
    float u = narrow_f32((ext_f32(e) * d - ext_f32(g) * b) * ext_f32(r));
    float v = narrow_f32((ext_f32(e) * a - ext_f32(g) * ext_f32(c)) * ext_f32(r));
    Ext lo = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    Ext hi = ext_f32(GP4_GLOBAL(float, 0x005f0428));
    uint16_t sw = fcom(ext_f32(u), lo);
    if ((sw & 0x4100) != 0) return sw & 0x4100;
    sw = fcom(ext_f32(u), hi);
    if ((sw & 0x500) != 0x100) return sw;
    sw = fcom(ext_f32(v), lo);
    if ((sw & 0x4100) != 0) return sw & 0x4100;
    sw = fcom(ext_f32(v), hi);
    if ((sw & 0x500) != 0x100) return sw;
    return (sw & 0xff00) | 1;
}
GP4_IMPL(0x004dedf0, Geom_PointInTriangle2D, "stdcall(f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4]) -> i32")
