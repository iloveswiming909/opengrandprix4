#include <gp4/gp4.h>

// Formats "<count><text><total><text>" (the singular or plural text by count) and shows it in the
// text item 0x2d9.
// FUNCTION: GP4 0x004fd7d0
void __stdcall FUN_004fd7d0(int count, int total) {
    char buf[0x20];
    gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x00669edc), count,
                                 GP4_ARRAY(const char*, 0x00835846)[(count != 1) + 0x81c], total,
                                 GP4_GLOBAL(const char*, 0x008378be));
    gp4::cdecl_<0x005b4b50, void>(0x2d9, buf);
}
GP4_IMPL(0x004fd7d0, FUN_004fd7d0, "stdcall(i32{=0,1,2,5,22,-1}, i32[0..99]) -> void; gfields={0x008378b6:ptr[0x10]:{0:u8{=0x41,0x42,0}, 1:u8{=0x41,0}}, 0x008378ba:ptr[0x10]:{0:u8{=0x42,0x43,0}, 1:u8{=0x44,0}}, 0x008378be:ptr[0x10]:{0:u8{=0x45,0x46,0}, 1:u8{=0x47,0}}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3,3,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
