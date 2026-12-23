#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa958.h>

#define DAT_005fa0cc GP4_GLOBAL(float, 0x005fa0cc)
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_00b2f494 GP4_ARRAY(int32_t, 0x00b2f494)
#define DAT_00b304d4 GP4_ARRAY(uint8_t, 0x00b304d4)
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)
#define DAT_00b4764c GP4_GLOBAL(uint32_t, 0x00b4764c)

// Vtable slot 6 (+0x18) of a sound object: set its clamped value.
typedef void (__thiscall *SetValue_t)(void* self, int32_t value, uint32_t unused, uint32_t force);

// The CRT __ftol of (scale/count * factor + offset) * count, with the count kept on the x87 stack.
static __forceinline int32_t Position_005d6ea0(int32_t count, float offset) {
    using namespace gp4::x87;
    Ext n = ext_i32(count);
    gp4::Regs c{};
    c.st_in = 1;
    set_in_st(c, 0, (ext_f32(DAT_005fa0d0) / n * ext_f32(DAT_005fa0cc) + ext_f32(offset)) * n);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// When no update is pending, converts the pointer position at +0x1ec0 into a value in 0..+0x1f4c
// (mirrored when +0x1ed4 is set) and, if it differs from +0x1f44, plays the gadget's sound at the
// matching pitch step and applies the value. Clears the flag at +0x1ec4 and the pending marker.
// FUNCTION: GP4 0x005d6ea0
uint32_t __fastcall FUN_005d6ea0(Class_005fa958* self, void* /*edx*/, int32_t /*unused*/) {
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t result = DAT_00b4764c;
    if (result == 0) {
        uint8_t* sound = reinterpret_cast<uint8_t*>(
            gp4::thiscall_<0x005bcd00, int32_t>(DAT_00b471c4, GP4_FIELD(int32_t, p, 0x1f50)));
        int32_t value;
        if (GP4_FIELD(int32_t, p, 0x1ed4) == 0) {
            value = Position_005d6ea0(GP4_FIELD(int32_t, p, 0x1f4c), GP4_FIELD(float, p, 0x1ec0));
            result = value;
        } else {
            int32_t count = GP4_FIELD(int32_t, p, 0x1f4c);
            result = Position_005d6ea0(count, GP4_FIELD(float, p, 0x1ec0));
            value = count - static_cast<int32_t>(result);
        }
        if (value != static_cast<int32_t>(self->field_1f44)) {
            gp4::thiscall_<0x005bb230, int32_t>(reinterpret_cast<void*>(0x00b36aa0), GP4_FIELD(int32_t, sound, 8));
            DAT_00b304d4[GP4_FIELD(int32_t, p, 0x1f50)] = 1;
            DAT_00b2f494[GP4_FIELD(int32_t, p, 0x1f50)] = self->field_28;
            (*(SetValue_t*)(*reinterpret_cast<uint8_t**>(sound) + 0x18))(
                sound, GP4_FIELD(int32_t, sound, 0x18) + value, 1, 0);
            gp4::thiscall_<0x005bb130, void>(reinterpret_cast<void*>(0x00b348f8), GP4_FIELD(int32_t, p, 0x1f50), 0);
            result = gp4::thiscall_<0x005d6aa0, uint32_t>(self, value);  // Gadget_SetValueClamped
        }
    }
    self->field_1ec4 = 0;
    DAT_00b4764c = 0;
    return result & 0xffffff00;
}
GP4_IMPL(0x005d6ea0, FUN_005d6ea0, "thiscall(ptr[0x1f60]:{0x28:i32, 0x1ec4:u8, 0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x1ec0:f32{=0.0,0.25,0.5,1.0}, 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f44:i32[0..6], 0x1f4c:i32[1..5], 0x1f50:i32[1..30]}, i32) -> i32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b4764c:u32{=0,0,0,0x1234}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[1..30], 0x18:i32[-4..4], 0x1c:i32[-8..8], 0x20:i32[-1..4], 0x24:i32[-8..8], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b36aa4:nptr[0x40]:bytes, 0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}}")
