#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)   // 0.5
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)   // 1.0
#define DAT_005f04e0 GP4_GLOBAL(float, 0x005f04e0)   // 1/32767
#define DAT_005f07ac GP4_GLOBAL(float, 0x005f07ac)
#define DAT_005f07b0 GP4_GLOBAL(float, 0x005f07b0)
#define DAT_005f0af4 GP4_GLOBAL(float, 0x005f0af4)

#define HazeTextureWidth GP4_GLOBAL(uint32_t, 0x0064ab7c)
#define HazeTextureHeight GP4_GLOBAL(uint32_t, 0x0064ab80)
#define HazeTexelU GP4_GLOBAL(float, 0x00a5b460)     // 1 / half the width
#define HazeTexelV GP4_GLOBAL(float, 0x00a5b464)
#define HazeScaleU GP4_GLOBAL(float, 0x00a5b468)
#define HazeScaleV GP4_GLOBAL(float, 0x00a5b46c)
#define HazeStepU GP4_GLOBAL(float, 0x00a5da34)
#define HazeStepV GP4_GLOBAL(float, 0x00a5da38)

const uint32_t kFmtR5G6B5 = 0x17;
const uint32_t kFmtD16 = 0x50;

#pragma pack(push, 1)
struct Color_004a6560 { float r, g, b, a; };
struct Vec4_004a6560 { float x, y, z, w; };
struct MaterialRecord_004a6560 {
    uint32_t InUse00;
    Color_004a6560 Diffuse04;
    Color_004a6560 Ambient14;
    Color_004a6560 Specular24;
    Color_004a6560 Emissive34;
    float Power44;
    uint32_t Unknown48;
    uint32_t Unknown4c;
    uint8_t Unknown50;
    uint8_t Unknown51[3];
};
struct TextureSlot_004a6560 {
    uint8_t Unknown00[0x18];
    uint32_t Width18;
    uint32_t Height1c;
    uint8_t IsCompressed20;
    uint8_t HasAlpha21;
    uint8_t Unknown22[0x2a];
};
struct TextureManager_004a6560 {
    uint8_t Unknown00[0x24];
    TextureSlot_004a6560* Slots24;
};
struct RenderEngine_004a6560 {
    uint8_t Unknown00[4];
    TextureManager_004a6560* Textures04;
};
struct HazeManager_004a6560 {
    const void* vtable;
    RenderEngine_004a6560* Engine04;
    void* RenderTextures08;
    uint32_t Material0c;
    uint8_t TextureCount10;
    uint8_t Unknown11[3];
    uint32_t Unknown14[0x10];
    uint8_t Unknown54;
    uint8_t Unknown55[3];
    int32_t Textures58[8];
};
#pragma pack(pop)
static_assert(sizeof(MaterialRecord_004a6560) == 0x54, "material record");
static_assert(sizeof(TextureSlot_004a6560) == 0x4c, "slot stride");

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

static __declspec(noinline) int32_t FloatToInt(const Ext& value) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static int32_t Distance(int32_t a, int32_t b) {
    const int32_t d = a - b;
    return d < 0 ? -d : d;
}

// White, not emissive; the alpha components are never set.
static uint32_t AddMaterial(TextureManager_004a6560* textures) {
    MaterialRecord_004a6560 material;
    material.Unknown48 = 0;
    material.Unknown4c = 0;
    material.Unknown50 = 0;
    material.Ambient14.r = 1.0f;
    material.Ambient14.g = 1.0f;
    material.Ambient14.b = 1.0f;
    material.Diffuse04.r = 0.0f;
    material.Diffuse04.g = 0.0f;
    material.Diffuse04.b = 0.0f;
    material.Specular24.r = 1.0f;
    material.Specular24.g = 1.0f;
    material.Specular24.b = 1.0f;
    material.Emissive34.r = 0.0f;
    material.Emissive34.g = 0.0f;
    material.Emissive34.b = 0.0f;
    material.Power44 = 15.0f;
    return gp4::thiscall_<0x00450b20, uint32_t>(textures, &material, 0);
}

// The power of two between 32 and 512 nearest to a fixed fraction of the back buffer's width.
static int32_t NearestTextureSize(uint32_t backBufferWidth) {
    const int32_t wanted = FloatToInt(ext_i64(static_cast<int64_t>(backBufferWidth)) * ext_f32(DAT_005f07b0) *
                                      ext_f32(DAT_005f07ac));
    const int32_t sizes[6] = {0x20, 0x40, 0x80, 0x100, 0x200, 0};
    int best = -1;
    for (int i = 0; sizes[i] != 0; i++) {
        if (best == -1 || Distance(sizes[i], wanted) < Distance(sizes[best], wanted)) best = i;
    }
    return sizes[best];
}

