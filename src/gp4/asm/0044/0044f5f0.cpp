#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)   // 1.0
#define DAT_005f0508 GP4_GLOBAL(float, 0x005f0508)   // normal bias
#define DAT_005f050c GP4_GLOBAL(float, 0x005f050c)   // normal scale
#define DAT_005f0510 GP4_GLOBAL(float, 0x005f0510)   // height scale
#define DAT_005f0514 GP4_GLOBAL(float, 0x005f0514)   // 1/255
#define DAT_005f0518 GP4_GLOBAL(float, 0x005f0518)   // flattening per mip level

const uint32_t kRenderTarget = 0xc0;
const uint32_t kRenderTargetDepth = 0x40;
const uint32_t kCubeMap = 0x100;
const uint32_t kBumpMap = 0x400;
const uint32_t kFmtA8R8G8B8 = 0x15;
const uint32_t kFmtX8R8G8B8 = 0x16;
const uint32_t kPoolDefault = 0;
const uint32_t kPoolManaged = 1;

#pragma pack(push, 1)
struct RenderEngine_0044f5f0 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
};
struct TextureSlot_0044f5f0 {
    uint32_t InUse00;
    char* Name04;
    uint8_t Levels08;
    uint8_t Unknown09[3];
    uint32_t Format0c;                 // -2: the back buffer's format
    uint32_t DepthFormat10;
    uint32_t ActualFormat14;
    uint32_t Width18;
    uint32_t Height1c;
    uint8_t IsCompressed20;
    uint8_t HasAlpha21;
    uint8_t Flag22;
    uint8_t Unknown23;
    uint32_t Usage24;
    uint32_t Flags28;
    uint32_t WantedWidth2c;
    uint32_t WantedHeight30;
    uint8_t Unknown34[4];
    IDirect3DBaseTexture8* Texture38;
    uint8_t Unknown3c[4];
    IDirect3DSurface8* Surface40;
    IUnknown_* RenderTo44;             // ID3DXRenderToSurface or ID3DXRenderToEnvMap
    int32_t DepthIndex48;
};
struct TextureManager_0044f5f0 {
    uint8_t Unknown00[4];
    RenderEngine_0044f5f0* Engine04;
    uint8_t Unknown08[0x18];
    uint8_t UseBackBufferFormat20;
    uint8_t Unknown21[3];
    TextureSlot_0044f5f0* Slots24;
    uint8_t Unknown28[0x8d0];
    uint32_t Filter8f8;
};
struct Vec3_0044f5f0 { float x, y, z; };
#pragma pack(pop)
static_assert(sizeof(TextureSlot_0044f5f0) == 0x4c, "slot stride");

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

static void DebugPrint(const char* text) { GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text); }

static __declspec(noinline) int32_t FloatToInt(const Ext& value) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static Ext FromUnsigned(uint32_t value) { return ext_i64(static_cast<int64_t>(value)); }

static __declspec(noinline) char* CopyString(const char* text) {
    uint32_t size = 0;
    while (text[size++] != 0) {}
    char* copy = static_cast<char*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size));
    char* out = copy;
    char ch;
    do {
        ch = *text++;
        *out++ = ch;
    } while (ch != 0);
    return copy;
}

static __declspec(noinline) void ReleaseSlot(TextureSlot_0044f5f0* slot) {
    if (slot->RenderTo44 != nullptr) slot->RenderTo44->Release();
    slot->RenderTo44 = nullptr;
    if (slot->Surface40 != nullptr) slot->Surface40->Release();
    slot->Surface40 = nullptr;
    if (slot->Texture38 != nullptr) slot->Texture38->Release();
    slot->Texture38 = nullptr;
    if (slot->Name04 != nullptr)
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, slot->Name04);
    slot->Name04 = nullptr;
}

