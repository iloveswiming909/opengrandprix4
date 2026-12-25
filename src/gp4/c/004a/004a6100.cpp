#include <gp4/gp4.h>
#include <gp4/d3d8.h>

// When the flag byte at 0x0064ab24 is clear, sets Direct3D render state 0x16 to 2 on the device at
// 0x00a6c0fc (if there is one) and sets the flag. Returns 0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004a6100
int32_t __cdecl D3D_SetCullModeCW_Cached() {
    if (GP4_GLOBAL(uint8_t, 0x0064ab24) == 0) {
        IDirect3DDevice8* device = GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc);
        if (device != nullptr) {
            device->SetRenderState(0x16, 2);
        }
        GP4_GLOBAL(uint8_t, 0x0064ab24) = 1;
    }
    return 0;
}
GP4_IMPL(0x004a6100, D3D_SetCullModeCW_Cached, "cdecl() -> i32; globals=fuzz:i32; gfields={0x00a6c0fc:nptr[16]:com=IDirect3DDevice8, 0x0064ab24:u8{=0,1}}")
