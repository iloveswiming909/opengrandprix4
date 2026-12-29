#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* block);

#define DAT_00a663b4 GP4_GLOBAL(int32_t, 0x00a663b4)    // 0: the digits come from digital.tga
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)   // screen width
#define STR_DIGITAL_TGA GP4_ARRAY(const char, 0x0063f79c)
#define STR_DUMMY GP4_ARRAY(const char, 0x00642bd0)
#define STR_SKYMESSAGE GP4_ARRAY(const char, 0x00642bd8)
#define STR_VDU GP4_ARRAY(const char, 0x00642be4)
#define STR_ARIAL GP4_ARRAY(const char, 0x00642be8)

#pragma pack(push, 1)
struct FontManager_00476580 {
    void* Fonts00[3];          // 0: digits, 1: vdu, 2: sky message (CGP4Font, 0xb30 bytes each)
    void* Owner0c;             // [+4]: texture bin, see 0x004754c0
    uint32_t Language10;
    CountedString Directory14;
};
#pragma pack(pop)

static __declspec(noinline) void CopyByte(uint8_t* to, const uint8_t* from) { *to = *from; }

static __forceinline void InitString(CountedString* s, const uint8_t* allocator) {
    CopyByte(&s->field_00, allocator);
    gp4::thiscall_<0x00471df0, int>(s, 0);
}

static __forceinline void ReleaseString(CountedString* s) {
    gp4::thiscall_<0x00471df0, int>(s, 1);
}

// The same two operations, expanded in place in the Italian block (language 5).
static void InitStringExpanded(CountedString* s, const uint8_t* allocator) {
    CopyByte(&s->field_00, allocator);
    s->data = nullptr;
    s->field_08 = 0;
    s->field_0c = 0;
}

static void ReleaseStringExpanded(CountedString* s) {
    if (s->data != nullptr) {
        uint8_t* block = s->data - 1;  // starts with the reference count
        if (*block == 0 || *block == 0xff) {
            GP4_IAT(HeapFree_t, 0x5f02a0)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, block);
        } else {
            --*block;
        }
    }
    s->data = nullptr;
    s->field_08 = 0;
    s->field_0c = 0;
}

static __forceinline uint32_t TextLength(const char* text) {
    uint32_t n = 0;
    while (text[n] != '\0') n++;
    return n;
}

static void AssignText(CountedString* s, const char* text) {
    gp4::thiscall_<0x00471e40, int>(s, text, TextLength(text));
}

// The same assignment, which the original's compiler expanded in place in four of the six languages.
static void AssignTextExpanded(CountedString* s, const char* text) {
    const uint32_t length = TextLength(text);
    if (gp4::thiscall_<0x00471f00, uint8_t>(s, length, 1)) {
        uint8_t* to = s->data;
        for (uint32_t i = 0; i < length; i++) to[i] = static_cast<uint8_t>(text[i]);
        gp4::thiscall_<0x00471ee0, int>(s, length);
    }
}

static void* AllocFont() {
    return GP4_IAT(HeapAlloc_t, 0x5f02a8)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, 0xb30);
}

// new CGP4Font(...) from a system font; null when the allocation fails.
static void* NewSystemFont(FontManager_00476580* self, int height, CountedString* file, CountedString* face, int kind,
                           int maxVertices, int weight, uint32_t color) {
    void* font = AllocFont();
    if (font == nullptr) return nullptr;
    return gp4::thiscall_<0x00472100, void*>(font, self->Owner0c, height, &self->Directory14, file, face, kind,
                                             maxVertices, weight, color);
}

template <void (*Init)(CountedString*, const uint8_t*), void (*Assign)(CountedString*, const char*),
          void (*Release)(CountedString*)>
