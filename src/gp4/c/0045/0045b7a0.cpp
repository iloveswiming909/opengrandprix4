#include <gp4/gp4.h>

const uint32_t kUsageDynamicWriteOnly = 0x208;
const uint32_t kShareByName = 2;           // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kUseDefault = 0x7fffffff;

#pragma pack(push, 1)
struct TextureManager_0045b7a0 {
    uint8_t Unknown00[0x8ec];
    uint8_t DefaultLevels8ec;
};
struct RenderEngine_0045b7a0 {
    uint8_t Unknown00[4];
    TextureManager_0045b7a0* Manager04;
};
struct Rect_0045b7a0 {
    int32_t Left, Top, Right, Bottom;
};
struct OverlaySprite_0045b7a0 {
    RenderEngine_0045b7a0* Engine00;
    int32_t Texture04;
    uint32_t Unknown08;
    void* Vertices0c;
    Rect_0045b7a0 Rect10;
    uint32_t Color20;
    uint8_t Unknown24;
    uint8_t Unknown25[2];
    uint8_t Flag27;                        // texture coordinates 0..1, not taken from the texture's size
    uint8_t Unknown28[0x40];
};
#pragma pack(pop)
static_assert(sizeof(OverlaySprite_0045b7a0) == 0x68, "sprite size");

// Creates a screen overlay quad showing the texture `textureName` (loaded without mipmaps) in `rect`. Returns null
// when the allocation fails.
// The spec's names have a drive, so the base path set here does not count; one name in four is not in the texture
// table and is loaded from an empty file.
// FUNCTION: GP4 0x0045b7a0
OverlaySprite_0045b7a0* __cdecl FUN_0045b7a0(RenderEngine_0045b7a0* engine, const Rect_0045b7a0* rect,
                                             const char* textureName, uint32_t color) {
    const uint8_t defaultLevels = engine->Manager04->DefaultLevels8ec;
    engine->Manager04->DefaultLevels8ec = 1;
    gp4::thiscall_<0x0044f5c0, void>(engine->Manager04);
    gp4::thiscall_<0x0044f4f0, void>(engine->Manager04, GP4_ARRAY(const char, 0x0063f2f8));
    const int32_t texture = gp4::thiscall_<0x00450710, int32_t>(engine->Manager04, textureName, kShareByName,
                                                                kUseDefault, kUseDefault, 0, 0, 0);
    gp4::thiscall_<0x0044f5e0, void>(engine->Manager04);
    engine->Manager04->DefaultLevels8ec = defaultLevels;

    OverlaySprite_0045b7a0* sprite = gp4::cdecl_<0x005dbeed, OverlaySprite_0045b7a0*>(sizeof(OverlaySprite_0045b7a0));
    if (sprite == nullptr) return nullptr;
    uint32_t* words = reinterpret_cast<uint32_t*>(sprite);
    for (int i = 0; i < 0x1a; i++) words[i] = 0;
    sprite->Color20 = color;
    sprite->Texture04 = texture;
    sprite->Vertices0c = nullptr;
    sprite->Engine00 = engine;
    sprite->Rect10 = *rect;
    sprite->Unknown24 = 1;
    sprite->Flag27 = 1;
    gp4::thiscall_<0x0044f0a0, int32_t>(engine->Manager04, 0xa8, kUsageDynamicWriteOnly, 0x144, 0,
                                        &sprite->Vertices0c, GP4_ARRAY(const char, 0x0063f2e8));    // "GP4OVERLAY.CPP"
    gp4::cdecl_<0x0045b920, void>(sprite);
    return sprite;
}
GP4_IMPL(0x0045b7a0, FUN_0045b7a0,
         "cdecl(ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, "
         "0x004:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x31}}, 0x050:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x32}}, "
         "0x09c:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x33}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}}, "
         "ptr[0x10]:i32[-200..800], ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x31,0x32,0x33,0x34}}, u32) -> u32; "
         "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; "
         "files={*!:empty}; comfail=off:IDirect3DVertexBuffer8::Lock; allocfail=0x70#1; wall=1800")
