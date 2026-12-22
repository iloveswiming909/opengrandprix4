#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)
#define DAT_00a4fd50 GP4_GLOBAL(float, 0x00a4fd50)
#define DAT_00a4fccc GP4_GLOBAL(float, 0x00a4fccc)
#define DAT_00a4f5a4 GP4_GLOBAL(float, 0x00a4f5a4)
#define DAT_00a51fc0 GP4_GLOBAL(float, 0x00a51fc0)

// Builds a perspective projection matrix at 0x00a50ac8 (near p1, far p2, field-of-view style angles
// p3 and p4 for the x and y scale), keeps the clip parameters in globals, copies the matrix into the
// renderer object at +0x2098 and passes it to the device's SetTransform(3, ...).

static __declspec(noinline) void Build(float nearZ, float farZ, float angleX, float angleY) {
    using namespace gp4::x87;
    float* m = GP4_ARRAY(float, 0x00a50ac8);
    const Ext q = ext_f32(farZ) / (ext_f32(farZ) - ext_f32(nearZ));
    DAT_00a4fd50 = angleX;
    DAT_00a4fccc = angleY;
    DAT_00a4f5a4 = farZ;
    for (int i = 0; i < 16; ++i) m[i] = 0.0f;
    DAT_00a51fc0 = nearZ;
    GP4_GLOBAL(uint32_t, 0x00a50af4) = 0x3f800000;
    const Ext scale = ext(GP4_GLOBAL(double, 0x005f07c8));
    const Ext num = ext(GP4_GLOBAL(double, 0x005f07c0));
    GP4_GLOBAL(float, 0x00a50ac8) = narrow_f32(num / fptan(ext_f32(angleX) * scale));
    GP4_GLOBAL(float, 0x00a50adc) = narrow_f32(num / fptan(ext_f32(angleY) * scale));
    GP4_GLOBAL(float, 0x00a50af0) = narrow_f32(q);
    GP4_GLOBAL(float, 0x00a50b00) = narrow_f32(fchs(q * ext_f32(nearZ)));
    uint8_t* obj = g_pD3DEngine;
    IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(obj + 8);
    float* dst = reinterpret_cast<float*>(obj + 0x2098);
    for (int i = 0; i < 16; ++i) dst[i] = m[i];
    dev->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(m));
}
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_pD3DEngine.
// FUNCTION: GP4 0x004939e0
void __cdecl FUN_004939e0(float nearZ, float farZ, float angleX, float angleY) { Build(nearZ, farZ, angleX, angleY); }
GP4_IMPL(0x004939e0, FUN_004939e0, "cdecl(f32[0.1..10], f32[20..2000], f32[0.2..2.0], f32[0.2..2.0]) -> void; gfields={0x00a4dc28:ptr[0x20e0]:{8:ptr[16]:com=IDirect3DDevice8}}")
