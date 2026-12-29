#include <gp4/gp4.h>

#pragma pack(push, 1)
struct RenderTextureCell_0045e770 {
    uint8_t Unknown00[0x18];
    int32_t TextureIndex18;            // slot in the texture manager, -1: none
};
struct RenderTextureAtlas_0045e770 {
    uint8_t Unknown00[0xc];
    RenderTextureCell_0045e770* Cells0c;
};
#pragma pack(pop)

// Returns the texture-manager slot of render-texture cell `index`.
// FUNCTION: GP4 0x0045e770
int32_t __fastcall FUN_0045e770(RenderTextureAtlas_0045e770* self, void* /*edx*/, uint32_t index) {
    return self->Cells0c[index].TextureIndex18;
}
GP4_IMPL(0x0045e770, FUN_0045e770, "thiscall(ptr[0x10]:{*bytes, 0xc:ptr[0x380]:bytes}, u32[0..31]) -> i32")
