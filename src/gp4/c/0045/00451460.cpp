#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct TextureSlot {
    IDirect3DTexture8* Texture;
    uint8_t Unknown04[0x48];
};
struct TextureManager {
    uint8_t Unknown00[0x38];
    TextureSlot Slots[1];
};
struct TextureOwner {
    uint8_t Unknown00[4];
    void* Copier;
    uint8_t Unknown08[0x1c];
    TextureManager* Manager;
};
#pragma pack(pop)

// Copies a surface into level 0 of texture slot `index`, then rebuilds the other mip levels.
// FUNCTION: GP4 0x00451460
uint8_t __fastcall FUN_00451460(TextureOwner* self, void* /*edx*/, int index, IDirect3DSurface8* source,
                                void* sourceRect, void* destRect, uint32_t filter) {
    uint8_t copied = 0;
    const int slot = index;
    IDirect3DSurface8** out = reinterpret_cast<IDirect3DSurface8**>(&index);
    if (self->Manager->Slots[slot].Texture->GetSurfaceLevel(0, out) >= 0) {
        copied = gp4::thiscall_<0x0044c990, uint8_t>(self->Copier, source, sourceRect, *out, destRect);
        (*out)->Release();
        if (self->Manager->Slots[slot].Texture->GetLevelCount() > 1) {
            gp4::stdcall_<0x0055fec0, int>(self->Manager->Slots[slot].Texture, 0, 0, filter);
        }
    }
    return copied;
}
GP4_IMPL(0x00451460, FUN_00451460,
         "thiscall(ptr[0x40]:{4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8},0x24:ptr[0x100]:{0x38:ptr[0x10]:com=IDirect3DTexture8,0x84:ptr[0x10]:com=IDirect3DTexture8}}, i32[0..1], ptr[0x10]:com=IDirect3DSurface8, ptr[0x10]:i32[0..2], ptr[0x10]:i32[0..2], u32[1..5]) -> u8; comfail=off:IDirect3DSurface8::GetDesc")
