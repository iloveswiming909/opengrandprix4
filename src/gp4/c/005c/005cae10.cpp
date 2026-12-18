#include <gp4/gp4.h>

// Reads two fields from the stream `handle` through 0x005c2910: 4 bytes into +8 and 1 byte into +0xd.
// Returns the result of the second read.
// FUNCTION: GP4 0x005cae10
int32_t __fastcall FUN_005cae10(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::cdecl_<0x005c2910, int32_t>(self + 8, 4, 1, handle);
    return gp4::cdecl_<0x005c2910, int32_t>(self + 0xd, 1, 1, handle);
}
GP4_IMPL(0x005cae10, FUN_005cae10, "thiscall(ptr[0x100]:bytes, i32[0..7]) -> i32; globals=layout=crt_stream_table_00b476f8")