static int32_t TextureOfHandle(void* renderTextures, int32_t handle) {
    return gp4::thiscall_<0x0045e770, int32_t>(renderTextures, handle);
}

static float RandomSigned() {
    const Ext r = ext_i32(gp4::cdecl_<0x005db0e7, int32_t>()) * ext_f32(DAT_005f04e0) - ext_f32(DAT_005f0424);
    return narrow_f32(r + r);
}

// Builds the heat-haze manager: its material, `textureCount` square render textures (size from the back buffer's
// width when `textureSize` is 0), the 256 random directions and the texel scales. A handle without a texture
// clears the flags of the slot before the table and then reads through a null slot, as the original does.
// (after gp4-decomp's note, deoka31)
// A render-texture cell without a texture (-1) makes the original fault.
// FUNCTION: GP4 0x004a6560
HazeManager_004a6560* __fastcall CHazeManager_Ctor(HazeManager_004a6560* self, void* /*edx*/,
                                                   RenderEngine_004a6560* engine, void* renderTextures,
                                                   uint8_t textureCount, uint32_t backBufferWidth,
                                                   int32_t textureSize) {
    self->RenderTextures08 = renderTextures;
    self->vtable = GP4_ARRAY(const uint8_t, 0x005f0af8);
    self->Engine04 = engine;
    self->TextureCount10 = textureCount;
    self->Material0c = AddMaterial(engine->Textures04);
    self->Unknown54 = 0;
    for (int i = 0; i < 0x10; i++) self->Unknown14[i] = 0;
    for (int i = 0; i < 8; i++) self->Textures58[i] = -1;

    char text[256];
    if (textureSize == 0) {
        textureSize = NearestTextureSize(backBufferWidth);
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0064abc8), backBufferWidth, textureSize,
                                     textureSize);
    } else {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0064aba0), textureSize, textureSize);
    }
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);

    for (uint8_t i = 0; i < self->TextureCount10; i++) {
        const int32_t handle = gp4::thiscall_<0x0045e2d0, int32_t>(self->RenderTextures08, textureSize, textureSize,
                                                                   kFmtR5G6B5, kFmtD16, 0);
        self->Textures58[i] = handle;
        TextureManager_004a6560* textures = engine->Textures04;
        int32_t index = TextureOfHandle(self->RenderTextures08, handle);
        if (index == -1) textures->Slots24[-1].IsCompressed20 = 0;
        textures = engine->Textures04;
        index = TextureOfHandle(self->RenderTextures08, self->Textures58[i]);
        if (index == -1) textures->Slots24[-1].HasAlpha21 = 0;
        textures = engine->Textures04;
        index = TextureOfHandle(self->RenderTextures08, self->Textures58[i]);
        HazeTextureWidth = (index == -1 ? nullptr : &textures->Slots24[index])->Width18;
        textures = engine->Textures04;
        index = TextureOfHandle(self->RenderTextures08, self->Textures58[i]);
        HazeTextureHeight = (index == -1 ? nullptr : &textures->Slots24[index])->Height1c;
    }

    Vec4_004a6560* direction = GP4_ARRAY(Vec4_004a6560, 0x00a5da40);
    for (int i = 0; i < 256; i++) {
        direction[i].x = RandomSigned();
        direction[i].y = RandomSigned();
        direction[i].z = RandomSigned();
    }

    HazeStepU = 1.0f / 19.0f;
    HazeStepV = 1.0f / 19.0f;
    HazeTexelU = narrow_f32(ext_f32(DAT_005f0428) / ext_i64(static_cast<int64_t>(HazeTextureWidth >> 1)));
    HazeTexelV = narrow_f32(ext_f32(DAT_005f0428) / ext_i64(static_cast<int64_t>(HazeTextureHeight >> 1)));
    const Ext u = ext_f32(HazeTexelU);
    HazeScaleU = narrow_f32((ext_f32(DAT_005f0428) - (u + u)) * ext_f32(DAT_005f0af4));
    const Ext v = ext_f32(HazeTexelV);
    HazeScaleV = narrow_f32((ext_f32(DAT_005f0428) - (v + v)) * ext_f32(DAT_005f0af4));
    return self;
}
GP4_IMPL(0x004a6560, CHazeManager_Ctor,
         "thiscall(ptr[0x80]:bytes, "
         "ptr[0x10]:{4:ptr[0x50]:{0xc:u32[0..3], 0x28:ptr[0x150]:bytes@heap, 0x34:u32{=0xffffffff,0,1,2,3}, 0x40:u32{=1,3,0x1000}, 0x24:ptr[0x260]:bytes}}, "
         "ptr[0x118]:{8:u32{=0,1,3,5}, 0xc:ptr[0xe0]:{0x18*8/0x1c:u32[0..7]}@heap, 0x10:u32{=1}, 0x14:ptr[0x20]:bytes@heap, 0x104:u8{=0,1}, 0x108:u32{=32}, 0x10c:u32{=32}, 0x110:ptr[0x1000]:{0*32/1:u8{=0,1}}, "
         "4:ptr[0x10]:{4:ptr[0x900]:{8:u32[0..4], 0x20:u8{=0,1}, 0x30:u32{=0xffffffff,0xffffffff,0,1,2,3,4,5,6,7}, 0x3c:u32{=1,3,0x1000}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, 0x24:ptr[0x260]:bytes@heap, "
         "4:ptr[0x2ba0]:{0:u32{=0x005f04b8}, "
         "4:ptr[0x940]:{0x24:ptr[0x260]:{8*8/0x4c:u8{=0,1}, 0x28*8/0x4c:u32{=0}, 0x74:u32{=0x100}, 0x40*8/0x4c:ptr[16]:com=IDirect3DSurface8, "
         "0x44*8/0x4c:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005a8350}, 0x18:u32{=0x005a82b0}}}, 0x90:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005b73b0}, 0x24:u32{=0x005b73b0}, 0x28:u32{=0x005a82b0}}}, 0x48*8/0x4c:u32{=0xffffffff}}}, "
         "8:ptr[16]:com=IDirect3DDevice8, 0x1c*6/4:u32[0..640], 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x534*8/4:u32{=0,1}, 0x554:u32{=2,3}, 0x559:u8{=0,1,2,8}, 0x55c*4/4:u32[0..4], 0x570:u32{=0xffffffff,0,1}, "
         "0x574*256/1:u8{=0xff,0xff,0xff,0,1,2}, 0x674*8/8:u32{=0,1,2}, 0x678*8/8:u8[0..255], 0xe74:u8[0..3], "
         "0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*8/8:u32{=0,1,2}, 0x177c*8/8:u8[0..7], 0x177d*8/8:u8[0..31], 0x1f78:u8[0..3], "
         "0x1f7c*8/4:u32{=0,0x1000}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x14}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}, "
         "0x1fd8*16/4:f32{=0.0,1.0,-1.0,0.5}, 0x2018*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, "
         "0x2058:f32{=1.0,0.5}, 0x205c*4/4:f32{=0.0,0.25}, 0x206c:f32{=1.0,2.0}, 0x2070*4/4:f32{=0.0,0.25}, 0x2080:f32{=1.0,-1.0}, 0x2084:f32{=0.0}, 0x2088*3/4:f32{=0.0,3.0,-7.5}, 0x2094:f32{=1.0}, "
         "0x2098*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, 0x20d8:u8{=1,2}, 0x20e0*26/4:f32{=0.25,1.0,-2.0,3.5}, 0x24a4:u8{=0}, 0x24a8:u32{=0}, 0x24ac:u32{=0x400}, 0x24b0:ptr[0x1800]:bytes, 0x24b4:ptr[0x100]:bytes, "
         "0x24b8:u8{=0,1}, 0x24b9:u8{=1,1,0}, 0x24ba:u8{=0,1}, 0x24bc:u32{=0,1}, 0x24c0:u32{=0}}}}}, "
         "u8{=0,1,2,3}, u32{=640,800,1024,1280,1600,0,0xfffffff0}, u32{=0,0,0,0x40,0x80,0x100}) -> i32; "
         "globals=layout=d3ddev_00b2e808; gfields={0x0064ab7c:u32{=0,1,0x40,0x101,0xfffffffe}, 0x0064ab80:u32{=0,2,0x80,0x1ff}}; "
         "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode+IDirect3DDevice8::GetCreationParameters+IDirect3DDevice8::GetDirect3D+"
         "IDirect3DDevice8::CreateTexture+IDirect3DTexture8::GetSurfaceLevel+IDirect3DCubeTexture8::GetCubeMapSurface+"
         "IDirect3DSurface8::GetDesc+IDirect3DSurface8::LockRect+IDirect3DTexture8::GetLevelDesc+IDirect3DCubeTexture8::GetLevelDesc; maxinsn=64000000; wall=3600")
