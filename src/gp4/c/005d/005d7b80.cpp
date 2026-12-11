#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa9d4.h>

typedef int32_t(__fastcall* Slot4)(void* self, void* /*edx*/, float x, int32_t y, int32_t flag);

static inline float bits_to_float(int32_t v) { return *reinterpret_cast<float*>(&v); }

// Sets the rectangle origin (x, y given as raw dwords): +0x84/+0x88 always, +0x64/+0x68 too when the flag byte is
// set; runs 0x005cd400 on the member at +0xe0, then forwards to the +0x120 object's virtual +0x4 with x shifted by
// the width (+0x8c) or +0x714 plus the constant, depending on the alignment mode at +0x734.
// FUNCTION: GP4 0x005d7b80
int32_t __fastcall FUN_005d7b80(Class_005fa9d4* self, void* /*edx*/, int32_t x, int32_t y, int32_t flag) {
    if (static_cast<uint8_t>(flag) != 0) {
        self->field_54[4] = static_cast<uint32_t>(x);
        self->field_54[5] = static_cast<uint32_t>(y);
    }
    self->field_84 = bits_to_float(x);
    self->field_88 = bits_to_float(y);
    gp4::thiscall_<0x005cd400, int>(&self->member_0e0, x, y);
    const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(&self->member_120);
    Slot4 slot = reinterpret_cast<Slot4>(vt[1]);
    float xf = bits_to_float(x);
    if (self->field_710 == 5) {
        return slot(&self->member_120, nullptr, xf, y, flag);
    }
    int32_t mode = GP4_FIELD(int32_t, self, 0x734);
    if (mode == 0) {
        float r = gp4::x87::narrow_f32(gp4::x87::ext_f32(xf) + gp4::x87::ext_f32(self->field_8c) +
                                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa124)));
        return slot(&self->member_120, nullptr, r, y, flag);
    }
    if (mode == 1) {
        float r = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(xf) -
            (gp4::x87::ext_f32(GP4_FIELD(float, self, 0x714)) + gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa124))));
        return slot(&self->member_120, nullptr, r, y, flag);
    }
    return slot(&self->member_120, nullptr, xf, y, flag);
}
GP4_IMPL(0x005d7b80, FUN_005d7b80, "thiscall(ptr[0x740]:{0x120:ptr[0x80]:{0x4:u32{=0x005a8350}}, 0x8c:f32[-1000..1000], 0x710:u32{=5,0,1}, 0x714:f32[-1000..1000], 0x734:u32{=0,1,2}}, f32[-1000..1000], i32, i32) -> i32")
