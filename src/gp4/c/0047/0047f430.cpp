#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* memory);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

const int kMessageFont = 2;
const int kReadUnicodeText = 0x43;
const uint32_t kYellow = 0xffff00;
const uint32_t kDarkGrey = 0x303030;

#pragma pack(push, 1)
struct LabelText {                    // a caption found in the label file, copied to the heap
    uint16_t* Text00;
};

struct LabelFile_0047f430 {           // file object of 0x00471110
    uint8_t Failed00;
    uint8_t Unknown01[0x13];
};

// The messages over the picture ("sky messages").
struct GP4SkyText {
    uint32_t Vtable00;
    uint8_t Unknown04[0x2c];
    int32_t Unknown30;
    void* FontManager34;
    LabelText* Paused38;
    LabelText* AutoOn3c;
    LabelText* AutoOff40;
    LabelText* Auto44;
    LabelText* NetworkEscape48;
    LabelText* WaitPause4c;
    LabelText* PauseRequest50;
    LabelText* PoleSplitTime54;
    LabelText* PoleLapTime58;
    LabelText* RidingWith5c;
    LabelText* View60;
    LabelText* FastLap64;
    LabelText* IsOut68;
    LabelText* RaceWon6c;
    LabelText* InPits70;
    LabelText* Occupy74;
    LabelText* QuickLapsOver78;
    LabelText* RaceOver7c;
    LabelText* FreeOver80;
    LabelText* PreQualifyingOver84;
    LabelText* QualifyingOver88;
    uint32_t Unknown8c;
};
#pragma pack(pop)
static_assert(sizeof(GP4SkyText) == 0x90, "size");

#define VTBL_GP4SkyText 0x005f0818
#define DAT_005f08e4 GP4_GLOBAL(const float, 0x005f08e4)
#define g_nScreenWidth GP4_GLOBAL(uint32_t, 0x00ae6620)
#define g_nScreenHeight GP4_GLOBAL(uint32_t, 0x00ae6624)
#define STR_BACKSLASH GP4_ARRAY(const char, 0x0063e88c)
#define STR_OPEN_MODE GP4_ARRAY(const char, 0x00642984)
#define STR_UNI GP4_ARRAY(const char, 0x00642bc8)
#define STR_OPEN_FAILED GP4_ARRAY(const char, 0x006437e8)

// Drops one reference to the string's buffer (count byte at data[-1]) and frees the last one.
static __forceinline void ReleaseString(CountedString& text) { gp4::thiscall_<0x00471df0, int>(&text, 1); }

static __forceinline LabelText* NewLabelText(GetProcessHeap_t getHeap, HeapAlloc_t heapAlloc,
                                             LabelFile_0047f430* file, const char* label) {
    void* memory = heapAlloc(getHeap(), 0, sizeof(LabelText));
    return memory != nullptr ? gp4::thiscall_<0x00481660, LabelText*>(memory, file, label) : nullptr;
}

