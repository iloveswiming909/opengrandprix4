#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

// Moves the widget to (x, y): stores the pair at +0x84/+0x88 (and at +0x64/+0x68 when the low byte of
// `commit` is set), gives the three embedded members at +0x124, +0xe4 and +0x164 their positions
// (0x005cd400), calls virtual slot 1 of the +0x1a8 member and places the row objects (stride 0x5e4, array
// at +0x798, count at +0x7a0) at vertical steps of +0x7a4 (0x005d27d0). Returns the count left in eax.
// FUNCTION: GP4 0x005d3010
int32_t __fastcall FUN_005d3010(Class_005fa7d4* self, void* /*edx*/, float x, float y, int32_t commit) {
    using namespace gp4::x87;
    if (static_cast<uint8_t>(commit) != 0) {
        *reinterpret_cast<float*>(&self->field_54[4]) = x;  // +0x64
        *reinterpret_cast<float*>(&self->field_54[5]) = y;  // +0x68
    }
    self->field_84 = x;
    self->field_88 = y;
    gp4::thiscall_<0x005cd400, int32_t>(&self->member_124, x, y);
    gp4::thiscall_<0x005cd400, int32_t>(
        &self->member_0e4,
        narrow_f32(ext_f32(self->field_8c) - ext_f32(GP4_FIELD(float, self, 0x7b0)) + ext_f32(self->field_84)),
        self->field_88);
    gp4::thiscall_<0x005cd400, int32_t>(&self->member_164, self->field_84,
                                        narrow_f32(ext_f32(self->field_88) + ext_f32(self->field_90)));
    typedef void(__fastcall * Slot)(void*, void*, float, float, int32_t);
    float movedY = narrow_f32(ext_f32(y) + ext_f32(GP4_FIELD(float, self, 0x7bc)));
    float movedX = narrow_f32(ext_f32(x) + ext_f32(GP4_FIELD(float, self, 0x7b8)));
    reinterpret_cast<const Slot*>(*reinterpret_cast<void* const* const*>(&self->member_1a8))[1](
        &self->member_1a8, nullptr, movedX, movedY, commit);
    for (int32_t i = 0; i < GP4_FIELD(int32_t, self, 0x7a0); i++) {
        float rowY = narrow_f32(ext_i32(i) * ext_f32(GP4_FIELD(float, self, 0x7a4)) + ext_f32(self->field_88) +
                                ext_f32(self->field_90) + ext_f32(GP4_FIELD(float, self, 0x7bc)));
        float rowX = narrow_f32(ext_f32(self->field_84) + ext_f32(GP4_FIELD(float, self, 0x7b8)));
        gp4::thiscall_<0x005d27d0, void>(GP4_FIELD(uint8_t*, self, 0x798) + i * 0x5e4, rowX, rowY);
    }
    return GP4_FIELD(int32_t, self, 0x7a0);
}
GP4_IMPL(0x005d3010, FUN_005d3010, "thiscall(ptr[0x81c]:{*bytes, 0x84:f32, 0x88:f32, 0x8c:f32, 0x90:f32, 0x1a8:u32{=0x005fa138}, 0x2fc:nptr[0x100]:bytes, 0x798:ptr[0x11ac]:{0*3/0x5e4:u32{=0x005fa138}, 0x154*3/0x5e4:nptr[0x100]:bytes}, 0x7a0:i32{=0,1,2,3}, 0x7a4:f32, 0x7b0:f32, 0x7b8:f32, 0x7bc:f32}, f32, f32, u32{=0,1,2,0x100,0xffffff00}) -> i32; gfields={0x00b4766c:f32}")
