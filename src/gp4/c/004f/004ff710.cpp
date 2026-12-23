#include <gp4/gp4.h>

// For each of the 22 entries with a non-zero low six bits, sets the two GUI items of that row from the value
// (the value minus one, halved, for the first; the value minus one for the second).
// FUNCTION: GP4 0x004ff710
void __stdcall FUN_004ff710(const uint8_t* values) {
    for (uint32_t i = 0; i < 0x16; ++i) {
        const int value = values[i] & 0x3f;
        if (value != 0) {
            gp4::cdecl_<0x005b4b30, void>(GP4_ARRAY(int32_t, 0x00669ef0)[i * 2], (value - 1) / 2);
            gp4::cdecl_<0x005b4b30, void>(GP4_ARRAY(int32_t, 0x00669ef4)[i * 2], value - 1);
        }
    }
}
GP4_IMPL(0x004ff710, FUN_004ff710, "stdcall(ptr[0x18]:bytes) -> void; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