// Sets up the font of the messages over the picture and reads their texts from the language's label file
// "<folder>\<name>.uni". Name: provisional (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0047f430
GP4SkyText* __fastcall CGP4SkyText_Ctor(GP4SkyText* self, void* /*edx*/, int32_t unknown30, void* fontManager) {
    gp4::thiscall_<0x0046bba0, int>(self);
    self->Vtable00 = VTBL_GP4SkyText;
    self->Unknown30 = unknown30;
    self->FontManager34 = fontManager;
    self->Unknown8c = 0;

    const uint32_t width = g_nScreenWidth;
    const uint32_t height = g_nScreenHeight;
    float wideScale = 0.0f;           // for two screens side by side
    if (width / height >= 2) {
        wideScale = static_cast<float>(static_cast<double>(width) * DAT_005f08e4 / static_cast<int32_t>(height));
    }
    gp4::thiscall_<0x00477980, void>(fontManager, kMessageFont, 1.4f, wideScale);
    gp4::thiscall_<0x004779a0, void>(self->FontManager34, kMessageFont, 1);
    gp4::thiscall_<0x004778a0, void>(self->FontManager34, kMessageFont, kYellow);
    gp4::thiscall_<0x004779e0, void>(self->FontManager34, kMessageFont, kDarkGrey);
    gp4::thiscall_<0x00477a20, void>(self->FontManager34, kMessageFont, 0x50);
    gp4::thiscall_<0x00477a40, int>(self->FontManager34, kMessageFont, 1);

    CountedString fileName;
    CountedString folder;
    CountedString folderSlash;
    CountedString pathStem;
    CountedString path;
    const CountedString* name = gp4::thiscall_<0x00476450, CountedString*>(self->FontManager34, &fileName);
    CountedString* text = gp4::thiscall_<0x00476320, CountedString*>(self->FontManager34, &folder);
    text = gp4::cdecl_<0x00475cf0, CountedString*>(&folderSlash, text, STR_BACKSLASH);
    text = gp4::cdecl_<0x00475e20, CountedString*>(&pathStem, text, name);
    gp4::cdecl_<0x00475cf0, CountedString*>(&path, text, STR_UNI);
    ReleaseString(pathStem);
    ReleaseString(folderSlash);
    ReleaseString(folder);
    ReleaseString(fileName);

    // The file object takes both strings by value and releases them itself.
    LabelFile_0047f430 file;
    CountedString openMode;
    CountedString pathCopy;
    uint8_t allocator;
    gp4::thiscall_<0x00471ce0, int>(&openMode, STR_OPEN_MODE, &allocator);
    gp4::thiscall_<0x00477bb0, int>(&pathCopy, &path);
    gp4::thiscall_<0x00471110, int>(&file, pathCopy, openMode, kReadUnicodeText);
    if (!gp4::thiscall_<0x004712c0, uint8_t>(&file)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(STR_OPEN_FAILED);
        gp4::thiscall_<0x00471250, int>(&file);
        ReleaseString(path);
        return self;
    }

    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
#define NEW_LABEL_TEXT(address) NewLabelText(getHeap, heapAlloc, &file, GP4_ARRAY(const char, address))
    self->Paused38 = NEW_LABEL_TEXT(0x006437d4);             // "TEXT_SKYMESS_PAUSED"
    self->AutoOn3c = NEW_LABEL_TEXT(0x006437bc);             // "TEXT_SKYMESS_AUTO_ON"
    self->AutoOff40 = NEW_LABEL_TEXT(0x006437a4);            // "TEXT_SKYMESS_AUTO_OFF"
    self->Auto44 = NEW_LABEL_TEXT(0x00643790);               // "TEXT_SKYMESS_AUTO"
    self->NetworkEscape48 = NEW_LABEL_TEXT(0x00643774);      // "TEXT_SKYMESS_NETWORK_ESCAPE"
    self->WaitPause4c = NEW_LABEL_TEXT(0x0064375c);          // "TEXT_SKYMESS_WAIT_PAUSE"
    self->PauseRequest50 = NEW_LABEL_TEXT(0x00643744);       // "TEXT_SKYMESS_PAUSE_REQ"
    self->PoleSplitTime54 = NEW_LABEL_TEXT(0x00643728);      // "TEXT_MESS_POLE_SPLIT_TIME"
    self->PoleLapTime58 = NEW_LABEL_TEXT(0x00643710);        // "TEXT_MESS_POLE_LAPTIME"
    self->RidingWith5c = NEW_LABEL_TEXT(0x006436f8);         // "TEXT_MESS_RIDING_WITH"
    self->View60 = NEW_LABEL_TEXT(0x006436e8);               // "TEXT_MESS_VIEW"
    self->FastLap64 = NEW_LABEL_TEXT(0x006436d4);            // "TEXT_MESS_FASTLAP"
    self->IsOut68 = NEW_LABEL_TEXT(0x006436c0);              // "TEXT_MESS_IS_OUT"
    self->RaceWon6c = NEW_LABEL_TEXT(0x006436ac);            // "TEXT_MESS_RACE_WON"
    self->InPits70 = NEW_LABEL_TEXT(0x00643698);             // "TEXT_MESS_INPITS"
    self->Occupy74 = NEW_LABEL_TEXT(0x00643684);             // "TEXT_MESS_OCCUPY"
    self->QuickLapsOver78 = NEW_LABEL_TEXT(0x00643668);      // "TEXT_SKYMESS_QUICKLAPS_OVER"
    self->RaceOver7c = NEW_LABEL_TEXT(0x00643650);           // "TEXT_SKYMESS_RACEOVER"
    self->FreeOver80 = NEW_LABEL_TEXT(0x00643638);           // "TEXT_SKYMESS_FREE_OVER"
    self->PreQualifyingOver84 = NEW_LABEL_TEXT(0x00643620);  // "TEXT_SKYMESS_PRE_OVER"
    self->QualifyingOver88 = NEW_LABEL_TEXT(0x00643608);     // "TEXT_SKYMESS_QUAL_OVER"
#undef NEW_LABEL_TEXT

    gp4::thiscall_<0x00471330, void>(&file);
    gp4::thiscall_<0x00471250, int>(&file);
    if (path.data != nullptr) {
        uint8_t* block = path.data - 1;
        const uint8_t count = *block;
        if (count != 0 && count != 0xff) {
            *block = static_cast<uint8_t>(count - 1);
        } else {
            GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, block);
        }
    }
    return self;
}
GP4_IMPL(0x0047f430, CGP4SkyText_Ctor,
         "thiscall(ptr[0x98]:bytes, i32, ptr[0x90]:{0*3/4:ptr[0xb30]:bytes, 0x10:u32[0..5], "
         "0x18*7/0x10:ptr[0x20]+1:{0:u8{=0,1,0xfd,0xfe,0xff}, 1*0x1f/1:u8{=0x41,0x42,0x43}}, "
         "0x1c*7/0x10:u32{=0,1,2,3,5,8}, 0x20*7/0x10:u32{=0x1f}}) -> u32; "
         "gfields={0x00ae6620:u32{=0x280,0x500,0x640,0xa00,0xc00}, 0x00ae6624:u32{=0x1e0,0x258,0x300,0x400}}; "
         // Six records of 0x28 bytes: a label line, then its caption as two-byte characters up to a one-byte
         // newline at an even position (0x00471890 overruns its caller's buffer without one).
         "files={*.uni:buf[0xf0]:{0*6/0x28:u32{=0x54584554,0x54584554,0x54584554,0x54584541}, "
         "4*3/0x28:u32{=0x594b535f}, 8*3/0x28:u32{=0x5353454d}, 0x7c*3/0x28:u32{=0x53454d5f}, "
         "0xc:u32{=0x5541505f}, 0x10:u32{=0x0a444553}, "
         "0x14*6/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x20*8:u8{=0x0a}, "
         "0x34:u32{=0x5455415f}, 0x38:u32{=0x4e4f5f4f}, 0x3c:u8{=0x0a}, "
         "0x3d*6/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x49*7:u8{=0x0a}, "
         "0x5c:u32{=0x5455415f}, 0x60:u16{=0x0a4f}, "
         "0x62*7/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x70*8:u8{=0x0a}, "
         "0x80:u32{=0x49565f53}, 0x84:u16{=0x5745}, 0x86:u8{=0x0a}, "
         "0x87*8/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0x97*9:u8{=0x0a}, "
         "0xa8:u32{=0x4e495f53}, 0xac:u32{=0x53544950}, 0xb0:u8{=0x0a}, "
         "0xb1*8/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0xc1*7:u8{=0x0a}, "
         "0xd0:u32{=0x41525f53}, 0xd4:u32{=0x575f4543}, 0xd8:u16{=0x4e4f}, 0xda:u8{=0x0a}, "
         "0xdb*7/2:u8{=0x41,0x62,0x7c,0x20,0x31,0x33,0x0a}, 0xe9*7:u8{=0x0a}}}; "
         "allocfail=4#24; cases=300; wall=1800")
