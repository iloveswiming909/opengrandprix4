#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0850_members.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* memory);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct LabelText {                    // a caption found in the label file, copied to the heap
    uint16_t* Text00;
};
struct LabelFile_004ac3d0 {           // file object of 0x00471110
    uint8_t Failed00;
    uint8_t Unknown01[0x13];
};
struct MessageBox_004ac3d0 {          // 0x230 bytes
    const char* Label000;
    uint16_t Text004[0x102];
    void* Unknown208;
    float TextScale20c;
    uint8_t Unknown210[0x14];
    const uint8_t* Suffix224;         // appended to the caption, consumed by it
    int32_t Number228;                // appended with "press start", unless -1
    uint8_t Unknown22c[4];
};
struct Viewport_004ac3d0 {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
};
struct Rect_004ac3d0 {
    int32_t Left;
    int32_t Top;
    int32_t Right;
    int32_t Bottom;
};
#pragma pack(pop)
static_assert(sizeof(MessageBox_004ac3d0) == 0x230, "record stride");

#define DAT_00a64f38 GP4_GLOBAL(void*, 0x00a64f38)            // the font manager; it also holds the path strings
#define DAT_00a64f44 GP4_GLOBAL(uint32_t, 0x00a64f44)         // screen width
#define DAT_00a64f48 GP4_GLOBAL(uint32_t, 0x00a64f48)         // screen height
#define g_messageBoxes GP4_ARRAY(MessageBox_004ac3d0, 0x00a64f58)
#define DAT_00a65d44 GP4_ARRAY(const char, 0x00a65d44)        // "TEXT_START", set by 0x004acb50
#define DAT_005f0424 GP4_GLOBAL(const float, 0x005f0424)      // 0.5
#define DAT_005f0784 GP4_GLOBAL(const float, 0x005f0784)
#define DAT_005f0b38 GP4_GLOBAL(const double, 0x005f0b38)

using gp4::x87::Ext;
using gp4::x87::ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

static const int kReadUnicodeText = 0x43;

static int32_t Truncate(Ext value) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static void ReleaseString(CountedString* text) { gp4::thiscall_<0x00471df0, int>(text, 1); }

// Builds "<folder>\<language>.uni" from the font manager's strings.
static void BuildLabelPath(CountedString* path) {
    CountedString language;
    CountedString folder;
    CountedString folderSlash;
    CountedString pathStem;
    const CountedString* name = gp4::thiscall_<0x00476450, CountedString*>(DAT_00a64f38, &language);
    CountedString* text = gp4::thiscall_<0x00476320, CountedString*>(DAT_00a64f38, &folder);
    text = gp4::cdecl_<0x00475cf0, CountedString*>(&folderSlash, text, GP4_ARRAY(const char, 0x0063e88c));
    text = gp4::cdecl_<0x00475e20, CountedString*>(&pathStem, text, name);
    gp4::cdecl_<0x00475cf0, CountedString*>(path, text, GP4_ARRAY(const char, 0x00642bc8));
    ReleaseString(&pathStem);
    ReleaseString(&folderSlash);
    ReleaseString(&folder);
    ReleaseString(&language);
}

// The file object takes both strings by value and releases them itself.
static void OpenLabelFile(LabelFile_004ac3d0* file, CountedString* path) {
    CountedString openMode;
    CountedString pathCopy;
    uint8_t allocator;
    gp4::thiscall_<0x00471ce0, int>(&openMode, GP4_ARRAY(const char, 0x00642984), &allocator);
    gp4::thiscall_<0x00477bb0, int>(&pathCopy, path);
    gp4::thiscall_<0x00471110, int>(file, pathCopy, openMode, kReadUnicodeText);
    if (!gp4::thiscall_<0x004712c0, uint8_t>(file)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064bd08));
    }
}

static LabelText* FindLabelText(LabelFile_004ac3d0* file, const char* label) {
    void* memory = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, sizeof(LabelText));
    return memory != nullptr ? gp4::thiscall_<0x00481660, LabelText*>(memory, file, label) : nullptr;
}

static void CloseAndFree(LabelFile_004ac3d0* file, LabelText* label) {
    gp4::thiscall_<0x00471330, void>(file);
    gp4::thiscall_<0x00481710, void>(label);
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, label);
}

