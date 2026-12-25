#include <gp4/gp4.h>
#include <gp4/x87.h>

namespace x = gp4::x87;

// Writes to `outB` the unit direction from (bx,by) to (ax,ay) and to `outA` the unit direction from
// (ax,ay) to (cx,cy); (0,1) when too short. al = 1 unless the squared a-b distance is below the limit;
// the rest of eax is what the original leaves there (outA's upper half and the FPU status byte).
// Kept out of line so that no temporary lands in the caller's argument slots.
static __declspec(noinline) int Calc(float ax, float ay, float bx, float by, float cx, float cy,
                                     float* outA, float* outB, float* sumOut) {
    float d[2];
    d[0] = x::narrow_f32(x::ext_f32(ax) - x::ext_f32(bx));
    x::Ext dyExt = x::ext_f32(ay) - x::ext_f32(by);
    d[1] = x::narrow_f32(dyExt);
    x::Ext sum = dyExt * x::ext_f32(d[1]) + x::ext_f32(d[0]) * x::ext_f32(d[0]);
    *sumOut = x::narrow_f32(sum);
    float s1 = *sumOut;
    if ((x::fcom(x::ext_f32(s1), x::ext_f32(GP4_GLOBAL(float, 0x005f04e4))) & 0x500) == 0x100) {
        outB[0] = 0.0f;
        outB[1] = 1.0f;
    } else {
        x::Ext k = x::ext_f32(GP4_GLOBAL(float, 0x005f0428)) / x::fsqrt(x::ext_f32(s1));
        outB[0] = x::narrow_f32(x::ext_f32(d[0]) * k);
        outB[1] = x::narrow_f32(k * x::ext_f32(d[1]));
    }
    x::Ext ex = x::ext_f32(cx) - x::ext_f32(ax);
    x::Ext ey = x::ext_f32(cy) - x::ext_f32(ay);
    x::Ext sum2 = ey * ey + ex * ex;
    if ((x::fcom(sum2, x::ext_f32(GP4_GLOBAL(float, 0x005f04e4))) & 0x500) == 0x100) {
        outA[0] = 0.0f;
        outA[1] = 1.0f;
    } else {
        x::Ext k = x::ext_f32(GP4_GLOBAL(float, 0x005f0428)) / x::fsqrt(sum2);
        outA[0] = x::narrow_f32(k * ex);
        outA[1] = x::narrow_f32(k * ey);
    }
    uint32_t sw = x::fcom(sum, x::ext_f32(GP4_GLOBAL(float, 0x005f0de4)));
    uint32_t al = ((sw & 0x500) == 0x100) ? 0u : 1u;
    return static_cast<int>((reinterpret_cast<uint32_t>(outA) & 0xffff0000u) | (sw & 0xff00u) | al);
}

// FUNCTION: GP4 0x004e82f0
int __cdecl Crew_CalcDirVectors_IsDistAtLeast3m_AL(float ax, float ay, float bx, float by, float cx,
                                                  float cy, float* outA, float* outB) {
    return Calc(ax, ay, bx, by, cx, cy, outA, outB, &bx);
}
GP4_IMPL(0x004e82f0, Crew_CalcDirVectors_IsDistAtLeast3m_AL, "cdecl(f32{=0.0,1.0,1.5,3.0,10.0,-4.0,100.25}, f32{=0.0,1.0,1.5,3.0,10.0,-4.0,0.3}, f32{=0.0,1.0,1.5,3.0,10.0,-4.0,100.25}, f32{=0.0,1.0,1.5,3.0,10.0,-4.0,0.3}, f32{=0.0,1.0,1.5,3.0,10.0,-4.0,100.25}, f32{=0.0,1.0,1.5,3.0,10.0,-4.0,0.3}, ptr[0x10]:bytes, ptr[0x10]:bytes) -> i32")
