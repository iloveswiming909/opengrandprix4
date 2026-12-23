#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Sets the value pair at +0x8c/+0x90 (and +0x6c/+0x70 when the low byte of `keep` is set), passes it
// relative to the offset at +0x3bc to 0x005cd420 on the member at +0xe0, updates the embedded object
// at +0x180 through virtual slots +0xc and +4, then runs 0x005c9f00.
// FUNCTION: GP4 0x005c9710
int32_t __fastcall FUN_005c9710(Class_005fa2f8* self, void* /*edx*/, float x, float y, uint32_t keep) {
    typedef int32_t(__fastcall * Slot0c)(void*, void*, uint32_t, float, uint32_t);
    typedef int32_t(__fastcall * Slot04)(void*, void*, float, float, uint32_t);
    if (static_cast<uint8_t>(keep) != 0) {
        self->field_54[6] = reinterpret_cast<const uint32_t&>(x);
        self->field_54[7] = reinterpret_cast<const uint32_t&>(y);
    }
    self->field_8c = x;
    self->field_90 = y;
    gp4::thiscall_<0x005cd420, void>(&self->member_0e0, x - GP4_FIELD(float, self, 0x3bc), y, 1, 1);
    void* sub = &self->member_180;
    reinterpret_cast<Slot0c>((*reinterpret_cast<const uint32_t**>(sub))[0xc / 4])(
        sub, 0, GP4_FIELD(uint32_t, self, 0x3bc), y, keep);
    const int32_t result = reinterpret_cast<Slot04>((*reinterpret_cast<const uint32_t**>(sub))[4 / 4])(
        sub, 0, self->field_84 + self->field_8c - GP4_FIELD(float, self, 0x3bc), self->field_88, keep);
    gp4::Regs regs{};
    regs.eax = result;
    regs.ecx = reinterpret_cast<uint32_t>(self);
    gp4::call_regs(0x005c9f00, regs);
    return regs.eax;
}
GP4_IMPL(0x005c9710, FUN_005c9710, "thiscall(ptr[0x400]:{*bytes, 0x6c:f32[-100..100], 0x70:f32[-100..100], 0x84:f32[-100..100], 0x88:f32[-100..100], 0xe0:u32{=0}, 0xe8:f32[-100..100], 0xec:f32[-100..100], 0xf0:u32{=0,1,2}, 0xf4:u32{=0}, 0xfc:u32{=0}, 0x108:u32{=0}, 0x170:f32[-100..100], 0x17c:u8{=0}, 0x180:u32{=0x005fa8cc}, 0x3c4:u32{=0},0x194:u32{=0}, 0x19c:u32{=0}, 0x1a8:u32{=0}, 0x260:u32{=0}, 0x274:u32{=0}, 0x27c:u32{=0}, 0x288:u32{=0}, 0x2a0:u32{=0}, 0x2b4:u32{=0}, 0x2bc:u32{=0}, 0x2c8:u32{=0}, 0x3bc:f32[-100..100]}, f32[-100..100], f32[-100..100], u32{0,1,0x100,0x101}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
