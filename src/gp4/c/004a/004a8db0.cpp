#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>

typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
// One picture of a JAM sheet: where it lies in the 256-pixel-wide sheet and which texture it fills.
struct JamPicture {
    int32_t Offset;         // +0x00, row * 256 + column
    uint16_t Width;         // +0x04
    uint16_t Height;        // +0x06
    uint8_t Unknown08[0x0a];
    int16_t TextureId;      // +0x12
    uint8_t Flags;          // +0x14, bit 3 = needs alpha
    uint8_t Unknown15[0x0b];
};
struct JamFile {
    int16_t PictureCount;   // +0x00
    uint16_t Unknown02;
    JamPicture Pictures[1]; // +0x04
};
#pragma pack(pop)

#define g_JamName GP4_GLOBAL(const char*, 0x00a69878)
#define g_Jam GP4_GLOBAL(JamFile*, 0x00a6987c)
#define g_Device GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define g_BackBuffer GP4_GLOBAL(IDirect3DSurface8*, 0x00a6e204)
#define g_IsArmSheet GP4_GLOBAL(uint8_t, 0x00a64c14)
#define g_TextureId GP4_GLOBAL(int32_t, 0x00a7097c)
#define g_LowResTextures GP4_GLOBAL(int32_t, 0x00a709ac)
#define g_TexturesArePow2 GP4_GLOBAL(uint8_t, 0x00a70a00)

static const uint32_t kFormatA8R8G8B8 = 0x15;

static inline bool NameContains(const char* name, const char* part) {
    return gp4::cdecl_<0x005db400, const char*>(name, part) != nullptr;
}

static inline void DebugPrint(const char* text) {
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
}

static inline int32_t RoundUpToPow2(int32_t size) {
    int32_t rounded = 1;
    while (size > rounded) {
        rounded += rounded;
    }
    return rounded;
}

// Copies the rectangle of the source texture's top level to the origin of the target's.
static inline int CopyTextureRect(IDirect3DTexture8* source, const RECT_* rect, IDirect3DTexture8* target) {
    const POINT_ origin = {0, 0};
    IDirect3DSurface8* sourceSurface;
    IDirect3DSurface8* targetSurface;
    source->GetSurfaceLevel(0, &sourceSurface);
    target->GetSurfaceLevel(0, &targetSurface);
    const int result = g_Device->CopyRects(sourceSurface, rect, 1, targetSurface, &origin);
    if (result < 0) {
        DebugPrint(GP4_ARRAY(const char, 0x0064aff0));   // "D3D_TextureToTextureBlt() Failed to blt surface"
    }
    sourceSurface->Release();
    targetSurface->Release();
    return result;
}

