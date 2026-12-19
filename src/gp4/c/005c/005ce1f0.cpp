#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>
#include <gp4/x87.h>


// Point-in-rectangle test: true when x lies strictly between Left84 and Left84 + Width8c and y strictly
// between Top88 and Top88 + Height90. The sums stay at extended precision on the x87 stack; an
// unordered (NaN) comparison counts as "less" for the first test of each pair and as outside for the
// second.
// FUNCTION: GP4 0x005ce1f0
uint8_t __fastcall FUN_005ce1f0(const Class_005fa138* self, void* /*edx*/, float x, float y) {
    using namespace gp4::x87;
    if ((fcom(ext_f32(self->field_84), ext_f32(x)) & 0x0100) == 0) return 0;
    if ((fcom(ext_f32(self->field_8c) + ext_f32(self->field_84), ext_f32(x)) & 0x4100) != 0) return 0;
    if ((fcom(ext_f32(self->field_88), ext_f32(y)) & 0x0100) == 0) return 0;
    if ((fcom(ext_f32(self->field_90) + ext_f32(self->field_88), ext_f32(y)) & 0x4100) != 0) return 0;
    return 1;
}
GP4_IMPL(0x005ce1f0, FUN_005ce1f0, "thiscall(ptr[0xa8]:{0x84:f32[-4..4], 0x88:f32[-4..4], 0x8c:f32[0..4], 0x90:f32[0..4]}, f32[-4..4], f32[-4..4]) -> u8")
