#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa958.h>

static inline int32_t FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

typedef int(__fastcall* SlotFn)(void* self, void* edx, int a, int b, int c);

// FUNCTION: GP4 0x005d6fe0
int32_t __fastcall FUN_005d6fe0(Class_005fa958* self, void* /*edx*/, float x, float y) {
    using namespace gp4::x87;
    uint32_t axis = GP4_FIELD(uint32_t, self, 0x1ed4);
    float& ratio = GP4_FIELD(float, self, 0x1ec0);
    uint32_t result;
    if (axis == 0) {
        float m = GP4_FIELD(float, self, 0x1f34);
        ratio = narrow_f32((ext_f32(x) - ext_f32(self->field_84) - ext_f32(m)) /
                           (ext_f32(self->field_8c) - (ext_f32(m) + ext_f32(m))));
    } else {
        float m = GP4_FIELD(float, self, 0x1f38);
        ratio = narrow_f32((ext_f32(y) - ext_f32(self->field_88) - ext_f32(m)) /
                           (ext_f32(self->field_90) - (ext_f32(m) + ext_f32(m))));
    }
    result = (axis & 0xffffff00u) | self->field_1ec4;
    if (self->field_1ec4 != 0) {
        int idx = GP4_FIELD(int, self, 0x1f50);
        uint8_t* obj = reinterpret_cast<uint8_t*>(gp4::thiscall_<0x005bcd00, uint32_t>(GP4_GLOBAL(void*, 0x00b471c4), idx));
        int32_t base = GP4_FIELD(int32_t, self, 0x1f4c);
        int32_t pos;
        Ext a = ext_i32(base);
        result = static_cast<uint32_t>(FloatToInt(
            (ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) / a * ext_f32(GP4_GLOBAL(float, 0x005fa0cc)) + ext_f32(ratio)) * a));
        if (GP4_FIELD(uint32_t, self, 0x1ed4) == 0) {
            pos = static_cast<int32_t>(result);
        } else {
            pos = base - static_cast<int32_t>(result);
        }
        if (static_cast<uint32_t>(pos) != self->field_1f44) {
            gp4::thiscall_<0x005bb230, int>(reinterpret_cast<void*>(0x00b36aa0), GP4_FIELD(int, obj, 8));
            int idx2 = GP4_FIELD(int, self, 0x1f50);
            GP4_ARRAY(uint8_t, 0x00b304d4)[idx2] = 1;
            GP4_ARRAY(int32_t, 0x00b2f494)[GP4_FIELD(int, self, 0x1f50)] = self->field_28;
            void* vt = GP4_FIELD(void*, obj, 0);
            SlotFn fn = GP4_FIELD(SlotFn, vt, 0x18);
            fn(obj, nullptr, GP4_FIELD(int, obj, 0x18) + pos, 1, 0);
            gp4::thiscall_<0x005bb130, int>(reinterpret_cast<void*>(0x00b348f8), GP4_FIELD(int, self, 0x1f50), 0);
            result = gp4::thiscall_<0x005d68e0, uint32_t>(self, pos);
            void* child = self->field_d0[1];
            if (child != nullptr) {
                result = gp4::thiscall_<0x005d1fa0, uint32_t>(child, 0, 1);
            }
        }
    }
    return static_cast<int32_t>(result & 0xffffff00u);
}
GP4_IMPL(0x005d6fe0, FUN_005d6fe0, "thiscall(ptr[0x1f54]:{0x84:f32[1..50], 0x88:f32[1..50], 0x8c:f32[10..100], 0x90:f32[10..100], 0x1ec4:u8{=0,1,1}, 0x1ed4:u32{=0,1}, 0x1f34:f32[0..2], 0x1f38:f32[0..2], 0x1f4c:i32[1..500], 0x1f50:u32[1..0x38], 0x1f44:i32[0..500], 0xd4:nptr[0x40]:{0xc:u32{=0}}}, f32[1..150], f32[1..150]) -> i32; globals=fuzz:i32; gfields={0x00b471c4:ptr[0x120]:{0x10*0x39/4:ptr[0x40]:{0:ptr[0x40]:{0x18:u32{=0x005a8350}}, 8:i32[0..3], 0x18:i32[0..100]}}}")
