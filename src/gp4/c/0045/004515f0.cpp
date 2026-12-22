#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct TCM_Record;

struct TCM_Manager {
    uint8_t Unknown00[0x24];
    TCM_Record* Records;
};

struct TCM_Record {
    uint8_t Unknown00[0x28];
    uint32_t Flags;
    uint8_t Unknown2c[0x0c];
    IDirect3DBaseTexture8* Texture;
    uint8_t Unknown3c[0x10];
};
#pragma pack(pop)

static_assert(sizeof(TCM_Record) == 0x4c, "TCM_Record stride");

typedef int32_t (__stdcall* OutputDebugStringA_i32)(const char*);
#define TCM_OutputDebugStringA GP4_IAT(OutputDebugStringA_i32, 0x005f0290)
#define TCM_WarningText GP4_ARRAY(const char, 0x0063eb00)
#define TCM_ErrorText GP4_ARRAY(const char, 0x0063eb60)

// Runs the CRT float-to-int routine 0x005daabc on an extended value kept on the x87 stack.
static inline int32_t TCM_FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs r = {};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, value);
    gp4::call_regs(0x005daabc, r);
    return static_cast<int32_t>(r.eax);
}

// The conversion is a pure function of the channel value and its scale; memoize the clamped
// result per channel for one invocation. Channels are below 0x100, or (R5G6B5 green/blue) have
// their two low bits clear and stay below 0x800, so 0x100 + (v >> 2) is a unique slot.
enum { TCM_CacheSlots = 0x100 + (0x800 >> 2) };

static inline uint32_t TCM_ScaleChannel(uint32_t channel, float scale, uint16_t* cache) {
    using namespace gp4::x87;
    const uint32_t slot = channel < 0x100 ? channel : 0x100 + (channel >> 2);
    uint16_t entry = cache[slot];
    if (entry == 0) {
        const int32_t converted = TCM_FloatToInt(ext_i64(static_cast<int64_t>(channel)) * ext_f32(scale));
        const uint32_t clamped = static_cast<uint32_t>(converted) <= 0xff ? static_cast<uint32_t>(converted) : 0xff;
        entry = static_cast<uint16_t>(0x100 | clamped);
        cache[slot] = entry;
    }
    return entry & 0xff;
}

// FUNCTION: GP4 0x004515f0
int32_t __fastcall CGP4Manager__TextureColourModulate(TCM_Manager* self, void* /*edx*/, int32_t textureIndex,
                                                       float alphaScale, float redScale, float greenScale, float blueScale) {
    if (textureIndex == -1) {
        return TCM_OutputDebugStringA(TCM_ErrorText);
    }

    uint16_t cache[4][TCM_CacheSlots];
    for (uint32_t i = 0; i < 4 * TCM_CacheSlots; ++i) {
        (&cache[0][0])[i] = 0;
    }

    TCM_Record* record = self->Records + textureIndex;
    IDirect3DBaseTexture8* texture = record->Texture;
    const bool cube = (record->Flags & 0x100) != 0;
    const uint32_t faceCount = cube ? 6 : 1;
    const uint32_t levelCount = texture->GetLevelCount();

    for (uint32_t faceRemaining = faceCount, face = faceCount - 1; faceRemaining != 0; --faceRemaining, --face) {
        for (uint32_t level = 0; level < levelCount; ++level) {
            IDirect3DSurface8* surface = nullptr;
            HRESULT_ hr;
            TCM_Record* current = self->Records + textureIndex;
            if ((current->Flags & 0x100) != 0) {
                hr = static_cast<IDirect3DCubeTexture8*>(current->Texture)->GetCubeMapSurface(face, level, &surface);
            } else {
                hr = static_cast<IDirect3DTexture8*>(current->Texture)->GetSurfaceLevel(level, &surface);
            }
            if (hr < 0) {
                continue;
            }

            D3DSURFACE_DESC desc;
            hr = surface->GetDesc(&desc);
            if (hr >= 0) {
                if (desc.Format == 0x31545844 || desc.Format == 0x32545844 || desc.Format == 0x33545844 ||
                    desc.Format == 0x34545844 || desc.Format == 0x35545844) {
                    TCM_OutputDebugStringA(TCM_WarningText);
                } else {
                    D3DLOCKED_RECT locked;
                    hr = surface->LockRect(&locked, nullptr, 0);
                    if (hr >= 0) {
                        const uint32_t bytesPerPixel = (desc.Format == 0x16 || desc.Format == 0x15) ? 4 : (desc.Format == 0x17 ? 2 : 1);
                        // Channel values carry over from pixel to pixel (formats without a decoder rescale them again).
                        uint32_t alpha = 0x80;
                        uint32_t red = 0;
                        uint32_t green = 0;
                        uint32_t blue = 0;
                        for (uint32_t row = 0; row < desc.Height; ++row) {
                            uint8_t* pixel = static_cast<uint8_t*>(locked.pBits) + locked.Pitch * row;
                            for (uint32_t column = 0; column < desc.Width; ++column) {
                                if (bytesPerPixel == 4) {
                                    const uint32_t argb = *reinterpret_cast<uint32_t*>(pixel);
                                    alpha = argb >> 0x18;
                                    red = (argb >> 0x10) & 0xff;
                                    green = (argb >> 8) & 0xff;
                                    blue = argb & 0xff;
                                } else if (desc.Format == 0x17) {
                                    const uint32_t rgb = *reinterpret_cast<uint16_t*>(pixel);
                                    alpha = 0xff;
                                    red = (rgb >> 8) & 0xfffff8;
                                    green = (rgb >> 3) & 0x3fc;
                                    blue = (rgb & 0xff) << 3;
                                }

                                alpha = TCM_ScaleChannel(alpha, alphaScale, cache[0]);
                                red = TCM_ScaleChannel(red, redScale, cache[1]);
                                green = TCM_ScaleChannel(green, greenScale, cache[2]);
                                blue = TCM_ScaleChannel(blue, blueScale, cache[3]);

                                if (bytesPerPixel == 4) {
                                    *reinterpret_cast<uint32_t*>(pixel) =
                                        (((alpha << 8) | red) << 8 | green) << 8 | blue;
                                } else if (desc.Format == 0x17) {
                                    const uint32_t packed = ((((red & 0xfff8) << 5) | (green & 0xfffc)) << 3) | (blue >> 3);
                                    *reinterpret_cast<uint16_t*>(pixel) = static_cast<uint16_t>(packed);
                                }
                                pixel += bytesPerPixel;
                            }
                        }
                        surface->UnlockRect();
                    }
                }
            }
            surface->Release();
        }
    }
    return 0;
}
GP4_IMPL(0x004515f0, CGP4Manager__TextureColourModulate,
    "thiscall(ptr[0x28]:{0x24:ptr[0x260]:{0x28*8/0x4c:u32{=0},0x38*8/0x4c:ptr[0x10]:com=IDirect3DTexture8,0x74:u32{=0x100},0x84:ptr[0x10]:com=IDirect3DCubeTexture8}}, i32{=0xffffffff,0,1,2,3,4,5,6,7}, f32, f32, f32, f32) -> i32; maxinsn=20000000; wall=600")
