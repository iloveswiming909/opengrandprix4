#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004e4320 {
    uint8_t Pad00[0x14];
    float* Table14;    // ascending f32 threshold table
    float Period18;    // wrap period
};
#pragma pack(pop)

// Wraps (*value + delta) into the period this->Period18 (kept 80-bit through the wrap compares),
// locates the segment of the ascending threshold table at this->Table14 containing it, and writes
// the fraction within the segment to *out.
// FUNCTION: GP4 0x004e4320
void __fastcall FUN_004e4320(Unknown_004e4320* self, void* /*edx*/, float delta, float* value,
                             int32_t* lo, int32_t* hi, float* out) {
    using namespace gp4::x87;
    const float period = self->Period18;
    const Ext sum = ext_f32(delta) + ext_f32(*value);
    if ((fcom(sum, ext_f32(period)) & 0x500) == 0x100) {
        *value = narrow_f32(sum);
    } else {
        Ext v = ext_f32(*value) - (ext_f32(period) - ext_f32(delta));
        *value = narrow_f32(v);
        while ((fcom(v, ext_f32(period)) & 0x4100) == 0) {
            v = ext_f32(*value) - ext_f32(period);
            *value = narrow_f32(v);
        }
    }
    *lo = 0;
    *hi = 1;
    const float* t = self->Table14;
    if ((fcom(ext_f32(*value), ext_f32(t[1])) & 0x4100) == 0) {
        do {
            (*hi)++;
        } while ((fcom(ext_f32(*value), ext_f32(t[*hi])) & 0x4100) == 0);
    }
    *lo = *hi - 1;
    const Ext num = ext_f32(*value) - ext_f32(t[*lo]);
    const Ext den = ext_f32(t[*hi]) - ext_f32(t[*lo]);
    *out = narrow_f32(num / den);
}
GP4_IMPL(0x004e4320, FUN_004e4320, "thiscall(ptr[0x40]:{0x14:ptr[0x40]:{0:f32{=0.0},4:f32{=1.0},8:f32{=2.0},0xc:f32{=4.0},0x10:f32{=8.0},0x14:f32{=16.0},0x18:f32{=64.0}}, 0x18:f32{=4.0}}, f32[-8..8], ptr[4]:f32[-8..8], ptr[4]:i32, ptr[4]:i32, ptr[4]:f32) -> void")
