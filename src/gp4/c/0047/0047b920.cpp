// Accepted with a waiver for the block that needs GetTextureIndex to fail.
#include <gp4/gp4.h>

const uint32_t kUsageDynamicWriteOnly = 0x208;
const uint32_t kShareByName = 2;           // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kUseDefault = 0x7fffffff;

#pragma pack(push, 1)
struct TextureSlot_0047b920 {
    uint8_t Unknown00[0x38];
    void* Texture38;
    uint8_t Unknown3c[0x10];
};
struct TextureManager_0047b920 {
    uint8_t Unknown00[0x24];
    TextureSlot_0047b920* Slots24;
};
struct RenderEngine_0047b920 {
    uint8_t Unknown00[4];
    TextureManager_0047b920* Manager04;
};
#pragma pack(pop)
static_assert(sizeof(TextureSlot_0047b920) == 0x4c, "slot stride");

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_00a4a300 GP4_GLOBAL(void*, 0x00a4a300)         // the smoke texture
#define DAT_00a4a304 GP4_GLOBAL(int32_t, 0x00a4a304)       // its index
#define DAT_00a4b314 GP4_GLOBAL(void*, 0x00a4b314)         // vertex buffer of the particles
#define DAT_00a4b318 GP4_GLOBAL(void*, 0x00a4b318)         // vertex buffer of the sparks
#define g_pD3DEngine GP4_GLOBAL(RenderEngine_0047b920*, 0x00a4dc28)

static int32_t CreateVertices(uint32_t bytes, void** out) {
    return gp4::thiscall_<0x0044f0a0, int32_t>(g_pD3DEngine->Manager04, bytes, kUsageDynamicWriteOnly, 0, 0, out,
                                               GP4_ARRAY(const char, 0x00643494));       // "GP4PARTICLESYSTEM.CPP"
}

// Creates the vertex buffers of the particles and the sparks and loads the smoke texture.
// FUNCTION: GP4 0x0047b920
void __cdecl InitParticlesOldStyle() {
    DAT_00a4b314 = nullptr;
    if (CreateVertices(0x16800, &DAT_00a4b314) < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064345c));
        return;
    }
    DAT_00a4b318 = nullptr;
    if (CreateVertices(0xb40, &DAT_00a4b318) < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064341c));
        return;
    }

    DAT_00a4a300 = nullptr;
    gp4::thiscall_<0x0044f5c0, void>(g_pD3DEngine->Manager04);
    gp4::thiscall_<0x0044f4f0, void>(g_pD3DEngine->Manager04, GP4_ARRAY(const char, 0x0064340c));    // "maps\resources\"
    const int32_t texture = gp4::thiscall_<0x00450710, int32_t>(
        g_pD3DEngine->Manager04, GP4_ARRAY(const char, 0x006433fc), kShareByName, kUseDefault, kUseDefault, 0, 0, 0);
    DAT_00a4a304 = texture;                                                                // "onesmoke.tga"
    if (texture == -1)
        DAT_00a4a300 = nullptr;
    else
        DAT_00a4a300 = g_pD3DEngine->Manager04->Slots24[texture].Texture38;
    gp4::thiscall_<0x0044f5e0, void>(g_pD3DEngine->Manager04);
}
// The names of the texture table: "\maps\resources\", "\GP4\maps\resources\" and "\Games\maps\resources\" (the
// current directories of the model) + onesmoke.tga; a slot out of use makes the texture load from an empty file.
GP4_IMPL(0x0047b920, InitParticlesOldStyle,
         "cdecl() -> void; gfields={0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, 0x38*3/0x4c:u32, "
         "0x004:ptr[0x30]:{0:u32{=0x70616d5c}, 4:u32{=0x65725c73}, 8:u32{=0x72756f73}, 0xc:u32{=0x5c736563}, 0x10:u32{=0x73656e6f}, 0x14:u32{=0x656b6f6d}, 0x18:u32{=0x6167742e}}, "
         "0x050:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x70616d5c}, 8:u32{=0x65725c73}, 0xc:u32{=0x72756f73}, 0x10:u32{=0x5c736563}, 0x14:u32{=0x73656e6f}, 0x18:u32{=0x656b6f6d}, 0x1c:u32{=0x6167742e}}, "
         "0x09c:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x6d5c7365}, 8:u32{=0x5c737061}, 0xc:u32{=0x6f736572}, 0x10:u32{=0x65637275}, 0x14:u32{=0x6e6f5c73}, 0x18:u32{=0x6f6d7365}, 0x1c:u32{=0x742e656b}, 0x20:u32{=0x6167}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}}, "
         "0x00a4a300:u32, 0x00a4a304:u32, 0x00a4b314:u32{=0,0x1111}, 0x00a4b318:u32{=0,0x2222}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; "
         "files={*.tga!:empty}; wall=1800")
