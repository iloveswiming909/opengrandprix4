#include <gp4/gp4.h>

// FUNCTION: GP4 0x005b5670
void __fastcall FUN_005b5670(uint8_t* self, void*, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
    if (*reinterpret_cast<int32_t*>(self + 0x2c) == 0) {
        gp4::thiscall_<0x005bc300, int>(self, *reinterpret_cast<int32_t*>(self + 0x34), a1, a2, a5, 3);
    } else {
        gp4::thiscall_<0x005bc4a0, int>(self, a1, a2, a5);
    }
    gp4::thiscall_<0x005bc560, int>(self, a3, a4, a5);
    *(self + 0x30) = 1;
    ++*reinterpret_cast<int32_t*>(self + 0x2c);
}
GP4_IMPL(0x005b5670, FUN_005b5670, "thiscall(ptr[0x40]:{0:i32{=0}, 4:f32[-100..100], 8:f32[-100..100], 0x20:ptr[16]:com=IDirect3DVertexBuffer8, 0x24:i32[-10..10], 0x2c:i32{=0,1,2}, 0x34:i32[0..64]}, f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], u32) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
