#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* memory);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
// One picture of a JAM sheet: where it lies in the 256-pixel-wide sheet and which texture it fills.
struct JamPicture {
    int32_t Offset;         // +0x00, twice the pixel index in the sheet
    uint16_t Width;         // +0x04
    uint16_t Height;        // +0x06
    uint8_t Unknown08[0x0a];
    uint16_t TextureId;     // +0x12
    uint8_t Flags;          // +0x14, bit 3 = needs alpha
    uint8_t Unknown15[0x0b];
};
struct JamFile {
    uint16_t PictureCount;  // +0x00
    uint16_t Unknown02;
    JamPicture Pictures[1]; // +0x04, the R5G6B5 sheet follows the last one
};
#pragma pack(pop)

#define g_JamName GP4_GLOBAL(const char*, 0x00a69878)
#define g_Device GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define g_BackBuffer GP4_GLOBAL(IDirect3DSurface8*, 0x00a6e204)
#define g_TextureId GP4_GLOBAL(int32_t, 0x00a7097c)
#define g_LowResTextures GP4_GLOBAL(int32_t, 0x00a709ac)
#define g_TexturesArePow2 GP4_GLOBAL(uint8_t, 0x00a70a00)
#define g_Display565 GP4_GLOBAL(uint8_t, 0x0065f065)

static const uint16_t kTransparent = 0x7ff;   // the sheet's key colour
static const uint32_t kFormatA8R8G8B8 = 0x15;
static const uint32_t kFormatR5G6B5 = 0x17;
static const uint32_t kFormatX1R5G5B5 = 0x18;
static const uint32_t kFormatA1R5G5B5 = 0x19;

static inline int NameContains(const char* name, const char* part) {
    return gp4::cdecl_<0x005db400, int>(name, part);
}

// Averages four sheet pixels into one 16-bit display pixel. The second sample repeats the first one and
// the other two come from the end of the row (+0xfe, +0xff), as in the original.
static inline uint16_t ShrinkPixel(const uint16_t* source) {
    uint32_t d = source[0xff];
    uint32_t c = source[0xfe];
    uint32_t a = source[0];
    uint32_t b = a;
    if (a == kTransparent || b == kTransparent || c == kTransparent || d == kTransparent) {
        if (g_Display565 != 0) {
            return static_cast<uint16_t>(a);
        }
        if (a == kTransparent) {
            return 0x3ff;
        }
        b = a;
        c = a;
        d = a;
    }
    const uint32_t red = ((a >> 11) + (d >> 11) + (c >> 11) + (b >> 11)) >> 2;
    const uint32_t green = (((a >> 5) & 0x3f) + ((d >> 5) & 0x3f) + ((c >> 5) & 0x3f) + ((b >> 5) & 0x3f)) >> 2;
    const uint32_t blue = ((a & 0x1f) + (d & 0x1f) + (c & 0x1f) + (b & 0x1f)) >> 2;
    if (g_Display565 != 0) {
        return static_cast<uint16_t>((((red << 6) + green) << 5) + blue);
    }
    return static_cast<uint16_t>((((red << 6) + (green & 0xfffe)) << 4) + blue);
}

