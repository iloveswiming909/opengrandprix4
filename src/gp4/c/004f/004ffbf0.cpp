#include <gp4/gp4.h>

// Passes the text at 0x009fb2d4 to 0x005b4b50 with id 0x16e.
// FUNCTION: GP4 0x004ffbf0
void __cdecl FUN_004ffbf0() {
    gp4::cdecl_<0x005b4b50, void>(0x16e, GP4_ARRAY(uint8_t, 0x009fb2d4));
}
GP4_IMPL(0x004ffbf0, FUN_004ffbf0, "cdecl() -> void; gfields={0x009fb2d4:u8{=0,0x41,0x42}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3,3,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
