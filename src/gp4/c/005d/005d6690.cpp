#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa950 GP4_GLOBAL(double, 0x005fa950)

// Computes the rectangle fields at +0x1f24..+0x1f30 from the bounds at +0x84..+0x90, the margins at
// +0x1f34/+0x1f38 and the scale at +0x1f3c; the flag at +0x1ed4 selects which axis is scaled.
// FUNCTION: GP4 0x005d6690
void __fastcall Gadget_UpdateLayoutRect(uint8_t* self, void* /*edx*/) {
    using namespace gp4::x87;
    auto F = [&](int off) -> float& { return *reinterpret_cast<float*>(self + off); };
    if (*reinterpret_cast<int32_t*>(self + 0x1ed4) == 0) {
        F(0x1f24) = F(0x84) + F(0x1f34);
        F(0x1f28) = F(0x88) + F(0x1f38);
        F(0x1f30) = F(0x90) - (F(0x1f38) + F(0x1f38));
        F(0x1f2c) = (F(0x8c) - (F(0x1f34) + F(0x1f34))) * F(0x1f3c);
        return;
    }
    Ext h = ext_f32(F(0x90)) - (ext_f32(F(0x1f38)) + ext_f32(F(0x1f38)));
    F(0x1f30) = narrow_f32(h * ext_f32(F(0x1f3c)));
    F(0x1f24) = F(0x84) + F(0x1f34);
    F(0x1f2c) = F(0x8c) - (F(0x1f34) + F(0x1f34));
    F(0x1f28) = narrow_f32(ext_f32(F(0x88)) + ext_f32(F(0x1f38)) + h * (ext(DAT_005fa950) - ext_f32(F(0x1f3c))));
}
GP4_IMPL(0x005d6690, Gadget_UpdateLayoutRect, "thiscall(ptr[0x1f60]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f3c:f32[-4..4]}) -> void")
