#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

// Stores the value at +0xf8 (and at +0x3a8 when `save` is set), runs 0x005c69b0 with 1 and 0, then 0x005c53d0.
// FUNCTION: GP4 0x005c68a0
void __fastcall FUN_005c68a0(Class_005fa228* self, void* /*edx*/, uint32_t value, uint32_t save) {
    if ((uint8_t)save != 0) self->field_3a8 = value;
    self->field_0f8 = value;
    gp4::thiscall_<0x005c69b0, int>(self, 1);
    gp4::thiscall_<0x005c69b0, int>(self, 0);
    gp4::thiscall_<0x005c53d0, int>(self);
}
GP4_IMPL(0x005c68a0, FUN_005c68a0, "thiscall(ptr[0x400]:{*bytes, 0x104:u32{=0}, 0x28c:u32{=0}, 0x290:u32{=0}, 0x2e4*27/4:u32{=0}, 0x388:u32{=0}, 0x38c:u32{=0}, 0x3cc:u8{=1}}, u32[0..1000], u32{=0,1,0x100,0x101}) -> void; comfail=off")
