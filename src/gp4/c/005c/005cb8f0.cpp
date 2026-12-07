#include <gp4/gp4.h>

// Runs 0x005cae10 on the object for the handle, reads 4 bytes into +0x18 through 0x005c2910, then reads
// 2-byte words into the buffer at +0x24 (one word at a time) until a word read is zero.
// FUNCTION: GP4 0x005cb8f0
int32_t __fastcall FUN_005cb8f0(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005cae10, int32_t>(self, handle);
    gp4::cdecl_<0x005c2910, int32_t>((int32_t)(self + 0x18), 4, 1, handle);
    uint16_t* p = *(uint16_t**)(self + 0x24);
    p = p - 1;
    int32_t r;
    do {
        p = p + 1;
        r = gp4::cdecl_<0x005c2910, int32_t>((int32_t)p, 2, 1, handle);
    } while (*p != 0);
    return r;
}
GP4_IMPL(0x005cb8f0, FUN_005cb8f0, "thiscall(ptr[0x100]:{0x24:ptr[0x100]:u16{=0,0,0,1}}, i32[0..7]) -> i32; gfields={0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes, 0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}; emu=skip:win32 EnterCriticalSection+LeaveCriticalSection")
