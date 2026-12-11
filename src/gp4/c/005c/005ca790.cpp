#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Hit test of the point (x, y) against the rectangle (+0x84, +0x88, size +0x8c, +0x90): inside returns 1.
// Outside, every item of the 0x28-byte array at +0x3d8 (count +0x3c4) is passed the selection index at
// +0x3a0 through 0x005c8f50, then the selection is reset to -1 and 0 is returned.
// FUNCTION: GP4 0x005ca790
uint8_t __fastcall FUN_005ca790(Class_005fa2f8* self, void* /*edx*/, float x, float y) {
    using namespace gp4::x87;
    if ((fcom(ext_f32(self->field_84), ext_f32(x)) & 0x0100) != 0 &&
        (fcom(ext_f32(self->field_8c) + ext_f32(self->field_84), ext_f32(x)) & 0x4100) == 0 &&
        (fcom(ext_f32(self->field_88), ext_f32(y)) & 0x0100) != 0 &&
        (fcom(ext_f32(self->field_90) + ext_f32(self->field_88), ext_f32(y)) & 0x4100) == 0) {
        return 1;
    }
    uint8_t* items = GP4_FIELD(uint8_t*, self, 0x3d8);
    if (items != nullptr) {
        for (int32_t i = 0; i < self->field_3c4; i++) {
            gp4::thiscall_<0x005c8f50, int32_t>(items + i * 0x28, GP4_FIELD(int32_t, self, 0x3a0));
        }
    }
    GP4_FIELD(int32_t, self, 0x3a0) = -1;
    return 0;
}
GP4_IMPL(0x005ca790, FUN_005ca790, "thiscall(ptr[0x400]:{0x84:f32{=0,1,5,-3}, 0x88:f32{=0,1,5,-3}, 0x8c:f32{=2,3,0}, 0x90:f32{=2,3,0}, 0x3c4:i32[0..2], 0x3a0:i32{=-1}, 0x3d8:nptr[0x100]:{8:u32{=0xffffffff}, 0x30:u32{=0xffffffff}}}, f32{=0,1,2.5,5,6,-3,-4}, f32{=0,1,2.5,5,6,-3,-4}) -> u8")
