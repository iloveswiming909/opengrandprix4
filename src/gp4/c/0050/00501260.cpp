#include <gp4/gp4.h>

// FUNCTION: GP4 0x00501260
int __cdecl FUN_00501260() {
    const int value = GP4_GLOBAL(int8_t, 0x007ad830);
    const uint32_t mode = GP4_GLOBAL(uint8_t, 0x007ad832);
    GP4_GLOBAL(uint32_t, 0x007ad87c) = mode;
    GP4_ARRAY(int32_t, 0x007ad84c)[mode] = value;
    gp4::stdcall_<0x00503b70, int>(0x0066b410);
    const int result = gp4::cdecl_<0x00478120, int>();
    GP4_GLOBAL(uint32_t, 0x00abc0f0) = 0;
    return result;
}
GP4_IMPL(0x00501260, FUN_00501260, "cdecl() -> i32; gfields={0x007ad830:u8, 0x007ad832:u8{=0,1,2,3}, 0x00a662b8:u32{=0,1}, 0x007ad835:u8{=0,1}, 0x007ad836:u8{=0,1}, 0x007ad837:u8{=0,1}, 0x007ad838:u8{=0,1}, 0x007ad839:u8{=0,1}, 0x007ad83a:u8{=0,1}}; maxinsn=100000000; wall=3600")