static int32_t LoadTextureFile(TextureManager_0044f5f0* self, TextureSlot_0044f5f0* slot, uint32_t width,
                               uint32_t height, float scale, uint32_t levels, uint32_t usage, uint32_t format,
                               uint32_t pool) {
    return gp4::thiscall_<0x00450370, int32_t>(self, slot, width, height, scale, levels, usage, format, pool);
}

static uint32_t ReadLevelDesc(TextureManager_0044f5f0* self, TextureSlot_0044f5f0* slot) {
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(self);
    gp4_call_regs_stdcall1(0x004505f0, &c, reinterpret_cast<uint32_t>(slot));
    return c.edx;
}

// The depth format of a render target: the device's own when the colour format follows the back buffer.
static uint32_t DepthFormatFor(TextureManager_0044f5f0* self, uint32_t format, bool hasDepth, bool followScreen) {
    if (hasDepth && followScreen) {
        IDirect3DSurface8* depth;
        if (self->Engine04->Device08->GetDepthStencilSurface(&depth) >= 0) {
            D3DSURFACE_DESC desc;
            depth->GetDesc(&desc);
            depth->Release();
            format = desc.Format;
        }
    }
    return format;
}

static int32_t CreateCubeTarget(TextureManager_0044f5f0* self, int32_t index, uint32_t width, uint32_t levels,
                                uint32_t format, uint32_t pool, uint32_t depthFormat, bool followScreen) {
    int32_t hr = gp4::stdcall_<0x0055fb5b, int32_t>(self->Engine04->Device08, width, levels, 1, format, pool,
                                                    &self->Slots24[index].Texture38);
    if (hr < 0) {
        hr = gp4::stdcall_<0x0055fb5b, int32_t>(self->Engine04->Device08, width, levels, 0, format, 1,
                                                &self->Slots24[index].Texture38);
        DebugPrint(GP4_ARRAY(const char, 0x0063e9c0));
        if (hr < 0) {
            DebugPrint(GP4_ARRAY(const char, 0x0063e97c));
            return hr;
        }
    }
    TextureSlot_0044f5f0* slot = &self->Slots24[index];
    static_cast<IDirect3DCubeTexture8*>(slot->Texture38)->GetCubeMapSurface(2, 0, &slot->Surface40);
    D3DSURFACE_DESC desc;
    self->Slots24[index].Surface40->GetDesc(&desc);
    self->Slots24[index].ActualFormat14 = desc.Format;
    bool hasDepth = (self->Slots24[index].Flags28 & kRenderTarget) == kRenderTargetDepth;
    depthFormat = DepthFormatFor(self, depthFormat, hasDepth, followScreen);
    hr = gp4::stdcall_<0x0056096e, int32_t>(self->Engine04->Device08, desc.Width, desc.Format,
                                            static_cast<uint32_t>(hasDepth), depthFormat,
                                            &self->Slots24[index].RenderTo44);
    if (hr < 0) DebugPrint(GP4_ARRAY(const char, 0x0063e948));
    return hr;
}

static int32_t CreateSurfaceTarget(TextureManager_0044f5f0* self, int32_t index, uint32_t width, uint32_t height,
                                   uint32_t levels, uint32_t format, uint32_t pool, uint32_t depthFormat,
                                   bool followScreen) {
    int32_t hr = gp4::cdecl_<0x00464b20, int32_t>(self->Engine04->Device08, width, height, levels, 1, format, pool,
                                                  &self->Slots24[index].Texture38);
    if (hr < 0) {
        hr = gp4::cdecl_<0x00464b20, int32_t>(self->Engine04->Device08, width, height, levels, 0, format, 1,
                                              &self->Slots24[index].Texture38);
        DebugPrint(GP4_ARRAY(const char, 0x0063e9c0));
        if (hr < 0) {
            DebugPrint(GP4_ARRAY(const char, 0x0063e97c));
            return hr;
        }
    }
    TextureSlot_0044f5f0* slot = &self->Slots24[index];
    static_cast<IDirect3DTexture8*>(slot->Texture38)->GetSurfaceLevel(0, &slot->Surface40);
    D3DSURFACE_DESC desc;
    self->Slots24[index].Surface40->GetDesc(&desc);
    self->Slots24[index].ActualFormat14 = desc.Format;
    bool hasDepth = (self->Slots24[index].Flags28 & kRenderTarget) == kRenderTargetDepth;
    depthFormat = DepthFormatFor(self, depthFormat, hasDepth, followScreen);
    hr = gp4::stdcall_<0x005608f2, int32_t>(self->Engine04->Device08, desc.Width, desc.Height, desc.Format,
                                            static_cast<uint32_t>(hasDepth), depthFormat,
                                            &self->Slots24[index].RenderTo44);
    if (hr < 0) DebugPrint(GP4_ARRAY(const char, 0x0063e914));
    return hr;
}

