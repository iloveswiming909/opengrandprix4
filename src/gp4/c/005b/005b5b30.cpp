#include <gp4/gp4.h>

// Forwards its five stack arguments to 0x005b5670 on the sub-object at +0x18 (`ret 0x14`).
// FUNCTION: GP4 0x005b5b30
int32_t __fastcall FUN_005b5b30(uint8_t* self, void* /*edx*/, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    return gp4::thiscall_<0x005b5670, int32_t>(self + 0x18, a0, a1, a2, a3, a4);
}
GP4_IMPL(0x005b5b30, FUN_005b5b30, "thiscall(ptr[0x100]:{0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}, 0x4c:u32{=0,1}, 0x34:u32{=0,1,2}, 0x18:i32[0..3], 0x4c:i32{=0,1065353216}, 0x48:i32{=0,1065353216}}, i32[0..3], i32[0..3], i32[0..3], i32[0..3], i32[0..3]) -> i32; globals=layout=d3ddev_00b2e808")
