#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;

// Subtracts the wrap span [0x005f0f8c] when the value is above [0x005f0f90] (fcom, C3|C0 clear).
static inline Ext FUN_004e5600_Wrap(const Ext& v) {
    if ((gp4::x87::fcom(v, ext_f32(GP4_GLOBAL(float, 0x005f0f90))) & 0x4100u) == 0) {
        return v - ext_f32(GP4_GLOBAL(float, 0x005f0f8c));
    }
    return v;
}

// Loads the record pointer for slot `index` from the 22-entry table 0x00a955bc into 0x00a69878,
// lets 0x0051fa72 copy its linked record's two integer coordinate pairs to 0x00a6987c..0x00a69888,
// stores 0x00a6988c through extra, converts both pairs to floats (scale, wrap, unit scale) and
// writes to out the pair nearer to (x, z).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004e5600
static __declspec(noinline) void FUN_004e5600_Body(int index, float x, float z, float* out,
                                                   uint32_t* extra) {
    GP4_GLOBAL(uint32_t, 0x00a69878) = GP4_ARRAY(uint32_t, 0x00a955bc)[index];
    gp4::Regs regs = {};
    gp4::call_regs(0x0051fa72, regs);
    *extra = GP4_GLOBAL(uint32_t, 0x00a6988c);

    const Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0a38));
    const Ext unit = ext_f32(GP4_GLOBAL(float, 0x005f082c));

    // First pair.
    const float a0 = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a6987c)) * scale);
    Ext a1 = ext_i32(GP4_GLOBAL(int32_t, 0x00a69880)) * scale;
    const Ext a0w = FUN_004e5600_Wrap(ext_f32(a0));
    a1 = FUN_004e5600_Wrap(a1);
    const float ax = narrow_f32(a0w * unit);
    const Ext aye = a1 * unit;
    const Ext dx1 = ext_f32(x) - ext_f32(ax);
    const Ext dy1 = ext_f32(z) - aye;
    const Ext d1 = dy1 * dy1 + dx1 * dx1;

    // Second pair.
    const float b0 = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a69884)) * scale);
    Ext b1 = ext_i32(GP4_GLOBAL(int32_t, 0x00a69888)) * scale;
    const Ext b0w = FUN_004e5600_Wrap(ext_f32(b0));
    b1 = FUN_004e5600_Wrap(b1);
    const float bx = narrow_f32(b0w * unit);
    const float by = narrow_f32(b1 * unit);
    const Ext dx2 = ext_f32(x) - ext_f32(bx);
    const Ext dy2 = ext_f32(z) - ext_f32(by);
    const Ext d2 = dy2 * dy2 + dx2 * dx2;

    if ((gp4::x87::fcom(d1, d2) & 0x0500u) == 0x0100u) {
        out[0] = ax;
        out[1] = narrow_f32(aye);
        return;
    }
    out[1] = by;
    out[0] = bx;
}

void __cdecl Crew_PickNearerSegBoundaryPoint(int index, float x, int unused, float z, float* out,
                                             uint32_t* extra) {
    FUN_004e5600_Body(index, x, z, out, extra);
}
GP4_IMPL(0x004e5600, Crew_PickNearerSegBoundaryPoint, "cdecl(i32[0..21], f32[-1000..1000], u32, f32[-1000..1000], ptr[0x10]:bytes, ptr[0x10]:bytes) -> void; gfields={0x00a955bc*22/4:ptr[0x24]:{*bytes, 0x1c:ptr[0x130]:{*bytes, 0x118*4/4:i32{0x7fffffff,0x7fffffc0,0x7fffff00,0x7ffff000,0x7fff0000,0x7ff00000,0x7f000000,0x70000000,0x40000000,-2147483648,-2147483647,-1073741824}}}}")
