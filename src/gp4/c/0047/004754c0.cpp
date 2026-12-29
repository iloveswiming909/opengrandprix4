#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#define STR_RESTORE_DEVICE GP4_ARRAY(const char, 0x00642a10)  // "CGP4Font::RestoreDeviceObjects() - didn't create ..."
#define STR_GP4FONT_CPP GP4_ARRAY(const char, 0x00642a50)     // "GP4FONT.CPP"
#define STR_TGA GP4_ARRAY(const char, 0x00642b88)             // "tga"
#define STR_FONTS_DIR GP4_ARRAY(const char, 0x00642b8c)       // "fonts\"
#define DAT_009fa994 GP4_GLOBAL(int32_t, 0x009fa994)          // 1: format 0x15 (32 bits)
#define DAT_009fa9b0 GP4_GLOBAL(int32_t, 0x009fa9b0)          // 1: format 0x1c (alpha only)
#define DAT_009fb2d4 GP4_ARRAY(const char, 0x009fb2d4)        // file name prefix

#pragma pack(push, 1)
struct FontString {          // counted string (cleared by 0x00471df0)
    uint8_t Allocator00;
    uint8_t Unknown01[3];
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
struct Gp4FontCell {
    uint8_t Page00;
    uint8_t Unknown01[3];
    float Left04;
    float Top08;
    float Right0c;
    float Bottom10;
};
struct FontVertex {
    uint8_t Unknown00[36];
};
struct FontBatch {
    uint8_t Unknown000[0x148];
    FontVertex* Begin148;
    FontVertex* Next14c;
    FontVertex* End150;
};
struct FontTexture {         // one entry of the texture bin
    uint8_t Unknown00[0x18];
    int32_t Width18;
    int32_t Height1c;
    uint8_t Unknown20[0x18];
    void* Texture38;
    uint8_t Unknown3c[0x10];
};
struct FontTextureBin {
    uint8_t Unknown000[0x18];
    uint32_t DefaultFlags018;
    uint8_t Unknown01c[8];
    FontTexture* Textures024;
    uint8_t Unknown028[0x457 - 0x28];
    char Prefix457[0x80];
    char Extension4d7[0x415];
    uint8_t SingleMip8ec;
};
struct FontOwner {
    uint32_t Unknown00;
    FontTextureBin* Bin04;
};
struct CGP4Font_004754c0 {
    void* Textures000[4];
    int32_t TextureIndex010;
    uint8_t Unknown014[0xc];
    uint8_t IsSystemFont020;
    uint8_t Unknown021[3];
    float ScaleX024;
    float ScaleY028;
    float LineHeight02c;
    uint32_t Unknown030;
    FontString Strings034[3];
    uint8_t Unknown064[4];
    Gp4FontCell* Glyphs068[256];
    int32_t TextureCount468;
    uint32_t Unknown46c;
    void* VertexBuffer470;
    FontOwner* Owner474;
    uint32_t Unknown478;
    uint8_t Unknown47c;
    uint8_t Unknown47d;
    uint8_t Unknown47e;
    uint8_t Unknown47f;
    uint32_t Color480;
    uint8_t Unknown484[5];
    uint8_t Unknown489;
    uint8_t Unknown48a[2];
    FontBatch Batches48c[5];
};
#pragma pack(pop)

static __forceinline void InitString(FontString* s, uint8_t allocator) {
    s->Allocator00 = allocator;
    gp4::thiscall_<0x00471df0, int>(s, 0);
}

static __forceinline void CopyString(char* to, const char* from) {
    char c;
    do {
        c = *from++;
        *to++ = c;
    } while (c != '\0');
}

static __forceinline FontTexture* GetTexture(FontTextureBin* bin, int32_t index) {
    return index == -1 ? nullptr : &bin->Textures024[index];
}

// Constructor of a font whose glyphs come from an image in fonts\: loads the image through the texture bin
// (as .tga, without mipmaps), lays glyphs 32..255 out as 7 rows of 32 cells, 8 x 24 texels each,
// allocates the two vertex batches and takes the tallest glyph as the line height.
// FUNCTION: GP4 0x004754c0
CGP4Font_004754c0* __fastcall CGP4Font_CtorFromTexture(CGP4Font_004754c0* self, void* /*edx*/, FontOwner* owner, const char* fileName,
                                           int32_t maxVertices, uint32_t color) {
    using namespace gp4::x87;

    const uint8_t allocator = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(fileName));
    InitString(&self->Strings034[0], allocator);
    InitString(&self->Strings034[1], allocator);
    InitString(&self->Strings034[2], allocator);
    self->Color480 = color;
    self->ScaleY028 = 1.0f;
    self->ScaleX024 = 1.0f;
    self->IsSystemFont020 = 0;
    self->Unknown489 = 0;
    self->Unknown47e = 0;
    self->Unknown47d = 0;
    self->Unknown47c = 0;
    self->Owner474 = owner;
    for (int i = 0; i < 256; i++) self->Glyphs068[i] = nullptr;
    self->TextureCount468 = 1;
    int t = 0;
    do {
        self->Textures000[t++] = nullptr;
    } while (t < self->TextureCount468);

