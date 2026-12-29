#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct TvTexCoord {
    float U;
    float V;
};
// Texture coordinates of one sprite: left/top, right/top, right/bottom, left/bottom.
struct TvQuad {
    TvTexCoord Corner[4];
};
struct TvSession {
    uint8_t Unknown00[0x10];
    int32_t Language10;
    CountedString Folder14;
    CountedString FileNames24[2];
};
struct TvLabelFile {
    uint8_t Unknown00[8];
    void* File08;
    void* Name0c;
    void* Buffer10;
};
struct TvOverlay {
    void* Owner00;
    TvSession* Session04;
    uint8_t Unknown08[8];
    int32_t Unknown10;
    int32_t Unknown14;
    uint32_t Unknown18;
    uint32_t Unknown1c;
    uint32_t Unknown20;
    uint8_t Unknown24[0xe40 - 0x24];
    uint32_t Colour0e40;
    uint32_t Alpha0e44;
    uint8_t Unknown0e48[4];
    uint8_t Flag0e4c;
    uint8_t Unknown0e4d[3];
    TvQuad Quad0e50;
    TvQuad Quad0e70;
    TvQuad Grid0e90[3][8];
    TvQuad Grid1190[3][8];
    TvQuad Quad1490;
    TvQuad Quad14b0;
    TvQuad Quad14d0;
    TvQuad Strip14f0[10];
    TvQuad Strip1630[10];
    TvQuad Quad1770;
    TvQuad Quad1790;
    TvQuad Quad17b0;
    TvQuad Quad17d0;
    TvQuad Quad17f0;
    TvQuad Quad1810;
    TvQuad Quad1830;
    TvQuad Quad1850;
    TvQuad Quad1870;
    TvQuad Quad1890;
    TvQuad Quad18b0;
    TvQuad Quad18d0;
    TvQuad Quad18f0;
    TvQuad Quad1910;
    TvQuad Quad1930;
    TvQuad Quad1950;
    TvQuad Quad1970;
    TvQuad Quad1990;
    TvQuad Quad19b0;
    TvQuad Quad19d0;
    TvQuad Quad19f0;
    TvQuad Quad1a10;
    TvQuad Quad1a30;
    TvQuad Quad1a50;
    TvQuad Quad1a70;
    TvQuad Quad1a90;
    TvQuad Quad1ab0;
    uint8_t Unknown1ad0[0x1b1c - 0x1ad0];
    void* PitStopText1b1c;
    void* LapText1b20;
    void* WinnerText1b24;
    void* Intermediate1Text1b28;
    void* Intermediate2Text1b2c;
    void* FinishLineText1b30;
    void* InPitsText1b34;
    void* OutLapText1b38;
};
#pragma pack(pop)

static_assert(offsetof(TvOverlay, Quad0e50) == 0xe50, "Quad0e50");
static_assert(offsetof(TvOverlay, Grid1190) == 0x1190, "Grid1190");
static_assert(offsetof(TvOverlay, Quad1770) == 0x1770, "Quad1770");
static_assert(offsetof(TvOverlay, Quad1ab0) == 0x1ab0, "Quad1ab0");
static_assert(offsetof(TvOverlay, OutLapText1b38) == 0x1b38, "OutLapText1b38");

#define DAT_005f07c0 GP4_GLOBAL(const double, 0x005f07c0)  // offset of the second grid's rows
#define DAT_005f0b88 GP4_GLOBAL(const double, 0x005f0b88)  // texels to texture coordinates
#define DAT_005f0b90 GP4_GLOBAL(const double, 0x005f0b90)  // grid cell size in texels
#define STR_BACKSLASH GP4_ARRAY(const char, 0x0063e88c)
#define STR_OPEN_MODE GP4_ARRAY(const char, 0x00642984)
#define STR_UNI GP4_ARRAY(const char, 0x00642bc8)

static __forceinline void SetCorners(TvQuad& quad, float left, float top, float right, float bottom) {
    quad.Corner[0].U = left;
    quad.Corner[0].V = top;
    quad.Corner[1].U = right;
    quad.Corner[1].V = top;
    quad.Corner[2].U = right;
    quad.Corner[2].V = bottom;
    quad.Corner[3].U = left;
    quad.Corner[3].V = bottom;
}

