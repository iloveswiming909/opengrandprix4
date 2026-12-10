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
    uint8_t Unknown00[0x24];
    TextureManager* Manager;
};
#pragma pack(pop)

// Locks level `level` of texture slot `index` (IDirect3DTexture8::LockRect, vtable +0x40);
// true when the call succeeds. Index -1 means no texture: false.
// FUNCTION: GP4 0x004514f0
bool __fastcall FUN_004514f0(TextureOwner* self, void* /*edx*/, int index, uint32_t level,
                             D3DLOCKED_RECT* lockedRect, const RECT_* rect, uint32_t flags) {
    if (index == -1) {
        return false;
    }
    IDirect3DTexture8* texture = self->Manager->Slots[index].Texture;
    HRESULT_ hr = texture->LockRect(level, lockedRect, rect, flags);
    return hr >= 0;
}
GP4_IMPL(0x004514f0, FUN_004514f0, "thiscall(ptr[0x40]:layout=texmgr_00451540, i32[-1..7], i32[0..3], ptr[0x10]:bytes, nptr[0x10]:bytes, u32{=0,0x10,0x2000}) -> u8")
