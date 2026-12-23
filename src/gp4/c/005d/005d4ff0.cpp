#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Sets the position at +0x84/+0x88 (and, when `store` is non-zero, also the copy at +0x64/+0x68),
// recomputes the derived position (0x005d50e0), then hands the new position to the member at +0xe0 and
// the derived one at +0x198/+0x19c to the member at +0x120 (0x005cd400).
// FUNCTION: GP4 0x005d4ff0
void __fastcall FUN_005d4ff0(Class_005fa8cc* self, void* /*edx*/, float x, float y, int32_t store) {
    if (static_cast<uint8_t>(store) != 0) {
        self->field_54[4] = *reinterpret_cast<uint32_t*>(&x);
        self->field_54[5] = *reinterpret_cast<uint32_t*>(&y);
    }
    self->field_84 = x;
    self->field_88 = y;
    gp4::thiscall_<0x005d50e0, void>(self);
    gp4::thiscall_<0x005cd400, int32_t>(&self->member_0e0, x, y);
    gp4::thiscall_<0x005cd400, int32_t>(&self->member_120, GP4_FIELD(int32_t, self, 0x198),
                                        GP4_FIELD(int32_t, self, 0x19c));
}
GP4_IMPL(0x005d4ff0, FUN_005d4ff0,
         "thiscall(ptr[0x1c0]:{*bytes, 0x84:f32, 0x88:f32, 0x170:i32{=0,1,2}, 0x174:f32, 0x1a8:f32, 0x1ac:f32}, f32, f32, i32{=0,1,0x100,0x101}) -> void")
