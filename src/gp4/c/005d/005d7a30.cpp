#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa9d4.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;

// FCOM status helpers: "a < b" is C0; "a <= b or unordered" is C3|C0.
static inline bool Less(const Ext& a, const Ext& b) { return (gp4::x87::fcom(a, b) & 0x0100) != 0; }
static inline bool NotGreater(const Ext& a, const Ext& b) { return (gp4::x87::fcom(a, b) & 0x4100) != 0; }

// Hit test of the point (x, y) against the rectangle at (+0x84, +0x88) of size (+0x8c, +0x90), strict on both
// edges. Unless the mode at +0x710 is 5, the x range is widened or shifted by the +0x734 alignment mode, using
// the +0x714 margin and the constant at 0x005fa124.
// FUNCTION: GP4 0x005d7a30
uint8_t __fastcall FUN_005d7a30(Class_005fa9d4* self, void* /*edx*/, float x, float y) {
    const Ext ex = ext_f32(x);
    const Ext ey = ext_f32(y);
    const Ext left = ext_f32(self->field_84);
    const Ext top = ext_f32(self->field_88);
    const Ext width = ext_f32(self->field_8c);
    const Ext height = ext_f32(self->field_90);

    if (self->field_710 == 5) {
        if (!Less(left, ex)) return 0;
        if (NotGreater(width + left, ex)) return 0;
        if (!Less(top, ey)) return 0;
        if (NotGreater(height + top, ey)) return 0;
        return 1;
    }
    if (!Less(top, ey)) return 0;
    if (NotGreater(height + top, ey)) return 0;
    const int32_t mode = GP4_FIELD(int32_t, self, 0x734);
    const Ext margin = ext_f32(GP4_FIELD(float, self, 0x714));
    const Ext pad = ext_f32(GP4_GLOBAL(float, 0x005fa124));
    if (mode == 1) {
        if (NotGreater(width + left, ex)) return 0;
        if (!Less(left - margin - pad, ex)) return 0;
        return 1;
    }
    if (mode == 0) {
        if (!Less(left, ex)) return 0;
        if (NotGreater(margin + width + left + pad, ex)) return 0;
        return 1;
    }
    if (!Less(left, ex)) return 0;
    if (NotGreater(width + left, ex)) return 0;
    return 1;
}
GP4_IMPL(0x005d7a30, FUN_005d7a30, "thiscall(ptr[0x740]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[0..100], 0x90:f32[0..100], 0x710:u32{=5,0,1}, 0x714:f32[0..50], 0x734:u32{=0,1,2}}, f32[-100..200], f32[-100..200]) -> u8")