// Loads the JAM picture sheet named by [0x00a69878] into Direct3D textures, one per picture, stored in the
// table 0x00a6c600 under the picture's texture id (the wheel-blur sheets whblur0/1 and whbridg0/1 always give
// four, from fixed ids). Also stores the texture's u/v scales and its alpha flag. Returns 1 when the name is in
// one of the two name tables, 0 when the caller has nothing more to do and -1 on an error.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004a8520
int __cdecl D3D_LoadHiColourJam() {
    bool allowSmall = true;
    gp4::cdecl_<0x004ac170, void>();

    const char* name = g_JamName;
    for (int16_t i = 0; i < 13; i++) {
        if (NameContains(name, GP4_ARRAY(const char*, 0x0064ad08)[i]) != 0) {
            return 1;
        }
    }
    if (NameContains(name, GP4_ARRAY(const char, 0x0064af84)) != 0) {   // "gamejams"
        return 0;
    }

    JamFile* jam = gp4::cdecl_<0x004a9960, JamFile*>(name);
    if (jam == nullptr) {
        char message[0xc0];
        gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x0064af5c), name);
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(message);
        return -1;
    }

    if (NameContains(name, GP4_ARRAY(const char, 0x0064af54)) != 0 ||   // "steer"
        NameContains(name, GP4_ARRAY(const char, 0x0064af48)) != 0) {   // "liveries"
        allowSmall = false;
    }
    if (NameContains(name, GP4_ARRAY(const char, 0x0064af40)) != 0) {   // "arm64"
        allowSmall = false;
        jam->Pictures[0].Height = 0x20;
        gp4::stdcall_<0x0051c214, void>(jam);
        jam->Pictures[0].Height = 0xba;
    } else {
        gp4::stdcall_<0x0051c214, void>(jam);
    }

    int pictureCount = jam->PictureCount;
    const JamPicture* picture = jam->Pictures;
    const uint16_t* sheet = reinterpret_cast<const uint16_t*>(jam->Pictures + pictureCount);

    D3DSURFACE_DESC display;
    g_BackBuffer->GetDesc(&display);
    uint32_t format = display.Format;
    D3DCAPS8 caps;
    if (g_Device->GetDeviceCaps(&caps) < 0) {
        return -1;
    }

    bool wheelBlur = false;
    int32_t id = g_TextureId;
    if (NameContains(name, GP4_ARRAY(const char, 0x0064af3c)) != 0) {          // "whb"
        allowSmall = false;
        int32_t firstId = 0;
        if (NameContains(name, GP4_ARRAY(const char, 0x0064af34)) != 0) {      // "whblur1"
            firstId = 0x6d1;
        } else if (NameContains(name, GP4_ARRAY(const char, 0x0064af2c)) != 0) {  // "whblur0"
            firstId = 0x6cd;
        } else if (NameContains(name, GP4_ARRAY(const char, 0x0064af20)) != 0) {  // "whbridg1"
            firstId = 0x6d9;
        } else if (NameContains(name, GP4_ARRAY(const char, 0x0064af14)) != 0) {  // "whbridg0"
            firstId = 0x6d5;
        }
        if (firstId != 0) {
            wheelBlur = true;
            pictureCount = 4;
            id = firstId;
            g_TextureId = id;
        }
    }

    for (int i = 0; i < pictureCount; i++) {
        int32_t offset = picture->Offset;
        const uint32_t width = picture->Width;
        uint32_t height = picture->Height;
        if (!wheelBlur) {
            id = picture->TextureId;
            g_TextureId = id;
        }
        if ((id >= 0x2eb && id < 0x2fa) || (id >= 0x2fd && id < 0x300)) {
            GP4_ARRAY(uint32_t, 0x00a6c600)[id] = 0xffffffff;
            picture++;
            continue;
        }

        if (wheelBlur) {
            // Two columns of two pictures; the second pair starts 0x80 pixels further right.
            height = 0xee;
            offset = (i & 1) * 0x1dc00 + (i > 1 ? 0x101 : 0);
        }
        if ((picture->Flags & 8) != 0) {
            GP4_ARRAY(uint8_t, 0x00a70278)[id] = 0xff;
            format = kFormatA1R5G5B5;          // stays set for the pictures that follow
        } else {
            GP4_ARRAY(uint8_t, 0x00a70278)[id] = 0;
        }
        if (id >= 0x3e8 && id <= 0x3f7) {
            allowSmall = false;
            format = display.Format;
        }

        int32_t textureWidth = width;
        int32_t textureHeight = height;
        if ((caps.TextureCaps & 2) != 0) {     // D3DPTEXTURECAPS_POW2
            g_TexturesArePow2 = 1;
            textureWidth = 1;
            while (static_cast<int32_t>(width) > textureWidth) {
                textureWidth += textureWidth;
            }
            textureHeight = 1;
            while (static_cast<int32_t>(height) > textureHeight) {
                textureHeight += textureHeight;
            }
        }
        if ((caps.TextureCaps & 0x20) != 0) {  // D3DPTEXTURECAPS_SQUAREONLY
            if (textureWidth > textureHeight) {
                textureHeight = textureWidth;
            } else {
                textureWidth = textureHeight;
            }
        }
        const float one = GP4_GLOBAL(float, 0x005f0428);
        GP4_ARRAY(float, 0x00a67938)[id] =
            gp4::x87::narrow_f32(gp4::x87::ext_f32(one) / gp4::x87::ext_i32(textureWidth << 14));
        GP4_ARRAY(float, 0x00a6e238)[id] =
            gp4::x87::narrow_f32(gp4::x87::ext_f32(one) / gp4::x87::ext_i32(textureHeight << 14));

        if ((textureWidth & 1) != 0 || (offset & 1) != 0) {
            allowSmall = false;
        } else if (allowSmall && g_LowResTextures != 0) {
            textureHeight >>= 1;
            textureWidth >>= 1;
        }

        IDirect3DTexture8* texture;
        if (gp4::stdcall_<0x0055faf5, int>(g_Device, textureWidth, textureHeight, 1, 0, format, 1, &texture) < 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064aee4));
            return 0;
        }
        D3DLOCKED_RECT locked;
        texture->LockRect(0, &locked, nullptr, 0);

        const uint16_t* sourceRow = sheet + offset / 2;
        if (allowSmall && g_LowResTextures != 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064af04));   // "Small Surface"
            uint16_t* targetRow = static_cast<uint16_t*>(locked.pBits);
            for (uint32_t y = height >> 1; y != 0; y--) {
                const uint16_t* source = sourceRow;
                uint16_t* target = targetRow;
                for (uint32_t x = width >> 1; x != 0; x--) {
                    *target++ = ShrinkPixel(source);
                    source += 2;
                }
                sourceRow += 0x200;
                targetRow += locked.Pitch / 2;
            }
        } else if (format == kFormatX1R5G5B5 || format == kFormatR5G6B5) {
            uint16_t* targetRow = static_cast<uint16_t*>(locked.pBits);
            for (uint32_t y = height; y != 0; y--) {
                const uint16_t* source = sourceRow;
                uint16_t* target = targetRow;
                for (uint32_t x = width; x != 0; x--) {
                    const uint32_t pixel = *source++;
                    if (g_Display565 != 0) {
                        *target = static_cast<uint16_t>(pixel);
                    } else if (pixel == kTransparent) {
                        *target = 0;
                    } else {
                        const uint32_t half = pixel >> 1;
                        *target = static_cast<uint16_t>((pixel & 0x1f) + (half & 0x3e0) + (half & 0x7c00));
                    }
                    target++;
                }
                sourceRow += 0x100;
                targetRow += locked.Pitch / 2;
            }
        } else if (format == kFormatA8R8G8B8) {
            uint32_t* targetRow = static_cast<uint32_t*>(locked.pBits);
            for (uint32_t y = height; y != 0; y--) {
                const uint16_t* source = sourceRow;
                uint32_t* target = targetRow;
                for (uint32_t x = width; x != 0; x--) {
                    const uint32_t pixel = *source++;
                    if (pixel == kTransparent) {
                        *target = 0;
                    } else {
                        *target = 0xff000000u | ((pixel & 0x1f) << 19) | (((pixel >> 5) & 0x3f) << 10) |
                                  ((pixel >> 11) << 3);
                    }
                    target++;
                }
                sourceRow += 0x100;
                targetRow += locked.Pitch / 4;
            }
        } else {
            uint16_t* targetRow = static_cast<uint16_t*>(locked.pBits);
            for (uint32_t y = height; y != 0; y--) {
                const uint16_t* source = sourceRow;
                uint16_t* target = targetRow;
                for (uint32_t x = width; x != 0; x--) {
                    const uint32_t pixel = *source++;
                    if (pixel == kTransparent) {
                        *target = 0;
                    } else {
                        *target = static_cast<uint16_t>(0x8000 | ((pixel >> 11) << 10) | (((pixel >> 6) & 0x1f) << 5) |
                                                        (pixel & 0x1f));
                    }
                    target++;
                }
                sourceRow += 0x100;
                targetRow += locked.Pitch / 2;
            }
        }
        texture->UnlockRect(0);

        id = g_TextureId;
        GP4_ARRAY(IDirect3DTexture8*, 0x00a6c600)[id] = texture;
        if (wheelBlur) {
            id++;
            g_TextureId = id;
        } else {
            picture++;
        }
    }

    g_TextureId = -1;
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, jam);
    for (int16_t i = 0; i < 2; i++) {
        if (NameContains(name, GP4_ARRAY(const char*, 0x0064ad3c)[i]) != 0) {
            return 1;
        }
    }
    return 0;
}
// The name is "gp3jams" or "gamejips" (or a mix that finds no file), then "\whb", "\arm", "\ste", "\liv",
// "\vc_" or "\car", then a tail such as "lur1", "ridg", "64.j", "erie", at times followed by "vc_ferra" or "liveries".
GP4_IMPL(0x004a8520, D3D_LoadHiColourJam,
    "cdecl() -> i32; gfields={"
    "0x00a69878:ptr[0x40]:{0:u32{=0x6a337067,0x6a337067,0x6a337067,0x656d6167}, "
    "4:u32{=0x5c736d61,0x5c736d61,0x5c736d61,0x7370696a,0x736d616a}, "
    "8:u32{=0x6268775c,0x6268775c,0x6d72615c,0x6574735c,0x76696c5c,0x5f63765c,0x7261635c,0x7261635c,0x7261635c}, "
    "0xc:u32{=0x3072756c,0x3172756c,0x67646972,0x67646972,0x6a2e3436,0x6a2e7265,0x65697265,0x72726566}, "
    "0x10:u32{=0x616a2e30,0x616a2e31,0x616a2e73,0x616a2e61}, 0x14:u32{=0x6d,0x6d,0x6d,0x6d,0x6d,0x6d,0x6d,0x6d,0x665f6376,0x6576696c}, 0x18:u32{=0x61727265,0x73656972}}, "
    "0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x00a6e204:ptr[16]:com=IDirect3DSurface8{fmt=21|22|23|24|25}, "
    "0x00a709ac:u32{=0,1}, 0x0065f065:u8{=0,1}, 0x008339ae:u8{=0,1,2}, 0x00a7097c:u32{=0xffffffff,5}, "
    "0x00a05c28:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}}; "
    "comfail=off:IDirect3DTexture8::LockRect+IDirect3D8::CheckDeviceFormat; maxinsn=20000000; wall=1500; "
    "files={*!:buf[0x3d000]:{*bytes, 0:u16{=0,1,2,3,4,6}, "
    "0x100*4096/2:u16{0x7ff,0xffff,0xf81f}, 0x2100*4096/2:u16{0x7ff,0x7e0,0x1234}, "
    "4*6/0x20:u32{=0,2,0x100,0x203,0x1fc,0x8010,0x20000}, 8*6/0x20:u16{=0,1,2,7,16,32,34,64,100}, "
    "0xa*6/0x20:u16{=0,1,2,5,16,32,33,64,130}, "
    "0x16*6/0x20:u16{=0,1,0x2ea,0x2eb,0x2f9,0x2fa,0x2fc,0x2fd,0x2ff,0x300,0x3e7,0x3e8,0x3f7,0x3f8,0x6cd,0x700}, "
    "0x18*6/0x20:u8{=0,0,0xf7,8,0xff}}}")
