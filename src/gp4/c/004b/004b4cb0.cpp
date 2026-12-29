#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <string.h>

const uint32_t kShareByName = 2;           // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kBumpMap = 0x400;
const uint32_t kUseDefault = 0x7fffffff;
const uint32_t kFormatA8R8G8B8 = 0x15;
const uint32_t kFormatR5G6B5 = 0x17;
const uint32_t kFormatA4R4G4B4 = 0x1a;
const uint32_t kFormatA8R3G3B2 = 0x1d;

#pragma pack(push, 1)
struct TextureManager_004b4cb0 {
    uint8_t Unknown00[0x8ec];
    uint8_t DefaultLevels8ec;
};

struct RenderEngine_004b4cb0 {
    uint8_t Unknown00[4];
    TextureManager_004b4cb0* Manager04;
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x20cc];
    uint8_t HasLight20d8;
    uint8_t LightSet20d9;
    uint8_t Unknown20da[6];
    D3DLIGHT8 Light20e0;
    D3DLIGHT8 CurrentLight2148;
};
struct TextureSize_004b4cb0 {
    int32_t Width;
    int32_t Height;
};
#pragma pack(pop)
static_assert(sizeof(RenderEngine_004b4cb0) == 0x21b0, "engine size");

#define DAT_005f0b78 GP4_GLOBAL(float, 0x005f0b78)
#define DAT_0065e3d0 GP4_GLOBAL(uint8_t, 0x0065e3d0)       // bump mapping wanted
#define DAT_0065e3d1 GP4_GLOBAL(uint8_t, 0x0065e3d1)
#define DAT_0065e3d4 GP4_GLOBAL(int32_t, 0x0065e3d4)
#define DAT_0065e3d8 GP4_GLOBAL(float, 0x0065e3d8)
#define DAT_0065e3e0 GP4_ARRAY(float, 0x0065e3e0)          // one per track
#define DAT_0065e42c GP4_GLOBAL(int32_t, 0x0065e42c)
#define DAT_0065e430 GP4_ARRAY(int32_t, 0x0065e430)
#define DAT_0065e498 GP4_ARRAY(int32_t, 0x0065e498)
#define DAT_0065e500 GP4_ARRAY(int32_t, 0x0065e500)
#define DAT_0065e568 GP4_ARRAY(int32_t, 0x0065e568)
#define DAT_0065e5d0 GP4_ARRAY(TextureSize_004b4cb0, 0x0065e5d0)
#define DAT_0065e698 GP4_ARRAY(TextureSize_004b4cb0, 0x0065e698)
#define DAT_0065e968 GP4_ARRAY(int32_t, 0x0065e968)
#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define g_bTrack_PitSideSignFlag GP4_GLOBAL(int8_t, 0x00868582)
#define DAT_009fa994 GP4_GLOBAL(int32_t, 0x009fa994)       // 32-bit textures
#define DAT_00a66350 GP4_GLOBAL(uint8_t, 0x00a66350)
#define DAT_00a66d40 GP4_GLOBAL(int32_t, 0x00a66d40)
#define DAT_00a6763c GP4_GLOBAL(int32_t, 0x00a6763c)
#define DAT_00a67648 GP4_GLOBAL(int32_t, 0x00a67648)
#define DAT_00a67654 GP4_GLOBAL(int32_t, 0x00a67654)       // vertices: track, pit lane, pit verge
#define DAT_00a67658 GP4_GLOBAL(int32_t, 0x00a67658)
#define DAT_00a6765c GP4_GLOBAL(int32_t, 0x00a6765c)
#define DAT_00a676a4 GP4_GLOBAL(int32_t, 0x00a676a4)       // groups: track, pit lane, pit verge
#define DAT_00a676a8 GP4_GLOBAL(int32_t, 0x00a676a8)
#define DAT_00a676ac GP4_GLOBAL(int32_t, 0x00a676ac)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)

static int32_t CreateTexture(TextureManager_004b4cb0* manager, uint32_t format, const TextureSize_004b4cb0* size) {
    return gp4::thiscall_<0x00450710, int32_t>(manager, nullptr, 0, format, kUseDefault, 0, size->Width,
                                               size->Height);
}

static int32_t LoadTexture(TextureManager_004b4cb0* manager, const char* name, uint32_t flags) {
    return gp4::thiscall_<0x00450710, int32_t>(manager, name, flags, kUseDefault, kUseDefault, 0, 0, 0);
}

