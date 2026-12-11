#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef int32_t(__stdcall* DeviceSlot2)(void* device, void* arg);
typedef int32_t(__stdcall* DeviceSlot3)(void* device, int32_t state, void* arg);

// Converts the value on the x87 stack to an int with the CRT truncation routine 0x005daabc.
static int32_t Ftol(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// Sets the device viewport and the projection/view transforms for a view of the current back-buffer size
// (ints at 0x009ed5b8 / 0x009ed5bc). The viewport rectangle is the scaled (arg0, arg1, arg2, arg3) rectangle,
// centred when the aspect ratio W/H is at least the constant at 0x005fa6ac; then the matrices are built from
// the 0x0055cd4b / 0x0055d7c0 / 0x005b4f20 / 0x0055d435 helpers and set through device slot +0x94.
// FUNCTION: GP4 0x005cc820
int32_t __stdcall FUN_005cc820(float arg0, float arg1, float arg2, float arg3, int32_t arg4, int32_t arg5) {
    using namespace gp4::x87;
    int32_t viewport[6];
    float eye[3], at[3], up[3];
    uint8_t view[0x48];
    uint8_t proj[0x48];

    const float width = (float)GP4_GLOBAL(int32_t, 0x009ed5b8);
    const Ext hExt = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));
    const float height = narrow_f32(hExt);
    eye[0] = 0;
    eye[1] = arg3;
    eye[2] = 1.0f;
    at[0] = 0;
    at[1] = arg3;
    at[2] = -1.0f;
    up[0] = 0;
    up[1] = -1.0f;
    up[2] = 0;
    const Ext ratio = ext_f32(width) / hExt;
    const Ext k1 = ext_f32(GP4_GLOBAL(float, 0x005fa6a8));
    const Ext k2 = ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
    if ((fcom(ratio, ext_f32(GP4_GLOBAL(float, 0x005fa6ac))) & 0x0100u) == 0) {
        const Ext t = hExt * k1;
        const Ext u = (ext_f32(width) - t) * k2;
        viewport[0] = Ftol(u + t * ext_f32(arg0));
        const Ext w = (ext_f32(height) - hExt) * k2;
        viewport[1] = Ftol(w + hExt * ext_f32(arg1));
        viewport[2] = Ftol(t * ext_f32(arg2));
        viewport[3] = Ftol(hExt * ext_f32(arg3));
    } else {
        viewport[0] = Ftol(ext_f32(width) * ext_f32(arg0));
        viewport[1] = Ftol(hExt * ext_f32(arg1));
        viewport[2] = Ftol(ext_f32(width) * ext_f32(arg2));
        viewport[3] = Ftol(hExt * ext_f32(arg3));
    }
    viewport[4] = 0;
    viewport[5] = 0x3f800000;

    void* device = GP4_GLOBAL(void*, 0x00b2e808);
    ((DeviceSlot2)(*(void***)device)[0xa0 / 4])(device, viewport);
    gp4::stdcall_<0x0055cd4b, int32_t>((void*)0x00b2e7c8, arg4, arg5, 0);
    gp4::stdcall_<0x0055d7c0, int32_t>(proj, 0, arg2, 0, arg3, 0, 1.0f);
    device = GP4_GLOBAL(void*, 0x00b2e808);
    ((DeviceSlot3)(*(void***)device)[0x94 / 4])(device, 3, proj);
    gp4::cdecl_<0x005b4f20, void>(view);
    gp4::stdcall_<0x0055d435, int32_t>(view, eye, at, up);
    device = GP4_GLOBAL(void*, 0x00b2e808);
    return ((DeviceSlot3)(*(void***)device)[0x94 / 4])(device, 2, view);
}
GP4_IMPL(0x005cc820, FUN_005cc820, "stdcall(f32[0..2], f32[0..2], f32[0.5..3], f32[0.5..3], i32[0..3], i32[0..3]) -> i32; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[100..2000], 0x009ed5bc:i32[100..2000]}")
