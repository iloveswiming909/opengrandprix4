#include <gp4/gp4.h>

// Forwards (a, b, c) and the stream handle table entry 0x00b476f8[handle] to the library routine 0x005dc5a9.
// FUNCTION: GP4 0x005c2910
int32_t __cdecl FUN_005c2910(int32_t a, int32_t b, int32_t c, int32_t handle) {
    if (GP4_ARRAY(int32_t, 0x00b4771c) != nullptr) {
        return gp4::cdecl_<0x005dc5a9, int32_t>(a, b, c, GP4_ARRAY(int32_t, 0x00b476f8)[handle]);
    }
    return 0;
}
GP4_IMPL(0x005c2910, FUN_005c2910, "cdecl(i32, i32, i32, i32[0..7]) -> i32; gfields={0x00b4771c:u32{=0,0x00b47700}, 0x00b476f8*8/4:u32}; model=0x5dc5a9")
