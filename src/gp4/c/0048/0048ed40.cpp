#include <gp4/gp4.h>
#include <gp4/x87.h>


// Fills slot `index` (stride 0x540) of a renderer object with a rectangle description:
// corner points (x0,y0,x1,y1), texture coordinates and scaled copies.
// FUNCTION: GP4 0x0048ed40
void __fastcall FUN_0048ed40(uint8_t* self, void* /*edx*/, int index, uint32_t tag, int x0, int y0,
                             int x1, int y1, int u0, int v0, int u1, int v1) {
    using namespace gp4::x87;
    float sx0 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0848)) * ext_i32(x0));
    float sy0 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0790)) * ext_i32(y0));
    float sx1 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0848)) * ext_i32(x1));
    float sy1 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0790)) * ext_i32(y1));
    uint8_t* p = self + index * 0x540;
    GP4_FIELD(uint32_t, p, 0x2760) = tag;
    GP4_FIELD(uint32_t, p, 0x224c) = 0;
    GP4_FIELD(uint32_t, p, 0x242c) = 0;
    GP4_FIELD(uint32_t, p, 0x2240) = 0;
    GP4_FIELD(uint32_t, p, 0x2224) = 6;
    GP4_FIELD(uint32_t, p, 0x2228) = 2;
    GP4_FIELD(uint32_t, p, 0x2234) = 0;
    GP4_FIELD(uint32_t, p, 0x2414) = 0;
    GP4_FIELD(uint32_t, p, 0x2420) = 0;
    float fx0 = (float)x0, fy0 = (float)y0, fx1 = (float)x1, fy1 = (float)y1;
    float fu0 = (float)u0, fv0 = (float)v0, fu1 = (float)u1, fv1 = (float)v1;
    GP4_FIELD(float, p, 0x222c) = fx0;
    GP4_FIELD(float, p, 0x2230) = fy0;
    GP4_FIELD(float, p, 0x240c) = fu0;
    GP4_FIELD(float, p, 0x2238) = fx1;
    GP4_FIELD(float, p, 0x223c) = fy0;
    GP4_FIELD(float, p, 0x2410) = fv0;
    GP4_FIELD(float, p, 0x2244) = fx0;
    GP4_FIELD(float, p, 0x2418) = fu1;
    GP4_FIELD(float, p, 0x2248) = fy1;
    GP4_FIELD(float, p, 0x241c) = fv0;
    GP4_FIELD(float, p, 0x2424) = fu0;
    GP4_FIELD(float, p, 0x2428) = fv1;
    GP4_FIELD(float, p, 0x2250) = fx0;
    GP4_FIELD(float, p, 0x2254) = fy1;
    GP4_FIELD(uint32_t, p, 0x2258) = 0;
    GP4_FIELD(float, p, 0x2430) = fu0;
    GP4_FIELD(float, p, 0x2434) = fv1;
    GP4_FIELD(uint32_t, p, 0x2438) = 0;
    GP4_FIELD(float, p, 0x225c) = fx1;
    GP4_FIELD(float, p, 0x2260) = fy0;
    GP4_FIELD(float, p, 0x2268) = fx1;
    GP4_FIELD(uint32_t, p, 0x2270) = 0;
    GP4_FIELD(float, p, 0x226c) = fy1;
    GP4_FIELD(uint32_t, p, 0x2264) = 0;
    GP4_FIELD(uint32_t, p, 0x2450) = 0;
    GP4_FIELD(float, p, 0x243c) = fu1;
    GP4_FIELD(float, p, 0x2440) = fv0;
    GP4_FIELD(uint32_t, p, 0x2444) = 0;
    GP4_FIELD(float, p, 0x2448) = fu1;
    GP4_FIELD(float, p, 0x244c) = fv1;
    GP4_FIELD(float, p, 0x261c) = sx0;
    GP4_FIELD(float, p, 0x2620) = sy0;
    GP4_FIELD(float, p, 0x2624) = sx1;
    GP4_FIELD(float, p, 0x2628) = sy0;
    GP4_FIELD(float, p, 0x262c) = sx0;
    GP4_FIELD(float, p, 0x2630) = sy1;
    GP4_FIELD(float, p, 0x2634) = sx0;
    GP4_FIELD(float, p, 0x2638) = sy1;
    GP4_FIELD(float, p, 0x263c) = sx1;
    GP4_FIELD(float, p, 0x2640) = sy0;
    GP4_FIELD(float, p, 0x2644) = sx1;
    GP4_FIELD(float, p, 0x2648) = sy1;
}
GP4_IMPL(0x0048ed40, FUN_0048ed40, "thiscall(ptr[0x5200]:bytes, i32[0..8], u32, i32[-2000..2000], i32[-2000..2000], i32[-2000..2000], i32[-2000..2000], i32[-2000..2000], i32[-2000..2000], i32[-2000..2000], i32[-2000..2000]) -> void")