// Loads the six face images (the slot's name is a format taking RIGHT, LEFT, TOP, BOTTOM, BACK, FRONT) one after
// the other into a temporary slot and copies every mip level into the slot's cube texture.
static int32_t LoadCubeFaces(TextureManager_0044f5f0* self, int32_t index, uint32_t width, uint32_t levels,
                             float scale, uint32_t usage, uint32_t format, uint32_t pool) {
    const char* faceNames = GP4_ARRAY(const char, 0x0063e85c);
    int32_t hr = -1;
    char path[0x200];
    TextureSlot_0044f5f0 face;

    gp4::cdecl_<0x005db088, int>(path, self->Slots24[index].Name04, faceNames);
    gp4::thiscall_<0x00462b00, void>(&face);
    uint32_t* words = reinterpret_cast<uint32_t*>(&face);
    for (int i = 0; i < 0x13; i++) words[i] = 0;
    face.Name04 = CopyString(path);
    bool loaded = true;
    bool cleanUp = true;
    if (LoadTextureFile(self, &face, width, width, scale, levels, 0, format, 1) >= 0) {
        format = face.ActualFormat14;
        width = face.Width18;
        levels = face.Texture38->GetLevelCount();
        hr = gp4::stdcall_<0x0055fb5b, int32_t>(self->Engine04->Device08, width, levels, usage, format, pool,
                                                &self->Slots24[index].Texture38);
        if (hr == 0) {
            ReadLevelDesc(self, &self->Slots24[index]);
            uint8_t side = 0;
            for (;;) {
                for (uint8_t level = 0; level < levels; level++) {
                    IDirect3DSurface8* source;
                    IDirect3DSurface8* target;
                    if (static_cast<IDirect3DTexture8*>(face.Texture38)->GetSurfaceLevel(level, &source) >= 0) {
                        if (static_cast<IDirect3DCubeTexture8*>(self->Slots24[index].Texture38)
                                ->GetCubeMapSurface(side, level, &target) >= 0) {
                            self->Engine04->Device08->CopyRects(source, nullptr, 0, target, nullptr);
                            target->Release();
                        }
                        source->Release();
                    }
                }
                if (++side >= 6) break;
                gp4::cdecl_<0x005db088, int>(path, self->Slots24[index].Name04, faceNames + side * 8);
                ReleaseSlot(&face);
                face.Name04 = CopyString(path);
                loaded = LoadTextureFile(self, &face, width, width, scale, levels, 0, format, 1) >= 0;
            }
            cleanUp = loaded;
        }
    }
    if (cleanUp) ReleaseSlot(&face);
    gp4::thiscall_<0x005ae990, void>(&face);
    return hr;
}