    self->VertexBuffer470 = nullptr;
    self->Unknown030 = 0;
    if (gp4::thiscall_<0x0044f0a0, int>(self->Owner474->Bin04, 0x15180, 0x208, 0, 0, &self->VertexBuffer470,
                                        STR_GP4FONT_CPP) < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(STR_RESTORE_DEVICE);
    }

    FontTextureBin* bin = owner->Bin04;
    gp4::thiscall_<0x0044f5c0, void>(bin);
    gp4::thiscall_<0x0044f4f0, void>(bin, STR_FONTS_DIR);
    const uint8_t oldSingleMip = bin->SingleMip8ec;
    const uint8_t oldFlags = static_cast<uint8_t>(bin->DefaultFlags018);
    bin->SingleMip8ec = 1;
    bin->DefaultFlags018 = 0;
    gp4::thiscall_<0x0044f450, void>(bin);
    CopyString(bin->Prefix457, DAT_009fb2d4);
    CopyString(bin->Extension4d7, STR_TGA);

    int format;
    if (DAT_009fa9b0 == 1) {
        format = 0x1c;
    } else if (DAT_009fa994 == 1) {
        format = 0x15;
    } else {
        format = 0x1a;
    }
    const int32_t index = gp4::thiscall_<0x00450710, int32_t>(bin, fileName, 2, format, 0x7fffffff, 0, 0, 0);
    self->TextureIndex010 = index;
    self->Textures000[0] = index == -1 ? nullptr : bin->Textures024[index].Texture38;
    bin->SingleMip8ec = oldSingleMip;
    bin->DefaultFlags018 = oldFlags & 0x38;
    gp4::thiscall_<0x0044f4a0, void>(bin);
    gp4::thiscall_<0x0044f5e0, void>(bin);

    const int32_t width = GetTexture(bin, self->TextureIndex010)->Width18;
    const int32_t height = GetTexture(bin, self->TextureIndex010)->Height1c;

    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    for (int i = 0; i < 256; i++) {
        self->Glyphs068[i] =
            static_cast<Gp4FontCell*>(heapAlloc(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, sizeof(Gp4FontCell)));
    }

    const Ext w = ext_i32(width);
    const Ext h = ext_i32(height);
    Gp4FontCell** glyph = &self->Glyphs068[32];
    for (int y = 1; y < 0xa9; y += 24) {
        const Ext top = ext_i32(y) / h;
        const Ext bottom = ext_i32(y + 22) / h;
        for (int x = 0; x < 256; x += 8) {
            Gp4FontCell** slot = glyph++;
            (*slot)->Page00 = 0;
            (*slot)->Left04 = narrow_f32(ext_i32(x) / w);
            (*slot)->Top08 = narrow_f32(top);
            (*slot)->Right0c = narrow_f32(ext_i32(x + 7) / w);
            (*slot)->Bottom10 = narrow_f32(bottom);
        }
    }

