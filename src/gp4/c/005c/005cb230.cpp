#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa4d0.h>

// Adds delta to the value at +0x20, then clamps or wraps it (flag at +0x0c) into [+0x18, +0x1c] and reports the
// change through 0x005b7bf0. A delta equal to (or unordered with) the constant at 0x005fa0c4 does nothing.
// FUNCTION: GP4 0x005cb230
void __fastcall FUN_005cb230(Class_005fa4d0* self, void* /*edx*/, float delta) {
    using namespace gp4::x87;
    if ((fcom(ext_f32(delta), ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4000u) == 0u) {
        const float sum = narrow_f32(ext_f32(delta) + ext_f32(self->field_20));
        float* value = &self->field_20;
        *value = sum;
        if ((fcom(ext_f32(sum), ext_f32(self->field_1c)) & 0x4100u) == 0u) {
            if (self->field_0c == 0) {
                *value = self->field_1c;
            } else {
                *value = narrow_f32(ext_f32(sum) - ext_f32(self->field_1c) - ext_f32(GP4_GLOBAL(float, 0x005fa0d0))
                                    + ext_f32(self->field_18));
            }
        }
        if ((fcom(ext_f32(*value), ext_f32(self->field_18)) & 0x0100u) != 0u) {
            if (self->field_0c == 0) {
                *value = self->field_18;
            } else {
                *value = narrow_f32(ext_f32(*value) + ext_f32(self->field_1c) + ext_f32(GP4_GLOBAL(float, 0x005fa0d0))
                                    - ext_f32(self->field_18));
            }
        }
        const int32_t index = self->field_08;
        gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 9, index, value,
                                             GP4_ARRAY(uint32_t, 0x00b2f494)[index], self->field_04);
    }
}
GP4_IMPL(0x005cb230, FUN_005cb230, "thiscall(ptr[0x28]:{0x4:u32, 0x8:i32[0..3], 0xc:u8{=0,1}, 0x18:f32{=-2.0,0.0,1.0}, 0x1c:f32{=0.0,1.0,5.0}, 0x20:f32{=-3.0,0.0,0.5,4.0}}, f32{=0.0,-7.0,-1.0,0.25,3.0,9.0}) -> void; globals=fuzz:i32; gfields={0x00b2f494*4/4:u32}")