// Turns one locked mip level of a height map (red channel) into a normal map: x, y, z of the slope in
// red, green, blue and the height in alpha. Deeper levels are flattened.
static __declspec(noinline) void HeightsToNormals(const D3DLOCKED_RECT& locked, uint32_t width, uint32_t height,
                                                  uint32_t level, uint32_t levelCount) {
    const Ext levelF = FromUnsigned(level);
    const Ext lastLevel = FromUnsigned(levelCount - 1);
    const float steepness = narrow_f32(ext_f32(DAT_005f0428) - levelF / lastLevel * ext_f32(DAT_005f0518));
    float lift;
    if (levelCount > 1)
        lift = narrow_f32(ext_f32(DAT_005f0428) / lastLevel * levelF);
    else
        lift = 0.0f;

    const uint32_t* firstRow = static_cast<const uint32_t*>(locked.pBits);
    uint32_t* pixel = static_cast<uint32_t*>(locked.pBits);
    for (uint32_t y = 0; y < height; y++) {
        const uint32_t* row = pixel;
        const Ext yExt = FromUnsigned(y);
        const float yF = narrow_f32(yExt);
        const float yAbove = narrow_f32(yExt - ext_f32(DAT_005f0428));
        for (uint32_t x = 0; x < width; x++) {
            const uint32_t here = *pixel;
            const uint32_t right = (x == width - 1) ? *row : pixel[1];
            const uint32_t below = (y == height - 1) ? firstRow[x] : pixel[static_cast<uint32_t>(locked.Pitch) >> 2];

            const float h = narrow_f32(FromUnsigned((here >> 16) & 0xff) * ext_f32(DAT_005f0514));
            const Ext xExt = FromUnsigned(x);
            const Ext hRight = FromUnsigned((right >> 16) & 0xff) * ext_f32(DAT_005f0514);
            const float xF = narrow_f32(xExt);
            const float hBelow = narrow_f32(FromUnsigned((below >> 16) & 0xff) * ext_f32(DAT_005f0514));

            // a: one texel right, b: one texel up; the normal is a x b.
            const float ax = narrow_f32((xExt + ext_f32(DAT_005f0428)) - xExt);
            const float ay = narrow_f32(hRight - ext_f32(h));
            const float az = narrow_f32(ext_f32(yF) - ext_f32(yF));
            const Ext bx = ext_f32(xF) - xExt;
            const Ext by = ext_f32(hBelow) - ext_f32(h);
            const Ext bz = ext_f32(yAbove) - ext_f32(yF);

            Vec3_0044f5f0 cross;
            cross.x = narrow_f32(ext_f32(ay) * bz - by * ext_f32(az));
            cross.y = narrow_f32(ext_f32(az) * bx - bz * ext_f32(ax));
            cross.z = narrow_f32(by * ext_f32(ax) - ext_f32(ay) * bx);

            Vec3_0044f5f0 normal;
            normal.y = narrow_f32(ext_f32(cross.y) + ext_f32(lift));
            normal.x = narrow_f32(ext_f32(cross.x) * ext_f32(steepness));
            normal.z = narrow_f32(ext_f32(cross.z) * ext_f32(steepness));
            gp4::stdcall_<0x0055bad9, void>(&normal, &normal);

            uint32_t alpha = static_cast<uint32_t>(FloatToInt(ext_f32(h) * ext_f32(DAT_005f0510)));
            uint32_t red = static_cast<uint32_t>(
                FloatToInt(ext_f32(normal.x) * ext_f32(DAT_005f050c) + ext_f32(DAT_005f0508)));
            uint32_t green = static_cast<uint32_t>(
                FloatToInt(ext_f32(normal.y) * ext_f32(DAT_005f050c) + ext_f32(DAT_005f0508)));
            uint32_t blue = static_cast<uint32_t>(
                FloatToInt(ext_f32(normal.z) * ext_f32(DAT_005f050c) + ext_f32(DAT_005f0508)));
            *pixel++ = ((((red - (alpha << 8)) << 8) + green) << 8) + blue;
        }
    }
}

