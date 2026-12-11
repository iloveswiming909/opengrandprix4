#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// State-switch override: switching to state 6 resets the current index at +0x3a0 to -1 and runs
// 0x005c8f50 (with that index) on each of the +0x3c4 entries (0x28 bytes each) of the table at
// +0x3d8; then forwards all four arguments to the base state switch 0x005ce930.
// FUNCTION: GP4 0x005cace0
void __fastcall FUN_005cace0(Class_005fa2f8* self, void* /*edx*/, int32_t state, int32_t second, int32_t third, int32_t fourth) {
    if (state == 6) {
        GP4_FIELD(int32_t, self, 0x3a0) = -1;
        uint8_t* table = GP4_FIELD(uint8_t*, self, 0x3d8);
        if (table != nullptr) {
            for (int32_t i = 0; i < self->field_3c4; i++) {
                gp4::thiscall_<0x005c8f50, int32_t>(table + i * 0x28, GP4_FIELD(int32_t, self, 0x3a0));
            }
        }
    }
    gp4::thiscall_<0x005ce930, void>(self, state, second, third, fourth);
}
GP4_IMPL(0x005cace0, FUN_005cace0, "thiscall(ptr[0x400]:{0x3c:i32{=0,1}, 0x40:i32{=0,1}, 0x44:i32{=0,1}, 0x4c:i32[0..10], 0xdc:i32{=0}, 0x3c4:i32[0..4], 0x3d8:nptr[0x100]:{8*5/0x28:u32{=0xffffffff}, 0x10*5/0x28:i32[0..3]}}, i32{=0,3,6,6}, i32, i32{=0,1}, i32{=0,5}) -> void")
