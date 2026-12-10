#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Does nothing unless the global at 0x009ed5cd is clear and the global at 0x00b47650 equals the object's +0x28; then
// calls 0x005c0020 with 0 for a positive step and 1 for a negative one, and returns 1.
// FUNCTION: GP4 0x005c0100
uint8_t __fastcall FUN_005c0100(Class_005fa138* self, void* /*edx*/, int32_t step, int32_t /*unused*/) {
    if (GP4_GLOBAL(uint8_t, 0x009ed5cd) != 0 || GP4_GLOBAL(int32_t, 0x00b47650) != self->field_28) {
        return 0;
    }
    if (step > 0) {
        gp4::thiscall_<0x005c0020, int>(self, 0);
        return 1;
    }
    if (step < 0) {
        gp4::thiscall_<0x005c0020, int>(self, 1);
    }
    return 1;
}
GP4_IMPL(0x005c0100, FUN_005c0100, "thiscall(ptr[0x40]:{0x28:u32{=0,1}}, i32[-2..2], i32) -> u8; gfields={0x009ed5cd:u8{=0,0,1}, 0x00b47650:u32{=0,1}}")
