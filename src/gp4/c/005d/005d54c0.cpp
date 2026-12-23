#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// FUNCTION: GP4 0x005d54c0
uint8_t __fastcall FUN_005d54c0(Class_005fa8cc* self, void* /*edx*/, int32_t unused) {
    if (self->field_1cc == 1) {
        float value;
        if (self->field_170 == 1) {
            value = -GP4_FIELD(float, self, 0x1a0);
        } else {
            value = -GP4_FIELD(float, self, 0x1a4);
        }
        gp4::thiscall_<0x005d4c80, void>(self, value);
    } else if (self->field_1cc == 2) {
        float value;
        if (self->field_170 == 1) {
            value = GP4_FIELD(float, self, 0x1a0);
        } else {
            value = GP4_FIELD(float, self, 0x1a4);
        }
        gp4::thiscall_<0x005d4c80, void>(self, value);
    }
    gp4::thiscall_<0x005d55e0, void>(self, GP4_FIELD(float, self, 0x1d0), GP4_FIELD(float, self, 0x1d4));
    GP4_GLOBAL(int32_t, 0x00b4764c) = 0;
    self->field_1d8 = 0;
    return 0;
}
GP4_IMPL(0x005d54c0, FUN_005d54c0, "thiscall(ptr[0x220]:{0x84:f32[0..40], 0x88:f32[0..40], 0x8c:f32[0..100], 0x90:f32[0..100], 0x160:nptr[0x120]:{0x11c:u32{=0,1}}, 0x164:nptr[0x120]:{0x11c:u32{=0,1}}, 0x170:u32{=0,1,2}, 0x174:f32{=-1.0,0.5,2.0}, 0x198:f32[0..60], 0x19c:f32[0..60], 0x1a0:f32[0..40], 0x1a4:f32[0..40], 0x1a8:f32[0..8], 0x1ac:f32[0..8], 0x1b4:f32{=-1.0,0.0,1.0}, 0x1b8:f32{=-2.0,0.5,3.0}, 0x1bc:f32{=-1.0,0.0,2.0}, 0x1cc:i32{=0,1,2,3}, 0x1d0:f32[0..40], 0x1d4:f32[0..40], 0x1d9:u8{=0,1}}, i32) -> u8; globals=fuzz:i32")