static void CopyWide(uint16_t* out, const uint16_t* text) { gp4::cdecl_<0x005dd9b0, void*>(out, text); }

static void AppendWide(uint16_t* out, const uint16_t* text) { gp4::cdecl_<0x005dd986, void*>(out, text); }

static int LengthWithTerminator(const void* text) {
    int length = 0;
    while (static_cast<const char*>(text)[length] != '\0') {
        length++;
    }
    return length + 1;
}

// Builds the text of a message box (its caption from the label file, then its suffix, number and the caption of
// "TEXT_START") and finds the text scale at which it fits the viewport. Returns the box around it, centred in
// the viewport; *width and *height are half the size of the text, in screens.
// Its message is "Create MessageBox - failed to open unicode text file.". A failed allocation of a caption is not
// covered: the original then reads through the null pointer (0x004ac588, 0x004ac868).
// FUNCTION: GP4 0x004ac3d0
Rect_004ac3d0* __cdecl FUN_004ac3d0(Rect_004ac3d0* box, int32_t index, float* width, float* height,
                                   const Viewport_004ac3d0* viewport) {
    uint16_t text[256];
    uint16_t wide[128];
    char narrow[64];
    CountedString path;
    LabelFile_004ac3d0 file;

    BuildLabelPath(&path);
    OpenLabelFile(&file, &path);
    MessageBox_004ac3d0* message = &g_messageBoxes[index];
    LabelText* caption = FindLabelText(&file, message->Label000);
    CopyWide(text, caption->Text00);
    CloseAndFree(&file, caption);

    if (message->Suffix224 != nullptr) {
        const int length = LengthWithTerminator(message->Suffix224);
        for (int i = 0; i < length; i++) {
            wide[i] = *message->Suffix224;
            message->Suffix224++;
        }
        AppendWide(text, wide);
    }
    if (message->Number228 != -1) {
        gp4::cdecl_<0x005db088, int>(narrow, GP4_ARRAY(const char, 0x0064bd00), message->Number228);
        const int length = LengthWithTerminator(narrow);
        for (int i = 0; i < length; i++) {
            wide[i] = static_cast<uint8_t>(narrow[i]);
        }
        AppendWide(text, wide);

        CountedString startPath;
        LabelFile_004ac3d0 startFile;
        BuildLabelPath(&startPath);
        OpenLabelFile(&startFile, &startPath);
        LabelText* start = FindLabelText(&startFile, DAT_00a65d44);
        AppendWide(text, start->Text00);
        CloseAndFree(&startFile, start);
        gp4::thiscall_<0x00471250, int>(&startFile);
        ReleaseString(&startPath);
    }

    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    uint32_t screenHeight;
    message->TextScale20c = 1.5f;
    for (;;) {
        gp4::cdecl_<0x004ad060, void>(text, width, height, message->TextScale20c);
        CopyWide(message->Text004, text);

        *width = narrow_f32(ext_f32(*width) * ext_f32(DAT_005f0424));
        const Ext halfHeight = ext_f32(*height) * ext_f32(DAT_005f0424);
        *height = narrow_f32(halfHeight);
        screenHeight = DAT_00a64f48;
        const Ext screenRows = ext_i64(screenHeight);
        bottom = Truncate((halfHeight + ext_f32(DAT_005f0424)) * screenRows);
        top = Truncate((ext_f32(DAT_005f0424) - halfHeight) * screenRows);
        const Ext screenColumns = ext_i64(DAT_00a64f44);
        left = Truncate((ext_f32(DAT_005f0424) - ext_f32(*width)) * screenColumns);
        right = Truncate((ext_f32(*width) + ext_f32(DAT_005f0424)) * screenColumns);

        // The box must leave a part of the viewport free, both ways.
        const Ext rows = ext_i64(viewport->Height);
        bool fits = (gp4::x87::fcom(rows - rows * ext(DAT_005f0b38), ext_i32(bottom - top)) & 0x500) != 0x100;
        if (fits) {
            const Ext columns = ext_i64(viewport->Width);
            fits = (gp4::x87::fcom(columns - columns * ext(DAT_005f0b38), ext_i32(right - left)) & 0x500) != 0x100;
        }
        if (fits) {
            break;
        }
        message->TextScale20c = narrow_f32(ext_f32(message->TextScale20c) + ext_f32(DAT_005f0784));
    }

    const int32_t offsetX = (viewport->Width >> 1) + viewport->X - (DAT_00a64f44 >> 1);
    const int32_t offsetY = (viewport->Height >> 1) + viewport->Y - (screenHeight >> 1);
    left += offsetX;
    top += offsetY;
    right += offsetX;
    bottom += offsetY;
    gp4::thiscall_<0x00471250, int>(&file);
    ReleaseString(&path);
    box->Left = left;
    box->Top = top;
    box->Right = right;
    box->Bottom = bottom;
    return box;
}
// The separator and the extension are empty in some cases: the strings then share a buffer, so that the releases
// also meet reference counts above zero. The label file has three captions (two-byte characters up to a one-byte
// newline at an even position, see 0x0047f430); a missing label gives "Bad Label". Every glyph exists: without
// one the size of a line is never written (0x00472ee0). The glyphs are small, so that a scale that fits exists.
#define STRINGS "0x14:u8, 0x18:ptr[0x20]+1:{0:u8{=0,1,0xfd,0xfe,0xff}, 1*0x1f/1:u8{=0x41,0x42,0x43}}, " \
    "0x1c:u32{=0,1,2,5}, 0x20:u32{=0x1f}, 0x24*2/0x10:u8, " \
    "0x28*2/0x10:ptr[0x20]+1:{0:u8{=0,1,0xfd,0xfe,0xff}, 1*0x1f/1:u8{=0x41,0x42,0x43}}, " \
    "0x2c*2/0x10:u32{=0,1,3,8}, 0x30*2/0x10:u32{=0x1f}"
