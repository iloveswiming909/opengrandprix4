#include <gp4/gp4.h>

// Runs 0x005cae10 on the object for the handle, then passes the addresses of the dwords at +0x18 and +0x1c to
// 0x005c2910 (size 4, count 1, handle); returns the last call's result.
// FUNCTION: GP4 0x005cb100
int32_t __fastcall FUN_005cb100(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005cae10, int32_t>(self, handle);
    gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0x18), 4, 1, handle);
    return gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0x1c), 4, 1, handle);
}
GP4_IMPL(0x005cb100, FUN_005cb100, "thiscall(ptr[0x100]:bytes, i32[0..7]) -> i32; globals=layout=crt_stream_table_00b476f8")