// Converts the loaded A8R8G8B8 bump texture; on any other format or a failed lock the texture is dropped.
static void ConvertBumpMap(TextureManager_0044f5f0* self, int32_t index) {
    D3DSURFACE_DESC desc;
    static_cast<IDirect3DTexture8*>(self->Slots24[index].Texture38)->GetLevelDesc(0, &desc);
    if (desc.Format == kFmtA8R8G8B8) {
        uint32_t levelCount = self->Slots24[index].Texture38->GetLevelCount();
        bool converted = true;
        for (uint32_t level = 0; level < levelCount; level++) {
            D3DLOCKED_RECT locked;
            if (static_cast<IDirect3DTexture8*>(self->Slots24[index].Texture38)->GetLevelDesc(level, &desc) >= 0 &&
                static_cast<IDirect3DTexture8*>(self->Slots24[index].Texture38)
                        ->LockRect(level, &locked, nullptr, 0) >= 0) {
                HeightsToNormals(locked, desc.Width, desc.Height, level, levelCount);
                static_cast<IDirect3DTexture8*>(self->Slots24[index].Texture38)->UnlockRect(level);
            } else {
                converted = false;
            }
        }
        if (converted) return;
    }
    self->Slots24[index].Texture38->Release();
    self->Slots24[index].Texture38 = nullptr;
}

// Creates or rebuilds the Direct3D resource of texture slot `index` from its record: a render target (plain or
// cube, cleared once), an empty texture, a cube map from six files, a sphere map, or a texture from a file
// (height maps become normal maps). The record's format, size and flags are read back at the end.
static uint32_t RebuildSlot(TextureManager_0044f5f0* self, int32_t index) {
    int32_t hr;
    self->Slots24[index].Flag22 = 0;
    self->Slots24[index].IsCompressed20 = 0;
    self->Slots24[index].HasAlpha21 = 0;

    TextureSlot_0044f5f0* slot = &self->Slots24[index];
    uint32_t format = slot->Format0c;
    const uint32_t usage = slot->Usage24;
    const uint32_t depthFormat = slot->DepthFormat10;
    bool followScreen = format == 0xfffffffeu;
    if ((slot->Flags28 & kRenderTarget) != 0 && self->UseBackBufferFormat20 != 0) followScreen = true;
    if (followScreen) {
        format = kFmtX8R8G8B8;
        IDirect3DSurface8* backBuffer;
        if (self->Engine04->Device08->GetBackBuffer(0, 0, &backBuffer) >= 0) {
            D3DSURFACE_DESC desc;
            backBuffer->GetDesc(&desc);
            format = desc.Format;
            backBuffer->Release();
        }
    }

    slot = &self->Slots24[index];
    if ((slot->Flags28 & kBumpMap) != 0) format = kFmtA8R8G8B8;
    uint32_t pool = kPoolManaged;
    if ((slot->Flags28 & kRenderTarget) != 0) {
        if (slot->Levels08 > 1)
            DebugPrint(GP4_ARRAY(const char, 0x0063ea20));
        else
            pool = kPoolDefault;
    }

    slot = &self->Slots24[index];
    float scale = 1.0f;
    if ((slot->Flags28 & 8) != 0)
        scale = 0.5f;
    else if ((slot->Flags28 & 0x10) != 0)
        scale = 0.25f;
    else if ((slot->Flags28 & 0x20) != 0)
        scale = 0.125f;
    uint32_t width = 0xffffffffu;
    uint32_t height = 0xffffffffu;
    const uint32_t wantedWidth = slot->WantedWidth2c;
    const uint32_t wantedHeight = slot->WantedHeight30;
    if (wantedWidth != 0 && wantedHeight != 0) {
        scale = 1.0f;
        width = static_cast<uint32_t>(FloatToInt(FromUnsigned(wantedWidth)));
        height = static_cast<uint32_t>(FloatToInt(FromUnsigned(wantedHeight)));
    }
    const uint32_t levels = slot->Levels08;
    slot->RenderTo44 = nullptr;
    self->Slots24[index].Surface40 = nullptr;
    self->Slots24[index].DepthIndex48 = -1;

    slot = &self->Slots24[index];
    if (slot->Name04 == nullptr) {
        if ((slot->Flags28 & kRenderTarget) != 0) {
            if ((slot->Flags28 & kCubeMap) != 0)
                hr = CreateCubeTarget(self, index, width, levels, format, pool, depthFormat, followScreen);
            else
                hr = CreateSurfaceTarget(self, index, width, height, levels, format, pool, depthFormat, followScreen);
            slot = &self->Slots24[index];
            if (slot->Texture38 != nullptr && slot->Surface40 != nullptr) {
                gp4::thiscall_<0x0044c970, void>(self->Engine04);
                if (gp4::thiscall_<0x0044b400, uint8_t>(self->Engine04, index, 0, 1, 0, 1.0f, 0, 0) != 0)
                    gp4::thiscall_<0x0044c4c0, void>(self->Engine04, 1);
                gp4::thiscall_<0x0044c980, void>(self->Engine04);
            }
        } else if ((slot->Flags28 & kCubeMap) != 0) {
            hr = gp4::stdcall_<0x0055fb5b, int32_t>(self->Engine04->Device08, width, levels, usage, format, pool,
                                                    &slot->Texture38);
        } else {
            hr = gp4::cdecl_<0x00464b20, int32_t>(self->Engine04->Device08, width, height, levels, usage, format,
                                                  pool, &slot->Texture38);
        }
    } else if ((slot->Flags28 & kCubeMap) != 0) {
        hr = LoadCubeFaces(self, index, width, levels, scale, usage, format, pool);
    } else if (gp4::cdecl_<0x005db400, int>(slot->Name04, GP4_ARRAY(const char, 0x0063e910)) != 0) {
        slot = &self->Slots24[index];
        const uint32_t wantedFormat = slot->Format0c;
        gp4::thiscall_<0x00463500, void>(slot, self->Engine04);
        slot = &self->Slots24[index];
        if (slot->Texture38 != nullptr) {
            ReadLevelDesc(self, slot);
            if (wantedFormat != 0 && wantedFormat != self->Slots24[index].ActualFormat14)
                gp4::thiscall_<0x00451970, void>(self, index, wantedFormat);
        }
        return ReadLevelDesc(self, &self->Slots24[index]);
    } else {
        const uint32_t savedFilter = self->Filter8f8;
        slot = &self->Slots24[index];
        if ((slot->Flags28 & kBumpMap) != 0) self->Filter8f8 = 2;
        hr = LoadTextureFile(self, slot, width, height, scale, levels, usage, format, pool);
        self->Filter8f8 = savedFilter;
        slot = &self->Slots24[index];
        if ((slot->Flags28 & kBumpMap) != 0 && slot->Texture38 != nullptr) ConvertBumpMap(self, index);
    }

    if (hr < 0) {
        gp4::cdecl_<0x0046c270, void>(GP4_ARRAY(const char, 0x0063e8f0),
                                      gp4::stdcall_<0x0046b070, int>(self->Slots24[index].Name04), hr);
        slot = &self->Slots24[index];
        if (slot->Texture38 != nullptr) slot->Texture38->Release();
        self->Slots24[index].Texture38 = nullptr;
    }
    return ReadLevelDesc(self, &self->Slots24[index]);
}

