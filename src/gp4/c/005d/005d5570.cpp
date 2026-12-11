#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa8cc.h>

// Vtable slot 18 of Class_005fa8cc: when the flag +0x1d8 is 1 and the global 0x00b4764c is set,
// calls 0x005d4c80 with the movement along the axis since the last call (x - last x when
// +0x170 is 1, else y - last y); then classifies the point (0x005d55e0) and remembers it at
// +0x1d0/+0x1d4.
// FUNCTION: GP4 0x005d5570
void __fastcall FUN_005d5570(Class_005fa8cc* self, void* /*edx*/, float x, float y) {
    if (self->field_1d8 == 1 && GP4_GLOBAL(int32_t, 0x00b4764c) != 0) {
        float delta;
        if (self->field_170 == 1) {
            delta = gp4::x87::narrow_f32(gp4::x87::ext_f32(x) - gp4::x87::ext_f32(GP4_FIELD(float, self, 0x1d0)));
        } else {
            delta = gp4::x87::narrow_f32(gp4::x87::ext_f32(y) - gp4::x87::ext_f32(GP4_FIELD(float, self, 0x1d4)));
        }
        gp4::thiscall_<0x005d4c80, int32_t>(self, delta);
    }
    gp4::thiscall_<0x005d55e0, int32_t>(self, x, y);
    GP4_FIELD(float, self, 0x1d0) = x;
    GP4_FIELD(float, self, 0x1d4) = y;
}
GP4_IMPL(0x005d5570, FUN_005d5570, "thiscall(ptr[0x1e0]:{0x84:f32[0..40], 0x88:f32[0..40], 0x8c:f32[0..100], 0x90:f32[0..100], 0x170:u32{=0,1,2}, 0x198:f32[0..60], 0x19c:f32[0..60], 0x1a0:f32[0..40], 0x1a4:f32[0..40], 0x1d0:f32[-50..50], 0x1d4:f32[-50..50], 0x1d8:u8{=0,1}}, f32[-50..50], f32[-50..50]) -> void; globals=fuzz:i32")
