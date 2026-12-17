#include <gp4/gp4.h>
#include <gp4/d3d8.h>

// Starts a frame on the global device: sets the viewport (0,0,w,h,0..1) unless the byte at 0x00b4764b is
// set, clears the target with colour 0x777777 (flags 1, z 1.0), then BeginScene.
// FUNCTION: GP4 0x005b5140
void __cdecl FUN_005b5140(void) {
    D3DVIEWPORT8 vp;
    vp.X = 0;
    vp.Y = 0;
    vp.Width = GP4_GLOBAL(uint32_t, 0x00b2dd00);
    vp.Height = GP4_GLOBAL(uint32_t, 0x00b2dcfc);
    vp.MinZ = 0.0f;
    vp.MaxZ = 1.0f;
    if (GP4_GLOBAL(uint8_t, 0x00b4764b) == 0) {
        GP4_D3D_DEVICE->SetViewport(&vp);
    }
    GP4_D3D_DEVICE->Clear(0, nullptr, 1, 0x777777, 1.0f, 0);
    GP4_D3D_DEVICE->BeginScene();
}
GP4_IMPL(0x005b5140, FUN_005b5140, "cdecl() -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b4764b:u8{=0,1}}")