#define FONT "ptr[0x480]:{0x68*0x101/4:ptr[0x20]:{4:f32{=0.0,0.01}, 8:f32{=0.0,0.02}, 0xc:f32{=0.03,0.05,0.1,0.2}, " \
    "0x10:f32{=0.05,0.1,0.3}}}"
#define CAPTION "u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}"
#define LABELS "buf[0x80]:{0*3/0x28:u32{=0x54584554}, " \
    "4:u32{=0x4154535f}, 8:u16{=0x5452}, 10:u8{=0x0a}, 11*8/2:" CAPTION ", 27*13:u8{=0x0a}, " \
    "0x2c:u16{=0x415f}, 0x2e:u8{=0x0a}, 0x2f*10/2:" CAPTION ", 0x43*13:u8{=0x0a}, " \
    "0x54:u16{=0x425f}, 0x56:u8{=0x0a}, 0x57*6/2:" CAPTION ", 0x63*29:u8{=0x0a}}"
GP4_IMPL(0x004ac3d0, FUN_004ac3d0,
    "cdecl(ptr[0x10]:bytes, i32[0..4], ptr[4]:bytes, ptr[4]:bytes, "
    "ptr[0x18]:{0:u32[0..100], 4:u32[0..100], 8:u32{=640,600,480}, 0xc:u32{=480,460,400}}) -> i32; "
    "gfields={0x00a64f38:ptr[0x90]:{0*3/4:" FONT ", 0x10:u32[0..1], " STRINGS "}, 0x00a64f4c:u32[0..2], "
    "0x00a64f44:u32{=640,800}, 0x00a64f48:u32{=480,600}, "
    "0x00a64f58*5/0x230:ptr[0x10]:{0:u32{=0x54584554}, 4:u32{=0x415f,0x425f,0x435f}}, "
    "0x00a6517c*5/0x230:nptr[0x20]:{0*10/1:u8{=0x41,0x20,0x0a,0x62,0}}, "
    "0x00a65180*5/0x230:i32{=-1,-1,0,7,12345,-7}, "
    "0x00a65d44:u32{=0x54584554}, 0x00a65d48:u32{=0x4154535f}, 0x00a65d4c:u32{=0x5452,0x5453}, "
    "0x0063e88c:u8{=0x5c,0,0}, 0x00642bc8:u8{=0x2e,0,0}}; "
    "files={*:" LABELS "}; cases=300; wall=1800")
