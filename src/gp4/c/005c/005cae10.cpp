#include <gp4/gp4.h>

// Reads two fields from the stream `handle` through 0x005c2910: 4 bytes into +8 and 1 byte into +0xd.
// Returns the result of the second read.
// FUNCTION: GP4 0x005cae10
int32_t __fastcall FUN_005cae10(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::cdecl_<0x005c2910, int32_t>(self + 8, 4, 1, handle);
    return gp4::cdecl_<0x005c2910, int32_t>(self + 0xd, 1, 1, handle);
}
GP4_IMPL(0x005cae10, FUN_005cae10, "thiscall(ptr[0x100]:bytes, i32[0..7]) -> i32; gfields={0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes, 0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}; emu=skip:win32 EnterCriticalSection+LeaveCriticalSection")
