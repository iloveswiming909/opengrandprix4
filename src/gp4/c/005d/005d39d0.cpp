#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

using namespace gp4::x87;

// Hit test of the point (x, y) against the widget rectangle (+0x84 left, +0x88 top, +0x8c width, +0x90 height),
// with an optional extra margin (+0x790) when the flag at +0xe0 is set. Idle states 0, 1, 10, 11 never hit.
// FUNCTION: GP4 0x005d39d0
uint8_t __fastcall FUN_005d39d0(Class_005fa7d4* self, void* /*edx*/, float x, float y) {
    uint32_t state = self->field_4c;
    if (state == 0 || state == 10 || state == 11 || state == 1) return 0;
    if ((fcom(ext_f32(self->field_84), ext_f32(x)) & 0x0100) == 0) return 0;
    if ((fcom(ext_f32(self->field_8c) + ext_f32(self->field_84), ext_f32(x)) & 0x4100) != 0) return 0;
    uint8_t flag7a9 = GP4_FIELD(uint8_t, self, 0x7a9);
    uint8_t flagE0 = GP4_FIELD(uint8_t, self, 0xe0);
    float m790 = GP4_FIELD(float, self, 0x790);
    Ext h;
    if (flag7a9 != 0) {
        Ext v = ext_f32(GP4_GLOBAL(float, 0x005fa0c4));
        if (flagE0 != 0) v = ext_f32(m790);
        if ((fcom(ext_f32(self->field_88) - v, ext_f32(y)) & 0x0100) == 0) return 0;
        h = ext_f32(self->field_90);
    } else {
        h = ext_f32(self->field_90);
        if (flagE0 != 0) h = h + ext_f32(m790);
        if ((fcom(ext_f32(self->field_88), ext_f32(y)) & 0x0100) == 0) return 0;
    }
    h = h + ext_f32(self->field_88);
    if ((fcom(h, ext_f32(y)) & 0x4100) != 0) return 0;
    return 1;
}
GP4_IMPL(0x005d39d0, FUN_005d39d0, "thiscall(ptr[0x800]:{0x4c:u32{0,1,2,10,11}, 0x84:f32[-10..10], 0x88:f32[-10..10], 0x8c:f32[0..10], 0x90:f32[0..10], 0xe0:u8{=0,1}, 0x790:f32[0..5], 0x7a9:u8{=0,1}}, f32[-10..10], f32[-10..10]) -> u8")