// The spec gives each slot of the table one kind of record (0: surface target, 1: cube target, 2: empty texture,
// 3: cube from files, 4: file, 5: sphere map, 6: height map, 7: mixed).
// FUNCTION: GP4 0x0044f5f0
void __cdecl CreateOrRebuildTextureSlotResource(gp4::Regs* r, int32_t arg0) {
    r->edx = RebuildSlot(reinterpret_cast<TextureManager_0044f5f0*>(r->ecx), arg0);
}
GP4_IMPL(0x0044f5f0, CreateOrRebuildTextureSlotResource,
         "regs(ecx:ptr[0x900]:{0x1c:u8{=0,1}, 0x1d:u8{=0,1}, 0x1e:u8{=0,1,8}, 0x1f:u8{=0,1}, 0x20:u8{=0,1}, 0x8f8:u32{=1,2,3}, "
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
         "0x24b8:u8{=0,1}, 0x24b9:u8{=1,1,0}, 0x24ba:u8{=0,1}, 0x24bc:u32{=0,1}, 0x24c0:u32{=0}}, "
         "0x24:ptr[0x260]:{0*8/0x4c:u32{=1}, 4*8/0x4c:u32{=0}, 8*8/0x4c:u8{=0,1,1,2}, 0xc*8/0x4c:u32{=0,0x15,0x16}, 0xc*3/0x4c:u32{=0xfffffffe,0x15,0x16,0x7e,0x31545844,0}, 0x1d4:u32{=0xfffffffe,0x15}, 0x220:u32{=0xfffffffe,0x15,0x17}, 0x10*8/0x4c:u32{=0x4b,0x50}, 0x14*8/0x4c:u32, 0x18*8/0x4c:u32, 0x1c*8/0x4c:u32, 0x20*8/0x4c:u8, 0x21*8/0x4c:u8, 0x22*8/0x4c:u8, "
         "0x24*8/0x4c:u32{=0}, 0x2c*8/0x4c:u32{=0,16,32}, 0x30*8/0x4c:u32{=0,16,32}, 0xbc:u32{=0,0x200,1}, 0x34*8/0x4c:u8{=0xff,0,1,2}, 0x38*8/0x4c:u32{=0}, 0x44*8/0x4c:u32, 0x48*8/0x4c:u32, "
         "0x28:u32{=0x40,0x80,0xc0,0x440,0x48}, 0x74:u32{=0x140,0x180,0x1c0,0x540,0x150}, 0xc0:u32{=0,0x100,8,0x110,0x420}, "
         "0xe8:ptr[0x10]:{0:u32{=0x41}}, 0x10c:u32{=0x100,0x108,0x110,0x120}, "
         "0x134:ptr[0x10]:{0:u32{=0x41}}, 0x158:u32{=0,8,0x10,0x20}, "
         "0x180:ptr[0x10]:{0:u32{=0x00732542}}, 0x188:u32{=0,0x15,0x16}, 0x1a4:u32{=0}, 0x1b4:nptr[16]:com=IDirect3DTexture8, "
         "0x1cc:ptr[0x10]:{0:u32{=0x41}}, 0x1f0:u32{=0x400,0x408,0x410}, "
         "0x23c:u32{=0,0x40,0x440,0x140,0x100}}}, "
         "arg0:i32[0..7]) -> (edx); pop=4; globals=layout=d3ddev_00b2e808; "
         "gfields={0x00a05c28:u32{=1}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}, 0x00a03a1c:u32{=1}, 0x00a05c3c:u32{=0}, "
         "0x00a03a20:ptr[0x400]:{0:u32{=0x41}, 0x80:u32{=0}, 0x84:u32{=0x52}}, "
         "0x00a03a18:ptr[0x40]:{0:ptr[0x400]:{0*256/4:u32, 0*6/0x56:u32{=0}, 4*6/0x56:u16{=0}, 6*6/0x56:u8{=2}, 7*6/0x56:u8{=0}, 8*6/0x56:u32{=0}, 0xc*6/0x56:u32{=0}, 0x10*6/0x56:u16{=4}, 0x12*6/0x56:u16{=4}, 0x14*6/0x56:u8{=32}, 0x15*6/0x56:u8{=8}}, "
         "4:u32{=0x380}, 0xc:u32{=0x108}, 0x10:u32{=0xffffffff}, 0x18:u32{=0x1000}}}; "
         "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode+IDirect3DDevice8::GetCreationParameters+IDirect3DDevice8::GetDirect3D+"
         "IDirect3DDevice8::CreateTexture+IDirect3DTexture8::GetSurfaceLevel+IDirect3DCubeTexture8::GetCubeMapSurface+"
         "IDirect3DSurface8::GetDesc+IDirect3DSurface8::LockRect+IDirect3DTexture8::GetLevelDesc+IDirect3DCubeTexture8::GetLevelDesc; maxinsn=64000000; wall=3600")
