#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <string.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct ImageBlock_005cbea0 {
    IDirect3DTexture8* Texture00;
    uint8_t Unknown04[0x108];
    int32_t ReferenceCount10c;
    uint8_t Unknown110[8];
    float ScaleU118;  // the larger side of the power-of-two texture over its width
    float ScaleV11c;  // and over its height
};
#pragma pack(pop)

static_assert(sizeof(ImageBlock_005cbea0) == 0x120, "image block size");

#define DAT_009ed5d4 GP4_GLOBAL(const char*, 0x009ed5d4)   // the menu folder
#define DAT_00b2e594 GP4_GLOBAL(uint32_t, 0x00b2e594)      // texture format of the menu images
#define DAT_00b3d32c GP4_ARRAY(uint8_t, 0x00b3d32c)        // set for every image that has been loaded

static __forceinline void Read(void* dest, int32_t size, int32_t count, int32_t stream) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, size, count, stream);  // Stream_ReadBuffer
}

// The smallest power of two that holds `size` texels (size >= 2; the original does not end below that).
static __forceinline int32_t PowerOfTwoFor(int32_t size) {
    int32_t rest = size - 1;
    int32_t bits = 1;
    while (rest != 1) {
        rest >>= 1;
        bits++;
    }
    return rest << bits;
}

static __forceinline float Ratio(int32_t a, int32_t b) {
    return gp4::x87::narrow_f32(gp4::x87::ext_i32(a) / gp4::x87::ext_i32(b));
}

// Loads "<menu folder>Images\<id>.gpi", 32-bit texels without a header, into a new power-of-two texture:
// two texel bytes are packed into one for the format A4R4G4B4, else the rows are copied.
// FUNCTION: GP4 0x005cbea0
void __fastcall ResourceBlock_LoadImage(ImageBlock_005cbea0* self, void* /*edx*/, int32_t id, int32_t width,
                                        int32_t height) {
    char number[0x10];
    char path[0x100];
    gp4::cdecl_<0x005db088, int32_t>(static_cast<char*>(number), GP4_ARRAY(const char, 0x00642998), id);  // "%d"
    strcpy(path, DAT_009ed5d4);
    strcat(path, "Images\\");
    strcat(path, number);
    strcat(path, ".gpi");

    const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    const int32_t stream = gp4::cdecl_<0x005c27a0, int32_t>(static_cast<const char*>(path),
                                                           GP4_ARRAY(const char, 0x0063ea60));
    if (stream == 0) {
        debugString("Cannot Open Texture File!\n");
        debugString(path);
        debugString(GP4_ARRAY(const char, 0x0063e31c));
        return;
    }

    const int32_t textureWidth = PowerOfTwoFor(width);
    const int32_t textureHeight = PowerOfTwoFor(height);
    const int32_t largerSide = PowerOfTwoFor(width > height ? width : height);
    self->Texture00 = nullptr;
    self->ScaleU118 = Ratio(largerSide, textureWidth);
    self->ScaleV11c = Ratio(largerSide, textureHeight);
    if (GP4_D3D_DEVICE->CreateTexture(textureWidth, textureHeight, 1, 0, DAT_00b2e594, 1, &self->Texture00) != 0) {
        debugString("Set Image Texture Failed!\n");
    }
    if (self->Texture00 == nullptr) {
        debugString("Texture Is NULL\n");
        gp4::cdecl_<0x005c2940, int32_t>(stream);
        return;
    }

    DAT_00b3d32c[id] = 1;
    D3DLOCKED_RECT locked;
    self->Texture00->LockRect(0, &locked, nullptr, 0);
    uint8_t* line = static_cast<uint8_t*>(locked.pBits);
    if (DAT_00b2e594 == 0x1a) {  // D3DFMT_A4R4G4B4
        uint8_t low;  // both keep their values when the file ends early
        uint8_t high;
        for (int32_t y = 0; y < height; y++) {
            uint8_t* out = line;
            for (int32_t x = 0; x < width * 2; x++) {
                Read(&low, 1, 1, stream);
                low >>= 4;
                Read(&high, 1, 1, stream);
                low = static_cast<uint8_t>(low + (high & 0xf0));
                *out++ = low;
            }
            if (y != height - 1) {
                line += locked.Pitch;
            }
        }
    } else {
        for (int32_t y = 0; y < height; y++) {
            Read(line, 1, width * 4, stream);
            if (y != height - 1) {
                line += locked.Pitch;
            }
        }
    }
    self->Texture00->UnlockRect(0);
    self->ReferenceCount10c = 1;
    gp4::cdecl_<0x005c2940, int32_t>(stream);
}
// The images whose number starts with 1 have an empty file, so their open fails; those that start with 2 have
// a file that ends before the last row of a larger image.
GP4_IMPL(0x005cbea0, ResourceBlock_LoadImage,
    "thiscall(ptr[0x120]:bytes, i32[0..511], i32[2..20], i32[2..20]) -> void; "
    "globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DTexture8::LockRect; wall=1800; "
    "gfields={0x00b2e594:u32{=0x1a,0x15}, 0x009ed5d4:ptr[0x10]:{0:u8{=0,0x43}, 1:u8{=0x5c}}}; "
    "files={1*.gpi!:empty, 2*.gpi!:buf[0x40]:{0*0x10/4:u32}, *!:buf[0x680]:{0*0x1a0/4:u32}}")
