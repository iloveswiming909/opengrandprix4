#include <gp4/gp4.h>
#include <gp4/d3d8.h>

// Tears down the loading-bar state: runs 0x004aa2c0 twice, releases the texture held in 0x00a64c5c
// (when set) and clears it, then clears the progress counter at 0x00a60718.
// FUNCTION: GP4 0x004aa280
void __cdecl FUN_004aa280() {
    GP4_GLOBAL(int32_t, 0x00a60718) = GP4_GLOBAL(int32_t, 0x0064ae60);
    gp4::cdecl_<0x004aa2c0, int>();
    gp4::cdecl_<0x004aa2c0, int>();
    IDirect3DTexture8* texture = GP4_GLOBAL(IDirect3DTexture8*, 0x00a64c5c);
    if (texture != nullptr) {
        texture->Release();
        GP4_GLOBAL(IDirect3DTexture8*, 0x00a64c5c) = nullptr;
    }
    GP4_GLOBAL(int32_t, 0x00a60718) = 0;
}
GP4_IMPL(0x004aa280, FUN_004aa280, "cdecl() -> void; globals=layout=d3ddev_00b2e808; gfields={0x00a64c5c:nptr[16]:com=IDirect3DTexture8, 0x00a4dc28:ptr[0x40]:{8:ptr[16]:com=IDirect3DDevice8}, 0x00a6c0fc:ptr[16]:com=IDirect3DDevice8}; comfail=off")