// A sprite rectangle in texels of the 256 x 256 overlay texture.
static __forceinline void SetTexels(TvQuad& quad, int left, int top, int right, int bottom) {
    SetCorners(quad, left / 256.0f, top / 256.0f, right / 256.0f, bottom / 256.0f);
}

// Drops one reference to the string's buffer (count byte at data[-1]) and frees the last one.
static __forceinline void ReleaseString(CountedString& text) {
    if (text.data != nullptr) {
        uint8_t* block = text.data - 1;
        const uint8_t count = *block;
        if (count != 0 && count != 0xff) {
            *block = static_cast<uint8_t>(count - 1);
        } else {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block);
        }
    }
    text.data = nullptr;
    text.field_08 = 0;
    text.field_0c = 0;
}

static __forceinline int Language(TvOverlay* self) {
    return gp4::thiscall_<0x00476310, int>(self->Session04);
}

static __forceinline void FindText(void** text, TvLabelFile* file, const char* label) {
    gp4::thiscall_<0x00481720, int>(text, file, label);
}

// Sets up the TV overlay: creates its resources, fills the texture-coordinate tables of its sprites and
// reads its captions from the language's label file "<folder>\<name>.uni".
// FUNCTION: GP4 0x004bd7e0
void __fastcall FUN_004bd7e0(TvOverlay* self, void* /*edx*/, void* owner, TvSession* session) {
    self->Session04 = session;
    self->Owner00 = owner;
    gp4::thiscall_<0x004be680, int>(self);

    self->Colour0e40 = 0x303030;
    self->Alpha0e44 = 0x90;
    self->Flag0e4c = 0;
    SetTexels(self->Quad0e50, 0, 192, 112, 202);
    SetTexels(self->Quad0e70, 128, 192, 228, 202);
    SetTexels(self->Quad14b0, 0, 224, 32, 256);
    SetTexels(self->Quad1490, 32, 224, 64, 256);

    for (int row = 0; row < 3; ++row) {
        const double top = row * DAT_005f0b90 * DAT_005f0b88;
        const double bottom = (row + 1) * DAT_005f0b90 * DAT_005f0b88;
        for (int column = 0; column < 8; ++column) {
            const double left = column * DAT_005f0b90 * DAT_005f0b88;
            const double right = (column + 1) * DAT_005f0b90 * DAT_005f0b88;
            SetCorners(self->Grid0e90[row][column], static_cast<float>(left), static_cast<float>(top),
                       static_cast<float>(right), static_cast<float>(bottom));
        }
    }
    for (int row = 4; row < 7; ++row) {
        const double top = ((row - 1) * DAT_005f0b90 + DAT_005f07c0) * DAT_005f0b88;
        const double bottom = row * DAT_005f0b90 * DAT_005f0b88;
        for (int column = 0; column < 8; ++column) {
            const double left = column * DAT_005f0b90 * DAT_005f0b88;
            const double right = (column + 1) * DAT_005f0b90 * DAT_005f0b88;
            SetCorners(self->Grid1190[row - 4][column], static_cast<float>(left), static_cast<float>(top),
                       static_cast<float>(right), static_cast<float>(bottom));
        }
    }

    SetTexels(self->Quad14d0, 1, 1, 128, 128);
    for (int digit = 0; digit < 10; ++digit) {
        const int x = digit * 22;
        SetCorners(self->Strip14f0[digit], static_cast<float>(x * DAT_005f0b88), 220 / 256.0f,
                   static_cast<float>((x + 22) * DAT_005f0b88), 257 / 256.0f);
    }
    for (int digit = 0; digit < 10; ++digit) {
        const int x = digit * 13;
        SetCorners(self->Strip1630[digit], static_cast<float>(x * DAT_005f0b88), 198 / 256.0f,
                   static_cast<float>((x + 12) * DAT_005f0b88), 218 / 256.0f);
    }

    SetTexels(self->Quad1770, 143, 205, 169, 218);
    SetTexels(self->Quad1a10, 69, 204, 159, 254);
    if (Language(self) == 3 || Language(self) == 2 || Language(self) == 5 || Language(self) == 1) {
        SetTexels(self->Quad1790, 56, 178, 86, 193);
    } else {
        SetTexels(self->Quad1790, 171, 205, 197, 218);
    }
    SetTexels(self->Quad19f0, 129, 198, 141, 217);
    SetTexels(self->Quad17b0, 160, 1, 205, 96);
    SetTexels(self->Quad17d0, 218, 3, 245, 11);
    SetTexels(self->Quad17f0, 220, 86, 242, 94);
    SetTexels(self->Quad1810, 209, 74, 220, 90);
    SetTexels(self->Quad1830, 243, 75, 252, 89);
    SetTexels(self->Quad1850, 244, 11, 253, 26);
    SetTexels(self->Quad1870, 210, 11, 219, 26);
    SetTexels(self->Quad1890, 227, 37, 236, 57);
    SetTexels(self->Quad18b0, 227, 57, 236, 80);
    SetTexels(self->Quad18d0, 208, 1, 253, 96);
    SetTexels(self->Quad18f0, 201, 202, 207, 215);
    SetTexels(self->Quad1a70, 112, 181, 122, 198);
    SetTexels(self->Quad1a90, 124, 176, 136, 197);
    SetTexels(self->Quad1ab0, 124, 156, 135, 177);
    SetTexels(self->Quad1a30, 99, 176, 110, 197);
    SetTexels(self->Quad1a50, 85, 175, 100, 198);
    SetTexels(self->Quad1910, 211, 199, 224, 217);
    SetTexels(self->Quad1930, 226, 184, 254, 210);
    SetTexels(self->Quad1950, 226, 211, 255, 241);
    SetTexels(self->Quad1970, 229, 102, 254, 130);
    SetTexels(self->Quad1990, 228, 130, 253, 155);
    SetTexels(self->Quad19b0, 228, 156, 254, 182);
    SetTexels(self->Quad19d0, 32, 154, 50, 192);
    self->Quad19d0.Corner[3].U = 31 / 256.0f;  // the original's table has 31 here, not 32

    CountedString fileName;
    CountedString folder;
    CountedString folderSlash;
    CountedString pathStem;
    CountedString path;
    const CountedString* name = gp4::thiscall_<0x00476450, CountedString*>(self->Session04, &fileName);
    CountedString* text = gp4::thiscall_<0x00476320, CountedString*>(self->Session04, &folder);
    text = gp4::cdecl_<0x00475cf0, CountedString*>(&folderSlash, text, STR_BACKSLASH);
    text = gp4::cdecl_<0x00475e20, CountedString*>(&pathStem, text, name);
    gp4::cdecl_<0x00475cf0, CountedString*>(&path, text, STR_UNI);
    ReleaseString(pathStem);
    ReleaseString(folderSlash);
    ReleaseString(folder);
    ReleaseString(fileName);

    // The file object takes both strings by value and releases them itself.
    TvLabelFile file;
    CountedString openMode;
    CountedString pathCopy;
    uint8_t allocator;
    gp4::thiscall_<0x00471ce0, int>(&openMode, STR_OPEN_MODE, &allocator);
    gp4::thiscall_<0x00477bb0, int>(&pathCopy, &path);
    gp4::thiscall_<0x00471110, int>(&file, pathCopy, openMode, 0x43);

    FindText(&self->PitStopText1b1c, &file, GP4_ARRAY(const char, 0x0065ede4));        // "TEXT_PIT_STOP"
    FindText(&self->LapText1b20, &file, GP4_ARRAY(const char, 0x0065edd4));            // "TEXT_MESS_LAP"
    FindText(&self->WinnerText1b24, &file, GP4_ARRAY(const char, 0x0065edc8));         // "TEXT_WINNER"
    FindText(&self->Intermediate1Text1b28, &file, GP4_ARRAY(const char, 0x0065edb4));  // "TEXT_INTERMEDIATE1"
    FindText(&self->Intermediate2Text1b2c, &file, GP4_ARRAY(const char, 0x0065eda0));  // "TEXT_INTERMEDIATE2"
    FindText(&self->FinishLineText1b30, &file, GP4_ARRAY(const char, 0x0065ed8c));     // "TEXT_FINISH_LINE"
    FindText(&self->InPitsText1b34, &file, GP4_ARRAY(const char, 0x00643698));         // "TEXT_MESS_INPITS"
    FindText(&self->OutLapText1b38, &file, GP4_ARRAY(const char, 0x0065ed80));         // "TEXT_OUTLAP"
    gp4::thiscall_<0x00471330, void>(&file);

    self->Unknown10 = 99999;
    self->Unknown14 = 99999;
    self->Unknown18 = 0x20000000;
    self->Unknown1c = 0x20000000;
    self->Unknown20 = 0x20000000;
    gp4::thiscall_<0x00471250, int>(&file);
    ReleaseString(path);
}
GP4_IMPL(0x004bd7e0, FUN_004bd7e0,
    "thiscall(ptr[0x1b40]:bytes, "
    "ptr[8]:{4:ptr[0xbb0]:{4:ptr[0x2ba0]:layout=renderqueue_005f04b8, 8:u32{=0}, 0x24:ptr[0x4c0]:{0:u32{=0}}, "
    "0x30:u32{=0xffffffff}, 0x3c:u32{=16}, 0x8ec:u8, 0xb80:u32{=16}, 0xb84:u32{=2}, 0xb90:ptr[0x200]:{0:u32{=0}}@heap, "
    "0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:u32{=0xffffffff}, 0xb9c:i32{=-1,0,1}}}, "
    "ptr[0x90]:{0x10:u32[0..5], "
    "0x18*7/0x10:ptr[0x20]+1:{0:u8{=0,1,0xfd,0xfe,0xff}, 1*0x1f/1:u8{=0x41,0x42,0x43}}, "
    "0x1c*7/0x10:u32{=0,1,2,3,5,8}, 0x20*7/0x10:u32{=0x1f}}) -> void; "
    "gfields={0x00ae6620:u32{=0x280,0x281,0x320,0x400,0x401}, 0x009fa970:u32{=0,1}, 0x007ad894:u32[0..16], "
    "0x009fb2d4:u8{=0}, 0x00a678fc:u8{=1}}; "
    // Eight records of 0x28 bytes: a label line, then its caption as two-byte characters up to a one-byte newline.
    // 0x00471890 only sees a newline at an even position and overruns its caller's buffer on a line without one.
    "files={*.uni:buf[0x140]:{0*8/0x28:u32{=0x54584554,0x54584554,0x54584554,0x54584541}, "
    "0x0e*12/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x26:u8{=0x0a}, 0x27:u8{=0x0a}, "
    "0x36*12/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x4e:u8{=0x0a}, 0x4f:u8{=0x0a}, "
    "0x5c*13/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x76:u8{=0x0a}, 0x77:u8{=0x0a}, "
    "0x8b*10/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x9f:u8{=0x0a}, "
    "0xb3*10/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0xc7:u8{=0x0a}, "
    "0xd9*11/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0xef:u8{=0x0a}, "
    "0x101*11/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x117:u8{=0x0a}, "
    "0x124*13/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x13e:u8{=0x0a}, 0x13f:u8{=0x0a}, "
    "0x4:u32{=0x5449505f}, 0x8:u32{=0x4f54535f}, 0xc:u16{=0x0a50}, "
    "0x2c:u32{=0x53454d5f}, 0x30:u32{=0x414c5f53}, 0x34:u16{=0x0a50}, "
    "0x54:u32{=0x4e49575f}, 0x58:u32{=0x0a52454e}, "
    "0x7c:u32{=0x544e495f}, 0x80:u32{=0x454d5245}, 0x84:u32{=0x54414944}, 0x88:u16{=0x3145}, 0x8a:u8{=0x0a}, "
    "0xa4:u32{=0x544e495f}, 0xa8:u32{=0x454d5245}, 0xac:u32{=0x54414944}, 0xb0:u16{=0x3245}, 0xb2:u8{=0x0a}, "
    "0xcc:u32{=0x4e49465f}, 0xd0:u32{=0x5f485349}, 0xd4:u32{=0x454e494c}, 0xd8:u8{=0x0a}, "
    "0xf4:u32{=0x53454d5f}, 0xf8:u32{=0x4e495f53}, 0xfc:u32{=0x53544950}, 0x100:u8{=0x0a}, "
    "0x11c:u32{=0x54554f5f}, 0x120:u32{=0x0a50414c}}}; wall=2400")
