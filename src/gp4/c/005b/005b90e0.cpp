#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct MenuTextEntry_005b90e0 {
    uint16_t* Text00;
    int32_t Key04;
    int32_t Length08;
    uint8_t IsAdded0c;  // added by the game, not by a file: kept when the language changes
    uint8_t Unknown0d[3];
    MenuTextEntry_005b90e0* Next10;
};
struct MenuTextTable_005b90e0 {
    MenuTextEntry_005b90e0* First00;
    MenuTextEntry_005b90e0* Kept04;  // the entries 0x005b8e10 has kept
    int32_t LastKey08;
    uint8_t Unknown0c[0x40];
    MenuTextEntry_005b90e0* Entries4c[0x1000];
    int32_t EntryCount404c;
    int32_t FirstFree4050;
};
#pragma pack(pop)

static_assert(sizeof(MenuTextEntry_005b90e0) == 0x14, "text entry size");
static_assert(sizeof(MenuTextTable_005b90e0) == 0x4054, "text table size");

#define DAT_009ed5d4 GP4_GLOBAL(const char*, 0x009ed5d4)  // the menu folder
#define DAT_00b471c0 GP4_GLOBAL(const char*, 0x00b471c0)  // the menu's name
#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static __forceinline void Read(void* dest, int32_t size, int32_t stream) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, size, 1, stream);  // Stream_ReadBuffer
}

static __forceinline bool IsAtEnd(int32_t stream) {
    return gp4::cdecl_<0x005c29a0, int32_t>(stream) != 0;
}

// Reads a decimal number up to the space after it. Returns false, without a number, at the end of the file.
static __forceinline bool ReadKey(int32_t stream, int32_t* key) {
    char digits[16] = {};
    char* out = digits;
    uint16_t character = '1';
    do {
        Read(&character, 2, stream);
        *out++ = static_cast<char>(character);
        if (IsAtEnd(stream)) {
            return false;
        }
    } while (character != ' ');
    *key = gp4::cdecl_<0x005dc0b2, int32_t>(static_cast<const char*>(digits));  // atoi
    return true;
}

