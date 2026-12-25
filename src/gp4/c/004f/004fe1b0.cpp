#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)
#define DAT_005f0fa0 GP4_GLOBAL(float, 0x005f0fa0)
#define DAT_005f0fa4 GP4_GLOBAL(float, 0x005f0fa4)
#define DAT_005f0fa8 GP4_GLOBAL(float, 0x005f0fa8)

// Converts two integer corner points to floats (x scaled by 0x005f0fa4 less 0x005f0fa0, y by
// 0x005f0fa8 less 0x005f04d8) and passes them to 0x005b46d0. The fifth stack argument is unused.
// FUNCTION: GP4 0x004fe1b0
void __stdcall FUN_004fe1b0(int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t /*unused*/) {
    using namespace gp4::x87;
    const float bottom = narrow_f32(ext_i32(y2) * ext_f32(DAT_005f0fa8) - ext_f32(DAT_005f04d8));
    const float right = narrow_f32(ext_i32(x2) * ext_f32(DAT_005f0fa4) - ext_f32(DAT_005f0fa0));
    const float top = narrow_f32(ext_i32(y1) * ext_f32(DAT_005f0fa8) - ext_f32(DAT_005f04d8));
    const float left = narrow_f32(ext_i32(x1) * ext_f32(DAT_005f0fa4) - ext_f32(DAT_005f0fa0));
    gp4::cdecl_<0x005b46d0, void>(left, top, right, bottom);
}
GP4_IMPL(0x004fe1b0, FUN_004fe1b0, "stdcall(i32, i32, i32, i32, i32) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b2dd0c:nptr[0x100]:{0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}, 0x18:i32[0..3], 0x4c:u32{=0,1}, 0x34:u32{=0,1,2}}}")
