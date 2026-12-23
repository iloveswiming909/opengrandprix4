#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

typedef int32_t(__fastcall* Method04_005c9480)(void* self, void* edx, float x, float y, int32_t flag);

// Sets the position (+0x84/+0x88, and the saved copy at +0x64 when the low byte of the flag is set),
// moves the member at +0xe0 (0x005cd400) and then the member at +0x180 through its slot +4, offset
// horizontally by the width at +0x8c less the value at +0x3bc.
// FUNCTION: GP4 0x005c9480
int32_t __fastcall FUN_005c9480(Class_005fa2f8* self, void* /*edx*/, float x, float y, int32_t flag) {
    using namespace gp4::x87;
    if (static_cast<uint8_t>(flag) != 0) {
        reinterpret_cast<float&>(self->field_54[4]) = x;
        reinterpret_cast<float&>(self->field_54[5]) = y;
    }
    self->field_84 = x;
    self->field_88 = y;
    gp4::thiscall_<0x005cd400, int>(&self->member_0e0, x, y);
    const void* const* vtable = *reinterpret_cast<const void* const* const*>(&self->member_180);
    float left = narrow_f32(ext_f32(self->field_8c) + ext_f32(self->field_84) -
                            ext_f32(GP4_FIELD(float, self, 0x3bc)));
    return reinterpret_cast<Method04_005c9480>(vtable[1])(&self->member_180, nullptr, left, self->field_88, flag);
}
GP4_IMPL(0x005c9480, FUN_005c9480, "thiscall(ptr[988]:{*bytes, 0x8c:f32[-1000..1000], 0x180:u32{=0x005fa8cc}, 0x3bc:f32[-1000..1000]}, f32[-1000..1000], f32[-1000..1000], i32) -> i32")
