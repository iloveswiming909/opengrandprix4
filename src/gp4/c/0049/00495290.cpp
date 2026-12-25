#include <gp4/gp4.h>
#include <gp4/x87.h>

namespace x = gp4::x87;

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f0514 GP4_GLOBAL(float, 0x005f0514)

// range points at the caller's `high` argument, which the original overwrites with high - low.
static __declspec(noinline) void Fill_00495290(int16_t* table, float low, float* range, float gamma) {
    *range = x::narrow_f32(x::ext_f32(*range) - x::ext_f32(low));
    for (uint32_t i = 0; i < 0x100; ++i) {
        const x::Ext base = x::ext_i64(static_cast<int64_t>(i)) * x::ext_f32(DAT_005f0514);
        gp4::Regs p = {};
        p.st_in = 2;
        p.st_out = 1;
        x::set_in_st(p, 0, x::ext_f32(gamma));
        x::set_in_st(p, 1, base);
        gp4::call_regs(0x005dbcd0, p);
        x::Ext value = (x::out_st(p, 0) * x::ext_f32(*range) + x::ext_f32(low)) * x::ext_f32(DAT_005f0448);
        if ((x::fcom(x::ext_f32(DAT_005f0420), value) & 0x4100) != 0 &&
            (x::fcom(x::ext_f32(DAT_005f0448), value) & 0x500) == 0x100) {
            value = x::ext_f32(DAT_005f0448);
        } else if ((x::fcom(x::ext_f32(DAT_005f0420), value) & 0x4100) == 0) {
            value = x::ext_f32(DAT_005f0420);
        }
        gp4::Regs t = {};
        t.st_in = 1;
        x::set_in_st(t, 0, value);
        gp4::call_regs(0x005daabc, t);
        table[i] = static_cast<int16_t>(t.eax);
    }
}

// Fills a 256-entry word table with a gamma curve: pow(i * scale, gamma) * (high - low) + low, scaled and clamped.
// FUNCTION: GP4 0x00495290
void __cdecl FUN_00495290(int16_t* table, float low, float high, float gamma) {
    Fill_00495290(table, low, &high, gamma);
}
GP4_IMPL(0x00495290, FUN_00495290, "cdecl(ptr[0x208]:bytes, f32{=0.0,0.25,0.5,1.0,-0.5}, f32{=0.0,0.5,1.0,1.5,2.0}, f32{=0.5,1.0,2.2,0.0}) -> void")