template <typename Pixel>
static void FillTexture(RenderEngine_004b4cb0* engine, int32_t texture, const TextureSize_004b4cb0* size,
                        Pixel value) {
    D3DLOCKED_RECT locked;
    gp4::thiscall_<0x004514f0, uint8_t>(engine->Manager04, texture, 0, &locked, nullptr, 0);
    Pixel* row = static_cast<Pixel*>(locked.pBits);
    for (int32_t y = 0; y < size->Height; y++) {
        for (int32_t x = 0; x < size->Width; x++) row[x] = value;
        row += locked.Pitch / static_cast<int32_t>(sizeof(Pixel));
    }
}

// Prepares the track surface for rendering: creates the 25 texture sets of the size table (filling the 64 texel
// wide ones with a neutral value), loads the tarmac textures, resets the tyre mark groups, sets light 1 and loads
// the track, pit lane and pit verge meshes.
// The spec stores TarmacMap.bmp under its full path in the texture table and gives the engine a light: without
// one the original hands an uninitialised light to the device. It also draws small sizes for the size table.
// FUNCTION: GP4 0x004b4cb0
void __cdecl FUN_004b4cb0(RenderEngine_004b4cb0* engine) {
    DAT_00a67654 = 0;
    DAT_00a67658 = 0;
    DAT_00a6765c = 0;
    DAT_00a676a4 = 0;
    DAT_00a676a8 = 0;
    DAT_00a676ac = 0;
    if (g_bTrack_PitSideSignFlag < 0)
        DAT_0065e3d8 = DAT_0065e3e0[trackIndex] + DAT_005f0b78;
    else
        DAT_0065e3d8 = DAT_0065e3e0[trackIndex] - DAT_005f0b78;

    TextureManager_004b4cb0* manager = engine->Manager04;
    const uint8_t defaultLevels = manager->DefaultLevels8ec;
    manager->DefaultLevels8ec = 1;
    int32_t i = 0;
    for (const TextureSize_004b4cb0* size = DAT_0065e5d0; size < DAT_0065e698; size++, i++) {
        if (DAT_009fa994 == 0) {
            DAT_0065e430[i] = CreateTexture(manager, kFormatR5G6B5, size);
            DAT_0065e498[i] = CreateTexture(manager, kFormatR5G6B5, size);
            DAT_0065e500[i] = CreateTexture(manager, kFormatA8R3G3B2, size);
            DAT_0065e568[i] = CreateTexture(manager, kFormatA8R3G3B2, size);
            if (DAT_0065e500[i] == -1) {
                DAT_0065e500[i] = CreateTexture(manager, kFormatA4R4G4B4, size);
                DAT_0065e568[i] = CreateTexture(manager, kFormatA4R4G4B4, size);
            }
        } else {
            DAT_0065e430[i] = CreateTexture(manager, kFormatA8R8G8B8, size);
            DAT_0065e498[i] = CreateTexture(manager, kFormatA8R8G8B8, size);
        }
        if (size->Width == 0x40) {
            if (DAT_009fa994 == 0)
                FillTexture<uint16_t>(engine, DAT_0065e498[i], size, 0x8888);
            else
                FillTexture<uint32_t>(engine, DAT_0065e498[i], size, 0x00747870);
            gp4::thiscall_<0x00451540, uint8_t>(engine->Manager04, DAT_0065e498[i], 0);
        }
    }

    gp4::thiscall_<0x0044f5c0, void>(manager);
    gp4::thiscall_<0x0044f4f0, void>(manager, GP4_ARRAY(const char, 0x0064340c));        // "maps\resources\"
    DAT_00a67648 = 0;
    DAT_0065e3d4 = 1;
    DAT_0065e3d0 = DAT_00a66350;
    DAT_00a66d40 = LoadTexture(manager, GP4_ARRAY(const char, 0x0065ea3c), kShareByName);    // "TarmacMap.bmp"
    manager->DefaultLevels8ec = defaultLevels;
    if (DAT_0065e3d0 != 0) {
        DAT_00a6763c = LoadTexture(manager, GP4_ARRAY(const char, 0x0065ea28), kBumpMap);    // "TarmacBumpMap.tga"
        DAT_00a67648 = 1;
        DAT_0065e3d4 = 0;
        if (DAT_0065e3d1 != 0) DAT_0065e42c = 2;
    } else {
        DAT_0065e3d1 = 0;
    }
    gp4::thiscall_<0x0044f5e0, void>(manager);

    memset(g_abTyreMarks_RenderGroupValid_Main, 0, 180);
    for (int32_t g = 0; g < 30; g++) DAT_0065e968[g] = -1;
    memset(g_abTyreMarks_RenderGroupValid_PitA, 0, 30);
    memset(g_abTyreMarks_RenderGroupValid_PitB, 0, 18);

    D3DLIGHT8 light;
    if (engine->HasLight20d8 != 0) light = engine->Light20e0;
    light.Direction.y = -0.5f;
    if (engine->Device08->SetLight(1, &light) >= 0) {
        engine->LightSet20d9 = 1;
        engine->CurrentLight2148 = light;
    }

    gp4::cdecl_<0x004ba5f0, void>(engine);
    gp4::cdecl_<0x004bae60, void>(engine);
    gp4::cdecl_<0x004bb3e0, void>(engine);
}
// The names of the texture table: "\maps\resources\", "\GP4\maps\resources\" and "\Games\maps\resources\" (the
// current directories of the model) + TarmacMap.bmp.
GP4_IMPL(0x004b4cb0, FUN_004b4cb0,
         "cdecl(ptr[0x2200]:{4:ptr[0xba0]:{4:ptr[0x24c8]:{4:ptr[0x30]:{0x24:ptr[0x98]:{0x44:u32{=0}}}, 8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x3000]:{0*3/0x4c:u32{=1,2,3}, "
         "0x004:ptr[0x30]:{0:u32{=0x70616d5c}, 4:u32{=0x65725c73}, 8:u32{=0x72756f73}, 0xc:u32{=0x5c736563}, 0x10:u32{=0x6d726154}, 0x14:u32{=0x614d6361}, 0x18:u32{=0x6d622e70}, 0x1c:u32{=0x70}}, "
         "0x050:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x70616d5c}, 8:u32{=0x65725c73}, 0xc:u32{=0x72756f73}, 0x10:u32{=0x5c736563}, 0x14:u32{=0x6d726154}, 0x18:u32{=0x614d6361}, 0x1c:u32{=0x6d622e70}, 0x20:u32{=0x70}}, "
         "0x09c:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x6d5c7365}, 8:u32{=0x5c737061}, 0xc:u32{=0x6f736572}, 0x10:u32{=0x65637275}, 0x14:u32{=0x61545c73}, 0x18:u32{=0x63616d72}, 0x1c:u32{=0x2e70614d}, 0x20:u32{=0x706d62}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=0xa0}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}, "
         "8:ptr[16]:com=IDirect3DDevice8, 0x20d8:u8{=1,2,0x80}, 0x20d9:u8{=0,1}, 0x20e0*26/4:f32{=0.25,1.0,-2.0,3.5}, 0x2148*26/4:f32[-9..9]}) -> void; "
         "gfields={0x0065e5d0*25/8:u32{=0x40,8,0x10}, 0x0065e5d4*25/8:u32{=1,2,4,8}, 0x00868582:u8{=0,1,0x80,0xff}, 0x007ad894:u32{=0,5}, 0x009fa994:u32{=0,1}, 0x00a66350:u8{=0,1}, 0x0065e3d1:u8{=0,1}, "
         "0x00a676c0*51/4:u32, 0x00a6782c*13/4:u32, 0x0065e968*30/4:u32, 0x00a539c4:u8{=0}, "
         "0x00a67660*3/4:u32{=0,0x1111}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; "
         "files={*.tga!:empty, "
         "*_pitlane.bin!:buf[0x400]:{4*255/4:u32{=1,2,3}, 0:u32{=4}, 0x24:u32{=0xffffff,0x11}, 0x84:u32{=2}, 0x8c:u32{=20}, 0x94:u32{=2}, 0x9c:u32{=20}, 0x184:u32{=10}, 0x194:u32{=10}}, "
         "*!:buf[0x26c0]:{4*2304/4:f32[-100..100], 0:u32{=256}, 0x24:u32{=0xffffff,0x3f800000}, "
         "0x2010*172/4:u32[16..63], 0x2004:u32{=1,2}, 0x2008:u32[16..63], 0x200c:u32{=12,16}, 0x20a4:u32{=20}, 0x20d4:u32{=18}, "
         "0x2404:u32{=2}, 0x2408:u32[0..99], 0x240c:u32{=16}, 0x2410*172/4:u32[80..255], 0x24d4:u32{=20}}}; "
         "comfail=off:IDirect3DDevice8::CreateTexture+IDirect3DTexture8::LockRect+IDirect3DTexture8::GetSurfaceLevel+IDirect3DSurface8::GetDesc+IDirect3DTexture8::GetLevelDesc+"
         "IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode+IDirect3DDevice8::GetCreationParameters+IDirect3DDevice8::GetDirect3D+IDirect3DDevice8::CreateVertexBuffer; "
         "maxinsn=64000000; wall=1800")
