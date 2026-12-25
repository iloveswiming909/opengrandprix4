#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

// Converts the value on the x87 stack to an int with the CRT truncation routine 0x005daabc.
static int32_t Ftol(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// Sets the device viewport to the (left, top, width, height) rectangle scaled by the back-buffer size
// (ints at 0x009ed5b8 / 0x009ed5bc), letterboxed to the aspect ratio kept at self+0x20 when the back buffer
// is at least as wide as the constant at 0x005fa6ac; then sets the projection and view transforms.
// FUNCTION: GP4 0x005cc9f0
int32_t __fastcall FUN_005cc9f0(uint8_t* self, void* /*edx*/, float left, float top, float width, float height,
                                int32_t unused4, int32_t unused5) {
    using namespace gp4::x87;
    int32_t viewport[6];
    float at[3], up[3], eye[3];
    uint8_t view[0x40];
    uint8_t proj[0x40];

    const Ext ratio = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));
    *reinterpret_cast<float*>(self + 0x20) = narrow_f32(ratio);
    if ((fcom(ratio, ext_f32(GP4_GLOBAL(float, 0x005fa6ac))) & 0x0100u) == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x20) = 0x3faaaaab;
        const Ext h = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));
        const float hf = narrow_f32(h);
        const float boxWidth = narrow_f32(ext_f32(hf) * ext_f32(GP4_GLOBAL(float, 0x005fa6a8)));
        viewport[0] = Ftol((ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) - ext_f32(boxWidth)) *
                               ext_f32(GP4_GLOBAL(float, 0x005fa0cc)) +
                           ext_f32(boxWidth) * ext_f32(left));
        viewport[1] = Ftol((h - ext_f32(hf)) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc)) + ext_f32(hf) * ext_f32(top));
        viewport[2] = Ftol(ext_f32(boxWidth) * ext_f32(width));
        viewport[3] = Ftol(ext_f32(hf) * ext_f32(height));
    } else {
        const Ext w = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8));
        viewport[0] = Ftol(w * ext_f32(left));
        const Ext h = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));
        const float hf = narrow_f32(h);
        viewport[1] = Ftol(h * ext_f32(top));
        viewport[2] = Ftol(w * ext_f32(width));
        viewport[3] = Ftol(ext_f32(hf) * ext_f32(height));
    }
    viewport[4] = 0;
    viewport[5] = 0x3f800000;
    GP4_D3D_DEVICE->SetViewport(reinterpret_cast<const D3DVIEWPORT8*>(viewport));

    gp4::stdcall_<0x0055d57d, int>(
        proj,
        narrow_f32(ext_f32(width) * ext_f32(*reinterpret_cast<float*>(self + 0x20)) *
                   ext_f32(GP4_GLOBAL(float, 0x005fa218))),
        narrow_f32(ext_f32(height) * ext_f32(GP4_GLOBAL(float, 0x005fa218))), 0x3dcccccd, 0x44fa0000);
    GP4_D3D_DEVICE->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(proj));

    gp4::cdecl_<0x005b4f20, void>(view);
    eye[2] = -*reinterpret_cast<float*>(self + 0x10);
    eye[0] = 0.5f;
    eye[1] = 0;
    at[0] = 0.5f;
    at[1] = 0;
    at[2] = 0;
    up[0] = 0;
    up[1] = 1.0f;
    up[2] = 0;
    gp4::stdcall_<0x0055d435, int>(view, eye, at, up);
    return GP4_D3D_DEVICE->SetTransform(2, reinterpret_cast<const D3DMATRIX*>(view));
}
GP4_IMPL(0x005cc9f0, FUN_005cc9f0, "thiscall(ptr[0x28]:{0x10:f32[-100..100]}, f32[-2..2], f32[-2..2], f32[-2..2], f32[-2..2], i32, i32) -> i32; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:u32{640,800,1024,1280,1920,0x1000001},0x009ed5bc:u32{480,600,768,1024,0x1000003}}")