    // The end pointers are too far by a factor of 36: the count they add is already in bytes.
    const int32_t quarter = maxVertices / 4;
    FontVertex* vertices = static_cast<FontVertex*>(
        heapAlloc(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, quarter * sizeof(FontVertex)));
    self->Batches48c[0].Next14c = vertices;
    self->Batches48c[0].Begin148 = vertices;
    self->Batches48c[0].End150 = vertices + quarter * static_cast<int32_t>(sizeof(FontVertex));
    vertices = static_cast<FontVertex*>(
        heapAlloc(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, maxVertices * sizeof(FontVertex)));
    self->Batches48c[1].Next14c = vertices;
    self->Batches48c[1].Begin148 = vertices;
    self->Batches48c[1].End150 = vertices + maxVertices * static_cast<int32_t>(sizeof(FontVertex));

    self->LineHeight02c = 0.0f;
    for (int i = 0; i < 256; i++) {
        const Gp4FontCell* g = self->Glyphs068[i];
        if (g != nullptr) {
            const Ext size = ext_f32(g->Bottom10) - ext_f32(g->Top08);
            if ((fcom(size, ext_f32(self->LineHeight02c)) & 0x4100) == 0) {
                self->LineHeight02c = narrow_f32(size);
            }
        }
    }
    self->LineHeight02c = narrow_f32(ext_f32(self->LineHeight02c) / ext_f32(self->ScaleX024));
    return self;
}
// The three named texture records hold the path the bin builds in three of the emulator's current directories,
// so both the lookup and the load path run.
GP4_IMPL(0x004754c0, CGP4Font_CtorFromTexture,
    "thiscall(ptr[0xb30]:bytes, "
    "ptr[0x10]:{4:ptr[0xba0]:{"
    "4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8}, "
    "8:u32{=0,1,3,3,3}, 0x18:u32, 0x20:u8{=0,1}, "
    "0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,2}, "
    "4:ptr[0x40]:{0:u32{=0x6e6f665c}, 4:u32{=0x645c7374}, 8:u32{=0x74696769}, 0xc:u32{=0x742e6c61}, 0x10:u32{=0x6167}}, "
    "0x50:ptr[0x40]:{0:u32{=0x3450475c}, 4:u32{=0x6e6f665c}, 8:u32{=0x645c7374}, 0xc:u32{=0x74696769}, 0x10:u32{=0x742e6c61}, 0x14:u32{=0x6167}}, "
    "0x9c:ptr[0x40]:{0:u32{=0x6d61475c}, 4:u32{=0x665c7365}, 8:u32{=0x73746e6f}, 0xc:u32{=0x6769645c}, 0x10:u32{=0x6c617469}, 0x14:u32{=0x6167742e}}, "
    "0x18*3/0x4c:i32{=256,128,512,300}, 0x1c*3/0x4c:i32{=256,128,512,170}, 0x38*3/0x4c:nptr[16]:com=IDirect3DTexture8}, "
    "0x30:u32{=0xffffffff}, 0x3c:u32{=8}, "
    "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, "
    "0x457*6/1:u8{=0x41,0x42,0}, 0x4d7*4/1:u8{=0x43,0}, 0x8e8:u32[0..2], 0x8ec:u8{=0,1}, "
    "0x8f0:u32{=0xffffffff}, 0x8f4:u32{=0xffffffff}, 0x8f8:u32{=1,2}, "
    "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, "
    "0xb98:u32{=0xffffffff,0xffffffff,0}}}, "
    "i32{=0x63f79c}, i32{=0x2bc,0,3,7,100}, i32{=0xff000000,0xffffae00}) -> i32; "
    "gfields={0x009fa994:u32{=0,1}, 0x009fa9b0:u32{=0,1}, 0x009fb2d4*4/1:u8{=0,0,0,0x41,0x42}}")