// Loads the texts of a language from "<menu folder><menu>_<language>.gps" into the table: a version, then for
// each text its key, a space, the 16-bit characters up to 0x15 and a line end. Files before version 0x420 have
// a key only at their start, so every text replaces the one before it in the table. The entries kept from the
// last language are then put in front of the new ones. Returns 0 when the file cannot be opened, else 1 in al
// (the upper bits hold those of the first free key, as the original leaves them).
// FUNCTION: GP4 0x005b90e0
uint32_t __fastcall MenuNameTable_LoadFile(MenuTextTable_005b90e0* self, void* /*edx*/, const char* language) {
    MenuTextEntry_005b90e0* lastKept = nullptr;
    if (self->Kept04 != nullptr) {
        lastKept = self->Kept04;
        while (lastKept->Next10 != nullptr) {
            lastKept = lastKept->Next10;
        }
    } else {
        self->LastKey08 = 0;
    }

    char path[0x100];
    strcpy(path, DAT_009ed5d4);
    strcat(path, DAT_00b471c0);
    strcat(path, GP4_ARRAY(const char, 0x009ed638));  // "_"
    strcat(path, language);
    strcat(path, GP4_ARRAY(const char, 0x009ed630));  // ".gps"
    const int32_t stream = gp4::cdecl_<0x005c27a0, int32_t>(static_cast<const char*>(path),
                                                           GP4_ARRAY(const char, 0x0063ea60));
    if (stream == 0) {
        return 0;
    }

    uint32_t version = 0;  // not used
    Read(&version, g_nMenuGpm_FileVersion >= 0x430 ? 2 : 4, stream);

    uint16_t text[0x7e80];
    uint16_t character = 0;
    int32_t key = 0;
    bool hasKey = ReadKey(stream, &key);
    while (!IsAtEnd(stream) && hasKey) {
        if (key > self->LastKey08) {
            self->LastKey08 = key;
        }
        if (g_nMenuGpm_FileVersion < 0x420) {
            Read(&character, 2, stream);
        }
        Read(&character, 2, stream);

        int32_t length = 0;
        for (;;) {
            Read(&character, 2, stream);
            if (character == 0x15) {
                break;
            }
            if (character == '\r') {
                text[length] = '\n';
                Read(&character, 2, stream);  // the line feed
            } else {
                text[length] = character;
            }
            length++;
        }
        text[length] = 0;

        MenuTextEntry_005b90e0* entry = gp4::cdecl_<0x00446a40, MenuTextEntry_005b90e0*>(sizeof(MenuTextEntry_005b90e0));
        if (entry != nullptr) {
            entry = gp4::thiscall_<0x005b8bb0, MenuTextEntry_005b90e0*>(entry);
        }
        gp4::thiscall_<0x005b8be0, void>(entry, key, static_cast<const uint16_t*>(text), length);
        entry->IsAdded0c = 0;
        entry->Next10 = self->First00;
        self->First00 = entry;
        self->Entries4c[key] = entry;

        if (g_nMenuGpm_FileVersion >= 0x420) {
            Read(&character, 2, stream);
            Read(&character, 2, stream);
            hasKey = ReadKey(stream, &key);
        }
    }
    gp4::cdecl_<0x005c2940, int32_t>(stream);

    self->EntryCount404c = self->LastKey08 + 1;
    if (self->Kept04 != nullptr) {
        lastKept->Next10 = self->First00;
        self->First00 = self->Kept04;
        self->Kept04 = nullptr;
    }
    uint32_t firstFree = 0;
    self->FirstFree4050 = 1;
    if (self->Entries4c[1] != nullptr) {
        do {
            firstFree = ++self->FirstFree4050;
        } while (self->Entries4c[firstFree] != nullptr);
    }
    return (firstFree & 0xffffff00u) | 1u;
}
// Each file holds 16-bit characters. In the longest one the version is followed by the key "1" (or "01", as
// versions from 0x430 on read one word less before it), a text with a line end, two words, a second key and a
// last text; before version 0x420 the second key is part of the second text. Names with E have a file that
// ends in its first key, names with Z an empty one.
#define LETTER "u16{=0x41,0x62,0x37,0xe9}"
#define KEPT "0:u32, 4:u32, 8:u32, 0xc:u8{=1}"
GP4_IMPL(0x005b90e0, MenuNameTable_LoadFile,
    "thiscall(ptr[0x4060]:{0:u32, 4:nptr[0x20]:{" KEPT ", 0x10:nptr[0x20]:{" KEPT ", 0x10:nptr[0x20]:{" KEPT "}}}, "
    "8:i32[-3..20], 0x4c*0x140/4:u32{=1}, 0x50:u32{=0,1}, 0x58:u32{=0,1,1}, 0x60:u32{=0,1,1}, 0x404c:u32, 0x4050:u32}, "
    "ptr[0x10]:{0:u8{=0x41,0x41,0x41,0x41,0x45,0x5a}, 1:u8{=0,0x41}}) -> i32; "
    "gfields={0x00b2ec24:i32{=0x41f,0x420,0x42f,0x430,0x44c}, 0x009ed5d4:ptr[0x10]:{0:u8{=0,0x43}, 1:u8{=0x5c}}, "
    "0x00b471c0:ptr[0x10]:{0:u8{=0,0x4d}}}; "
    "files={*Z*.gps!:empty, *E*.gps!:buf[6]:{0*2/2:u16, 4:u16{=0x31,0x20}}, "
    "*!:buf[0x2e]:{0:u16, 2:u16{=0x30}, 4:u16{=0x31}, 6:u16{=0x20}, 8*5/2:" LETTER
    ", 0x12:u16{=0x0d}, 0x14:u16{=0x0a}, 0x16:" LETTER ", 0x18:u16{=0x15}, 0x1a*2/2:" LETTER
    ", 0x1e:u16{=0x31,0x32,0x33}, 0x20:u16{=0x20,0x35}, 0x22:u16{=0x20}, 0x24*4/2:" LETTER ", 0x2c:u16{=0x15}}}")
