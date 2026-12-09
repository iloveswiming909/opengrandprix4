#include <gp4/gp4.h>

// Forwards its two stack arguments to the routine 0x005b4bd0 as (0xad, first, second); only al is
// the result (the same callee's sibling wrappers return u8).
// FUNCTION: GP4 0x004fcee0
uint8_t __stdcall FUN_004fcee0(int32_t first, int32_t second) {
    return gp4::cdecl_<0x005b4bd0, uint8_t>(0xad, first, second);
}
GP4_IMPL(0x004fcee0, FUN_004fcee0, "stdcall(i32{=-1,0,1,3}, ptr[0x40]:{0*56/1:u8{=0,0,0x41,0x42}, 0x38:u8{=0}}) -> u8; gfields={0x00b2dd0c:nptr[0x58]:bytes, 0x00b471c4:ptr[0x400]:{0x2f0:ptr[0x80]:{4:u32{=4,4,3}, 8:u32[0..40], 0x18:i32[0..8], 0x28:ptr[0x40]:u32[0..31]}}, 0x00b36ac8:u32[0..3], 0x00b3ab10:i32[0..3], 0x00b36b0c*32/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
