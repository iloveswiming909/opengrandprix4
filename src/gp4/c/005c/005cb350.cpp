#include <gp4/gp4.h>

// Runs 0x005cae10 on the object for the handle, then reads the dwords at +0x18, +0x1c, +0x20 and one byte at
// +0xc from the stream through 0x005c2910; returns the last read's result.
// FUNCTION: GP4 0x005cb350
int32_t __fastcall FUN_005cb350(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005cae10, int32_t>(self, handle);
    gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0x18), 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0x1c), 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0x20), 4, 1, handle);
    return gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0xc), 1, 1, handle);
}
GP4_IMPL(0x005cb350, FUN_005cb350, "thiscall(ptr[0x100]:bytes, i32[0..7]) -> i32; gfields={0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes, 0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}; emu=skip:win32 EnterCriticalSection+LeaveCriticalSection")
