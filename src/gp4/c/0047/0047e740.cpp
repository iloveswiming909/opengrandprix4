// Four blocks are waived as dead (specs/coverage_waivers.tsv).
#include <gp4/gp4.h>
#include <gp4/types/GP4ScreenPosObject.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
// The 16-byte counted string: the byte just before Data is its reference count.
struct String_0047e740 {
    uint8_t Allocator;
    uint8_t Unknown01[3];
    char* Data;
    uint32_t Length;
    uint32_t Capacity;
};
struct StringArgument_0047e740 {    // the same string, handed over by value
    uint32_t Words[4];
};
struct FileWrapper_0047e740 {       // GP4FileWrapper
    uint8_t Failed;                 // set by a read that failed or met the end of the file
    uint8_t Unknown01[0x13];
};
#pragma pack(pop)

static __forceinline void ReleaseString(char* data) {
    if (data != nullptr) {
        uint8_t* references = (uint8_t*)data - 1;
        if (*references != 0 && *references != 0xff) {
            --*references;
        } else {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, references);
        }
    }
}

static bool ReadLine(FileWrapper_0047e740* file, String_0047e740* line) {
    return *gp4::thiscall_<0x00471b00, const uint8_t*>(file, line) == 0;
}

static bool ReadNumber(FileWrapper_0047e740* file, void* out) {
    return *gp4::thiscall_<0x00471ac0, const uint8_t*>(file, out) == 0;
}

static bool SameBytes(const char* a, const char* b, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

// Loads the object's position from a text file: builds the object's label (its number followed by the string at
// +0x04), reads lines until one equals the label, then takes the two numbers after it. Both stay 0 when the label
// or a number is missing. Returns false only when the file does not open.
// FUNCTION: GP4 0x0047e740
uint8_t __fastcall GP4ScreenPosObject_Load(GP4ScreenPosObject* self, void* /*edx*/, const void* path) {
    uint8_t allocator;
    StringArgument_0047e740 mode;
    gp4::thiscall_<0x00471ce0, int>(&mode, GP4_ARRAY(const char, 0x00642984), &allocator);  // CountedString_Assign
    StringArgument_0047e740 name;
    gp4::thiscall_<0x00477bb0, int>(&name, path);           // AnsiStr_CopyAssign
    FileWrapper_0047e740 file;
    gp4::thiscall_<0x00471110, int>(&file, name.Words[0], name.Words[1], name.Words[2], name.Words[3],
                                    mode.Words[0], mode.Words[1], mode.Words[2], mode.Words[3],
                                    0x43);                  // GP4FileWrapper_ctor
    if (!gp4::thiscall_<0x004712c0, uint8_t>(&file)) {      // GP4FileWrapper_OpenIfNeeded
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00643554));
        gp4::thiscall_<0x00471250, int>(&file);             // GP4FileWrapper_Close
        return false;
    }

    char number[12];
    gp4::cdecl_<0x005db088, int>(number, GP4_ARRAY(const char, 0x00642998), self->field_014);   // sprintf "%d"
    String_0047e740 joined;
    const String_0047e740* label = gp4::cdecl_<0x0047eb10, String_0047e740*>(&joined, number, &self->field_004);
    gp4::thiscall_<0x00475850, int>(&self->field_0a0, label, 0, -1);    // AnsiStr_AssignSubstr
    ReleaseString(joined.Data);

    uint32_t* first = (uint32_t*)&self->field_0b8;
    uint32_t* second = (uint32_t*)&self->field_0bc;
    *first = 0;
    *second = 0;
    String_0047e740 line = {};
    gp4::thiscall_<0x004712a0, int>(&file);                 // rewind

    while (ReadLine(&file, &line)) {
        const char* wanted = (const char*)self->field_0a0.data;
        const uint32_t wantedLength = self->field_0a0.field_08;
        if (wanted == nullptr) {
            wanted = GP4_ARRAY(const char, 0x005f07d4);     // ""
        }
        const uint32_t common = line.Length < wantedLength ? line.Length : wantedLength;
        if (SameBytes(line.Data, wanted, common) && line.Length == wantedLength) {
            if (ReadNumber(&file, first)) {
                ReadNumber(&file, second);
            }
            break;
        }
    }
    if (file.Failed) {
        *first = 0;
        *second = 0;
    }
    gp4::thiscall_<0x00471330, void>(&file);                // closes the stream
    ReleaseString(line.Data);
    gp4::thiscall_<0x00471250, int>(&file);                 // GP4FileWrapper_Close
    return true;
}
// The file: records of a label line ("0A".."2B") and a line with two numbers, some of them no numbers at all.
// The object's string is "A", "A\n" or "A\nB" (or with B): only the second gives a label that is a whole line.
GP4_IMPL(0x0047e740, GP4ScreenPosObject_Load,
    "thiscall(ptr[0x100]:{*bytes, 8:ptr[0x20]+1:{0:u8{=0,1,0xff}, 1:u8{=0x41,0x42}, 2:u8{=0x0a}, 3:u8{=0x42}}, "
    "0xc:u32{=2,2,2,2,1,3}, 0x10:u32{=0x1f}, 0x14:u32[0..2], "
    "0xa4:nptr[0x20]+1:{0:u8{=0,1,2,0xff}}, 0xa8:u32{=0}, 0xac:u32{=0x1f}}, "
    "ptr[0x10]:{4:ptr[0x20]+1:{0:u8{=0,1,2,0xff}, 1*8/1:u8[0x61..0x7a]}, 8:u32[1..8], 0xc:u32{=0x1f}}) -> u8; "
    "files={a*:empty, *:buf[0x80]:{0*8/16:u8{=0x30,0x31,0x32}, 1*8/16:u8{=0x41,0x42}, 2*8/16:u8{=0x0a}, "
    "3*8/16:u8{=0x31,0x32,0x33,0x34,0x2d,0x78}, 4*8/16:u8[0x30..0x39], 5*8/16:u8{=0x30,0x35,0x2e}, "
    "6*8/16:u8[0x30..0x39], 7*8/16:u8[0x30..0x39], 8*8/16:u8{=0x20,0x0a}, "
    "9*8/16:u8{=0x31,0x32,0x33,0x34,0x2d,0x78}, 10*8/16:u8[0x30..0x39], 11*8/16:u8{=0x30,0x35,0x2e}, "
    "12*8/16:u8[0x30..0x39], 13*8/16:u8[0x30..0x39], 14*8/16:u8{=0x20}, 15*8/16:u8{=0x0a}}}")