static void CreateLanguageFonts(FontManager_00476580* self, int kind, int messageHeight, const uint8_t* allocator) {
    CountedString dummy, face, vdu, message;
    Init(&dummy, allocator);
    Assign(&dummy, STR_DUMMY);
    Init(&face, allocator);
    Assign(&face, STR_ARIAL);
    self->Fonts00[0] = NewSystemFont(self, 0x10, &dummy, &face, kind, 700, 700, 0xff000000);
    Init(&vdu, allocator);
    Assign(&vdu, STR_VDU);
    self->Fonts00[1] = NewSystemFont(self, 0x10, &vdu, &face, kind, 2000, 400, 0xffffffff);
    Init(&message, allocator);
    Assign(&message, STR_SKYMESSAGE);
    self->Fonts00[2] = NewSystemFont(self, messageHeight, &message, &face, kind, 100, 700, 0xffffae00);
    Release(&message);
    Release(&vdu);
    Release(&face);
    Release(&dummy);
}

// Creates the three fonts of the font manager. With 0x00a663b4 clear the digits come from fonts\digital.tga and
// the other two from Arial; otherwise all three are system fonts, built by one block per language (all alike).
// The sky message font is 3 units larger on screens wider than 800 pixels.
// FUNCTION: GP4 0x00476580
void __fastcall CGP4FontMgr_CreateFonts(FontManager_00476580* self, void* /*edx*/, int kind) {
    uint8_t allocator[4];  // the original copies a stack byte it never wrote into each string object
    const int messageHeight = DAT_00ae6620 > 800 ? 0x13 : 0x10;

    if (DAT_00a663b4 == 0) {
        CountedString face, vdu, message;
        void* font = AllocFont();
        if (font != nullptr) {
            font = gp4::thiscall_<0x004754c0, void*>(font, self->Owner0c, STR_DIGITAL_TGA, 700, 0xff000000);
        }
        self->Fonts00[0] = font;
        InitString(&face, allocator);
        AssignText(&face, STR_ARIAL);
        InitString(&vdu, allocator);
        AssignText(&vdu, STR_VDU);
        self->Fonts00[1] = NewSystemFont(self, 0x10, &vdu, &face, kind, 2000, 400, 0xffffffff);
        InitString(&message, allocator);
        AssignText(&message, STR_SKYMESSAGE);
        self->Fonts00[2] = NewSystemFont(self, messageHeight, &message, &face, kind, 100, 700, 0xffffae00);
        ReleaseString(&message);
        ReleaseString(&vdu);
        ReleaseString(&face);
        return;
    }

    switch (self->Language10) {
        case 0:
        case 1:
        case 2:
        case 4:
            CreateLanguageFonts<InitString, AssignTextExpanded, ReleaseString>(self, kind, messageHeight, allocator);
            break;
        case 3:
            CreateLanguageFonts<InitString, AssignText, ReleaseString>(self, kind, messageHeight, allocator);
            break;
        case 5:
            CreateLanguageFonts<InitStringExpanded, AssignText, ReleaseStringExpanded>(self, kind, messageHeight,
                                                                                       allocator);
            break;
    }
}
GP4_IMPL(0x00476580, CGP4FontMgr_CreateFonts,
    "thiscall(ptr[0x60]:{"
    "0xc:ptr[0x10]:{4:ptr[0xba0]:{"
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
    "0xb98:u32{=0xffffffff,0xffffffff,0}}, 8:u32[0..0xff]}, "
    "0x10:u32{=0,1,2,3,4,5,6}, "
    "0x14:u8{=0,1}, 0x18:ptr[0x40]+1:{0*1/1:u8{=0x66}, 1:u32{=0x73746e6f}}, 0x1c:u32{=5}, 0x20:u32{=0x1f}}, "
    "i32{=67}) -> void; "
    "gfields={0x00a663b4:u32{=0,1,1}, 0x00ae6620:u32{=640,800,801,1024}, 0x00a6c0fc:ptr[4]:com=IDirect3DDevice8, "
    "0x00642bd0:u8{=0x64,0x64,0x64,0}, 0x00642bd8:u8{=0x73,0x73,0x73,0}, 0x00642be4:u8{=0x76,0x76,0x76,0}, "
    "0x00642be8:u8{=0x41,0x41,0x41,0}, "  // the first letters of the four names: an empty name takes the short paths
    "0x009fa994:u32{=0,1}, 0x009fa9b0:u32{=0,1}, 0x009fb2d4*4/1:u8{=0,0,0,0x41,0x42}};comfail=fail:CreateTexture; allocfail=0xb30#3; cases=600; wall=1200")
