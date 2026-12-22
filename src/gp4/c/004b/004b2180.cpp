#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_0064c2a4 GP4_GLOBAL(int32_t, 0x0064c2a4)
#define DAT_0064c2a8 GP4_GLOBAL(int32_t, 0x0064c2a8)
#define DAT_00a662a4 GP4_GLOBAL(int32_t, 0x00a662a4)
#define DEVICE GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)

// Cached render-state switch: when `enable` is set, turns render states 0xf and 0x1b on (first time) and
// sets states 0x13 / 0x14 to `a` / `b` when they changed; when clear, turns 0xf and 0x1b off. The cache lives in
// 0x64c2a4/0x64c2a8 and 0xa662a4.
// FUNCTION: GP4 0x004b2180
void __cdecl RenderState_SetAlphaBlend(int32_t enable, int32_t a, int32_t b) {
    if (enable == 0) {
        a = 0;
        b = 0;
    }
    if ((b != DAT_0064c2a8) | (a != DAT_0064c2a4) | (enable != DAT_00a662a4)) {
        if (enable == 0) {
            if (DAT_00a662a4 != 0) {
                DEVICE->SetRenderState(0xf, 0);
                DEVICE->SetRenderState(0x1b, 0);
            }
        } else {
            if (DAT_00a662a4 == 0) {
                DEVICE->SetRenderState(0xf, 1);
                DEVICE->SetRenderState(0x1b, 1);
            }
            if (a != DAT_0064c2a4) {
                DEVICE->SetRenderState(0x13, a);
                DAT_0064c2a4 = a;
            }
            if (b != DAT_0064c2a8) {
                DEVICE->SetRenderState(0x14, b);
                DAT_0064c2a8 = b;
                DAT_00a662a4 = enable;
                return;
            }
        }
        DAT_00a662a4 = enable;
    }
}
GP4_IMPL(0x004b2180, RenderState_SetAlphaBlend, "cdecl(i32{=0,1}, i32{=0,1,2}, i32{=0,1,2}) -> void; globals=fuzz:i32+layout=d3ddev_00a6c0fc; gfields={0x0064c2a4:i32{=0,1,2}, 0x0064c2a8:i32{=0,1,2}, 0x00a662a4:i32{=0,1}}")
