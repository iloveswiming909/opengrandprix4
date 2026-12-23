#include <gp4/gp4.h>

// FUNCTION: GP4 0x004a6130
int32_t __cdecl FUN_004a6130() {
    int32_t tile;
    const int32_t mode = GP4_GLOBAL(int32_t, 0x00a69880);
    if (mode == 0) {
        tile = GP4_GLOBAL(int32_t, 0x00a6987c) / 8 + 0x313;
    } else if (mode == 1) {
        tile = GP4_GLOBAL(int32_t, 0x00a6987c) / 8 + 0x314;
    } else {
        if (mode != 2) {
            return 0;
        }
        tile = GP4_GLOBAL(int32_t, 0x00a6987c) / 64 + 0x318;
    }
    if ((int16_t)tile != 0) {
        gp4::cdecl_<0x004a61a0, int32_t>(tile & 0xffff, GP4_GLOBAL(void*, 0x00a69878));
    }
    return 0;
}
GP4_IMPL(0x004a6130, FUN_004a6130, "cdecl() -> i32; globals=fuzz:i32; comfail=off; gfields={0x00a69878:ptr[0x2000]:bytes, 0x00a6987c:i32{=0,1,8,40,47,0xfffffff0,0xfffffff8,0xffffffff,0xffffe768}, 0x00a69880:u32{=0,1,2,3}, 0x00645950:i32{=0xffffffff,1,2,3}, 0x0064594c:i32[1..2], 0x00a709fa:u8{=0,1}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x0065d7e8*894/4:i32[0..7], 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x2f8]:{0x38*8/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*8/0x4c:u32{=0x1a,0}}}}}")