// Cuts the replacement bitmap of the JAM sheet [0x00a6987c], named by [0x00a69878], into one Direct3D texture
// per picture, stored in the table 0x00a6c600 under the picture's texture id (the wheel-blur sheets whblur0/1
// and whbridg0/1 always give four, from fixed ids). Also stores the texture's u/v scales and its alpha flag.
// Returns 0 when done or when a texture cannot be created, 1 when there is no bitmap and -1 on other errors
// or at a picture whose id is not for this loader (the source texture is then not released).
// FUNCTION: GP4 0x004a8db0
int __cdecl D3D_LoadTexture_Jam() {
    bool wheelBlur = false;
    bool allowSmall = true;
    gp4::cdecl_<0x004ac170, void>();

    JamFile* jam = g_Jam;
    const char* name = g_JamName;
    gp4::stdcall_<0x0051c214, void>(jam);
    int16_t pictureCount = jam->PictureCount;
    const JamPicture* picture = jam->Pictures;
    if (NameContains(name, GP4_ARRAY(const char, 0x0064af40))) {   // "arm64"
        g_IsArmSheet = 1;
        allowSmall = false;
    }

    const char* path = gp4::cdecl_<0x004a9b90, const char*>(name);
    if (path == nullptr) {
        char message[0xc8];
        gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x0064b058), name);   // "... didn't find %s"
        DebugPrint(message);
        return 1;
    }

    D3DSURFACE_DESC display;
    g_BackBuffer->GetDesc(&display);
    uint32_t format = display.Format;
    IDirect3DTexture8* sheet;
    if (gp4::cdecl_<0x0050a2f0, int>(g_Device, path, &sheet, format) < 0) {
        DebugPrint(GP4_ARRAY(const char, 0x0064b024));   // "... FAILED TO LOAD SourceTex TEXTURE"
        return -1;
    }
    if (sheet == nullptr) {
        return -1;
    }
    D3DSURFACE_DESC sheetDesc;
    sheet->GetLevelDesc(0, &sheetDesc);
    D3DCAPS8 caps;
    if (g_Device->GetDeviceCaps(&caps) < 0) {
        return -1;
    }

    if (NameContains(path, GP4_ARRAY(const char, 0x0064af3c))) {          // "whb"
        int32_t firstId = 0;
        if (NameContains(path, GP4_ARRAY(const char, 0x0064af34))) {      // "whblur1"
            firstId = 0x6d1;
        } else if (NameContains(path, GP4_ARRAY(const char, 0x0064af2c))) {  // "whblur0"
            firstId = 0x6cd;
        } else if (NameContains(path, GP4_ARRAY(const char, 0x0064af20))) {  // "whbridg1"
            firstId = 0x6d9;
        } else if (NameContains(path, GP4_ARRAY(const char, 0x0064af14))) {  // "whbridg0"
            firstId = 0x6d5;
        }
        if (firstId != 0) {
            g_TextureId = firstId;
            wheelBlur = true;
            pictureCount = 4;
        }
        allowSmall = false;
    }

    int32_t id = g_TextureId;
    for (int16_t i = 0; i < pictureCount; i++) {
        int32_t top = picture->Offset / 256;
        int32_t left = picture->Offset & 0xff;
        const int32_t width = picture->Width;
        int32_t height = picture->Height;
        if (!wheelBlur) {
            id = picture->TextureId;
            g_TextureId = id;
        }
        if ((id >= 0x500 && id < 0x6c0) || (id >= 0x100 && id <= 0x120)) {
            return -1;
        }
        if (id >= 0x458 && id <= 0x45d) {
            height = 0x100;
        }
        if ((id >= 0x2eb && id < 0x2fa) || (id >= 0x2fd && id < 0x300)) {
            picture++;
            GP4_ARRAY(uint32_t, 0x00a6c600)[id] = 0xffffffff;
            continue;
        }

        if (wheelBlur) {
            // Two columns of two pictures.
            left = i > 1 ? 0x101 : 0;
            top = (i & 1) * 0xee;
            height = 0xee;
        }
        if ((picture->Flags & 8) != 0) {
            GP4_ARRAY(uint8_t, 0x00a70278)[id] = 0xff;
            format = kFormatA8R8G8B8;          // stays set for the pictures that follow
        } else {
            GP4_ARRAY(uint8_t, 0x00a70278)[id] = 0;
        }
        if (g_IsArmSheet != 0) {
            height = 0xba;
        }

        int32_t textureWidth = width;
        int32_t textureHeight = height;
        if ((caps.TextureCaps & 2) != 0) {     // D3DPTEXTURECAPS_POW2
            g_TexturesArePow2 = 1;
            textureWidth = RoundUpToPow2(width);
            textureHeight = RoundUpToPow2(height);
        }
        if ((caps.TextureCaps & 0x20) != 0) {  // D3DPTEXTURECAPS_SQUAREONLY
            if (textureWidth > textureHeight) {
                textureHeight = textureWidth;
            } else {
                textureWidth = textureHeight;
            }
        }
        const float one = GP4_GLOBAL(float, 0x005f0428);
        GP4_ARRAY(float, 0x00a67938)[g_TextureId] =
            gp4::x87::narrow_f32(gp4::x87::ext_f32(one) / gp4::x87::ext_i32(textureWidth << 14));
        GP4_ARRAY(float, 0x00a6e238)[g_TextureId] =
            gp4::x87::narrow_f32(gp4::x87::ext_f32(one) / gp4::x87::ext_i32(textureHeight << 14));
        if (allowSmall && g_LowResTextures != 0) {
            textureHeight >>= 1;
            textureWidth >>= 1;
        }

        IDirect3DTexture8* texture;
        if (gp4::stdcall_<0x0055faf5, int>(g_Device, textureWidth, textureHeight, 1, 0, format, 1, &texture) < 0) {
            DebugPrint(GP4_ARRAY(const char, 0x0064afbc));   // "... Failed to CreateImageSurface"
            return 0;
        }
        RECT_ rect;
        rect.left = static_cast<int16_t>(left);
        rect.top = static_cast<int16_t>(top);
        rect.right = rect.left + width;
        rect.bottom = rect.top + height;
        if (CopyTextureRect(sheet, &rect, texture) < 0) {
            DebugPrint(GP4_ARRAY(const char, 0x0064af90));   // "... Failed to  copy texture"
            return -1;
        }
        GP4_ARRAY(IDirect3DTexture8*, 0x00a6c600)[g_TextureId] = texture;
        if (wheelBlur) {
            g_TextureId++;
        } else {
            picture++;
        }
        id = g_TextureId;
    }

    sheet->Release();
    g_TextureId = -1;
    return 0;
}
// The name is "gp3jams\" and "\whb", "\arm" or "\car" with a tail such as "lur1", "ridg", "64.j". The bitmap files
// hold small top-left uncompressed TGA images, which D3DX accepts under any extension. The null texture after a
// successful load is the one path not reached: D3DX never returns that.
GP4_IMPL(0x004a8db0, D3D_LoadTexture_Jam,
    "cdecl() -> i32; gfields={"
    "0x00a69878:ptr[0x40]:{0:u32{=0x6a337067}, 4:u32{=0x5c736d61}, "
    "8:u32{=0x6268775c,0x6268775c,0x6d72615c,0x7261635c,0x7261635c}, "
    "0xc:u32{=0x3072756c,0x3172756c,0x67646972,0x67646972,0x6a2e3436}, "
    "0x10:u32{=0x616a2e30,0x616a2e31,0x616a2e73}, 0x14:u32{=0x6d}}, "
    "0x00a6987c:ptr[0x100]:{*bytes, 0:u16{=0,1,2,3,4,6}, "
    "4*6/0x20:u32{=0,2,0x100,0x203,0x1fc,0x8010,0x20000,0xfffffe81}, 8*6/0x20:u16{=1,2,7,16,32,34,64,100}, "
    "0xa*6/0x20:u16{=1,2,5,16,32,33,64,130}, "
    "0x16*6/0x20:u16{=0,1,2,0xff,0x121,0x2ea,0x2eb,0x2f9,0x2fa,0x2fc,0x2fd,0x2ff,0x300,0x457,0x458,0x45d,0x45e,0x4ff,"
    "0x6c0,0x6cd,0x700,0x100,0x120,0x500,0x6bf}, 0x18*6/0x20:u8{=0,0,0xf7,8,0xff}}, "
    "0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x00a6e204:ptr[16]:com=IDirect3DSurface8{fmt=21|22|23|24|25}, "
    "0x00a64c14:u8{=0,0,1}, 0x00a709ac:u32{=0,1}, 0x00a7097c:u32{=0xffffffff,5}, "
    "0x00a05c28:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}}; "
    "comfail=off:IDirect3DTexture8::GetSurfaceLevel+IDirect3D8::CheckDeviceFormat; maxinsn=20000000; wall=1500; "
    "files={*:buf[0x1012]:{*bytes, 0:u32{=0x00020000}, 4:u32{=0}, 8:u32{=0}, 0xc:u16{=16,32}, 0xe:u16{=8,16,32}, "
    "0x10:u16{=0x2820}}}")
