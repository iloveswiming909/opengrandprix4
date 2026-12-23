#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fde20
void __stdcall FUN_004fde20(int32_t value) {
    gp4::cdecl_<0x005b4b30, void>(0x1d9, value);
}
GP4_IMPL(0x004fde20, FUN_004fde20, "stdcall(i32) -> void; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x800]:{0x774:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5,4}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
