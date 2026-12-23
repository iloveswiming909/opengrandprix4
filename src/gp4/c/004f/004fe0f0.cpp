#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fe0f0
void __stdcall FUN_004fe0f0(int32_t text) {
    gp4::cdecl_<0x005b4b50, void>(0x9b, text);
}
GP4_IMPL(0x004fe0f0, FUN_004fe0f0, "stdcall(ptr[0x40]:u8{=0,0x41,0x7f,0xff,0x20,0x61}) -> void; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x400]:{0x27c:nptr[0x40]:{4:u32{=3,5,0}, 8:u32[0..1], 0x18:i32[-2..8], 0x20:i32[-2..10], 0x24:ptr[0x40]:bytes}}, 0x00b36aa4:u32{=0}}")
