#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Stores value into the slot table at +0x74 (and +0x54 when setBoth is non-zero); slots 0 and 1 are also
// forwarded to FUN_005ce020 on the embedded member at +0xe0 / +0x120.
// FUNCTION: GP4 0x005d5220
void __fastcall FUN_005d5220(Class_005fa8cc* self, void* /*edx*/, int32_t index, uint32_t value, uint8_t setBoth) {
    if (setBoth != 0) {
        self->field_54[index] = value;
    }
    self->field_74[index] = value;
    if (index == 0) {
        gp4::thiscall_<0x005ce020, int>((uint8_t*)self + 0xe0, value);
    } else if (index == 1) {
        gp4::thiscall_<0x005ce020, int>((uint8_t*)self + 0x120, value);
    }
}
GP4_IMPL(0x005d5220, FUN_005d5220, "thiscall(ptr[0x200]:{*bytes, 0xe0:u32{=0}, 0x120:u32{=0}}, i32{=0,1,2}, u32, u8[0..2]) -> void")
