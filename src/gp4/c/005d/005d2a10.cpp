#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

static inline uint32_t FloatBits(float f) {
    return *reinterpret_cast<uint32_t*>(&f);
}

// Draws the two halves of a split bar: the member at +0x124 gets (x, y, w - g, ...) and the member at +0xe4 gets
// (x + (w - g), y, g, ...) through 0x005cd2c0, with the 80-bit intermediate (w - g) kept on the x87 stack;
// then runs 0x005d2af0 and 0x005ced80 on the object (the latter leaves its float result in st0).
// FUNCTION: GP4 0x005d2a10
float __fastcall FUN_005d2a10(Class_005fa7d4* self, void* /*edx*/) {
    using namespace gp4::x87;
    const float f8c = self->field_8c;
    const float f7b0 = GP4_FIELD(float, self, 0x7b0);
    const float f84 = self->field_84;
    const uint32_t first = FloatBits(narrow_f32(ext_f32(f8c) - ext_f32(f7b0)));
    gp4::thiscall_<0x005cd2c0, int32_t>(&self->member_124, self->field_28, FloatBits(f84),
                                        FloatBits(self->field_88), first, FloatBits(self->field_90),
                                        self->field_74[0], GP4_FIELD(uint32_t, self, 0x7e4),
                                        GP4_FIELD(uint32_t, self, 0x7ec), 1, 1);
    const uint32_t second = FloatBits(narrow_f32((ext_f32(f8c) - ext_f32(f7b0)) + ext_f32(f84)));
    gp4::thiscall_<0x005cd2c0, int32_t>(&self->member_0e4, self->field_28, second, FloatBits(self->field_88),
                                        FloatBits(f7b0), FloatBits(self->field_90),
                                        self->field_74[0], GP4_FIELD(uint32_t, self, 0x7d4),
                                        GP4_FIELD(uint32_t, self, 0x7dc), 1, 1);
    gp4::thiscall_<0x005d2af0, int32_t>(self);
    return gp4::thiscall_<0x005ced80, float>(self);
}
GP4_IMPL(0x005d2a10, FUN_005d2a10, "thiscall(ptr[0x820]:{0x84:f32{=0.5,1.0,2.5}, 0x88:f32{=0.25,1.0}, 0x8c:f32{=3.0,10.0,0.125}, 0x90:f32{=1.0,2.0}, 0x7b0:f32{=0.5,1.0,2.0}, 0x7e4:u32{=0}, 0x7d4:u32{=0}, 0x814:i32{=1,2}, 0x1a8:u32{=0x5fa138}}) -> f32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")
