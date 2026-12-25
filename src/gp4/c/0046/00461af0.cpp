#include <gp4/gp4.h>

// FUNCTION: GP4 0x00461af0
int __fastcall FUN_00461af0(void* self, void* /*edx*/, int a1, int a2, int a3, int a4, int a5) {
    return gp4::thiscall_<0x00461b30, int>(self, a1, a2, a3, a4, static_cast<int>(0xbf000000u), 0x3f8ccccd,
                                           0x3ecccccd, a5, 0, 0);
}
GP4_IMPL(0x00461af0, FUN_00461af0, "thiscall(ptr[0x100]:{0x28:u32{=0x100},0x38:ptr[16]:com=IDirect3DCubeTexture8{fmt=21,w=4,h=4}}, ptr[0x10]:f32, i32, i32, i32, ptr[0x100]:bytes) -> i32; comfail=off")
