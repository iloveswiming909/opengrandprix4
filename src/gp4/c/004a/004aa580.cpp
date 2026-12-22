#include <gp4/gp4.h>
#include <gp4/x87.h>

// Copies the count at 0x00a66354 to 0x0064b2bc, then sets the level bounds
// 0x0064b2c8/0x0064b2cc from the scaled counts at 0x00a66358/0x00a6635c
// (or to 10.0/9.0 while the graphics-calibration test flag 0x0082fd31 is set),
// the rates 0x0064b2c0/0x0064b2c4 from 0x00a66360/0x00a66364, and the level
// 0x0064b2b8 to 1.0. It then writes the ten floats at 0x00a64e68 interpolated
// between rows floor(2.0) and floor(2.0)+1 (capped at 2) of the 3x10 float
// table at 0x0064b2d8, with fraction [0x005f06ac] - floor(2.0).
// FUNCTION: GP4 0x004aa580
void __cdecl FUN_004aa580() {
    using namespace gp4::x87;
    GP4_GLOBAL(uint32_t, 0x0064b2bc) = GP4_GLOBAL(uint32_t, 0x00a66354);
    if (GP4_GLOBAL(uint8_t, 0x0082fd31) == 0) {
        GP4_GLOBAL(float, 0x0064b2c8) = narrow_f32(ext_i64(static_cast<int64_t>(GP4_GLOBAL(uint32_t, 0x00a66358))) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
        GP4_GLOBAL(float, 0x0064b2cc) = narrow_f32(ext_i64(static_cast<int64_t>(GP4_GLOBAL(uint32_t, 0x00a6635c))) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
    } else {
        GP4_GLOBAL(uint32_t, 0x0064b2c8) = 0x41200000u;
        GP4_GLOBAL(uint32_t, 0x0064b2cc) = 0x41100000u;
    }
    GP4_GLOBAL(float, 0x0064b2c0) = narrow_f32(ext_i64(static_cast<int64_t>(GP4_GLOBAL(uint32_t, 0x00a66360))) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
    GP4_GLOBAL(uint32_t, 0x0064b2b8) = 0x3f800000u;
    GP4_GLOBAL(float, 0x0064b2c4) = narrow_f32(ext_i64(static_cast<int64_t>(GP4_GLOBAL(uint32_t, 0x00a66364))) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));

    const double fl = gp4::cdecl_<0x005db88c, double>(2.0);
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, ext(fl));
    gp4::call_regs(0x005daabc, c);
    const uint32_t row = c.eax;
    const Ext frac = ext_f32(GP4_GLOBAL(float, 0x005f06ac)) - ext_i64(static_cast<int64_t>(row));
    uint32_t hi = row + 1u;
    if (hi > 2u)
        hi = 2u;
    uint32_t lo = row;
    if (lo > 2u)
        lo = 2u;
    const float* a = GP4_ARRAY(float, 0x0064b2d8) + lo * 10u;
    const float* b = GP4_ARRAY(float, 0x0064b2d8) + hi * 10u;
    float* out = GP4_ARRAY(float, 0x00a64e68);
    for (int k = 0; k < 10; k++)
        out[k] = narrow_f32((ext_f32(b[k]) - ext_f32(a[k])) * frac + ext_f32(a[k]));
}
GP4_IMPL(0x004aa580, FUN_004aa580, "cdecl() -> void; gfields={0x0082fd31:u8{=0,1}, 0x00a66354:u32[0..100], 0x00a66358:u32[0..100], 0x00a6635c:u32[0..100], 0x00a66360:u32[0..100], 0x00a66364:u32[0..100], 0x0064b2d8*30/4:f32[-10..10], 0x00a64e68*10/4:f32[-10..10]}")
