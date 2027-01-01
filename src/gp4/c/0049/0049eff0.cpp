#include <gp4/gp4.h>

// Builds "<root>\maps\<track>\<track>.col" for the track and loads the minimal collision data from it,
// inside an init-step bracket.
// FUNCTION: GP4 0x0049eff0
void __stdcall FUN_0049eff0(int track) {
    char path[0x200];
    const char* const name = GP4_ARRAY(const char, 0x00645720) + track * 0x18;
    gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x0064a78c), GP4_ARRAY(const char, 0x00b1bfd8), name,
                                 name);
    gp4::cdecl_<0x0046b080, void>(GP4_ARRAY(const char, 0x0064a770));
    gp4::cdecl_<0x00451d40, void>(path);
    gp4::cdecl_<0x0046b110, void>();
}
GP4_IMPL(0x0049eff0, FUN_0049eff0,
         "stdcall(i32[0..16]) -> void; gfields={0x00b1bfd8:u16{=0x61}, 0x00a05c34:u32[0..0x50], 0x009fb034:u32,"
         " 0x00a05c28:u32{=1}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c3c:u32{=0},"
         " 0x00a03608:u32{=0x40}, 0x00a03a1c:u32{=1}, 0x00a03a18:u32{=0x9edc80}, 0x00a03a20:ptr[0x90]:{0:u8{=0x61},"
         "0x80:u32{=0xffffffff}}, 0x009edc80:ptr[0x200]:{0:u32{=4},4:u32{=0,1,2,3},8*12/4:f32{=-2.0,0.0,1.0,3.0,"
         "5.0},0x38*48/2:u16[0..3]}, 0x009edc84:u32{=0x200}, 0x009edc8c:u32{=9}, 0x009edc90:u32{=0x7f},"
         " 0x009edc98:u32{=0x1000}}; files={*.col!:empty, *!:empty}")
