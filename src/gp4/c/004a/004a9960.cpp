#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* memory);

#pragma pack(push, 1)
// Header of a run-length packed JAM. The first four bytes are the packer's own; the unpacked file starts
// with the JAM header itself.
struct PackedJam {
    uint16_t Magic;         // +0x00, 0x967f = packed
    uint16_t Unknown02;
    uint16_t PictureCount;  // +0x04
    uint16_t SheetBlocks;   // +0x06, the sheet's size in units of 0x200 bytes
    uint8_t Codes[1];       // +0x08
};
#pragma pack(pop)

#define g_JamPath GP4_ARRAY(char, 0x00a60678)

static const uint16_t kPackedMagic = 0x967f;

static inline void CopyText(char* target, const char* source) {
    char c;
    do {
        c = *source++;
        *target++ = c;
    } while (c != '\0');
}

static inline char* FindEnd(char* text) {
    while (*text != '\0') {
        text++;
    }
    return text;
}

static inline void* AllocateBlock(int32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

// Unpacks into a new heap block: a code above 0x80 is followed by (code - 0x80) literal words, any other
// code repeats the next word.
static __declspec(noinline) uint8_t* Unpack(const PackedJam* packed) {
    const int32_t size = (packed->SheetBlocks * 16 + packed->PictureCount) * 32 + 4;
    uint8_t* unpacked = static_cast<uint8_t*>(AllocateBlock(size + 2));
    const uint8_t* source = reinterpret_cast<const uint8_t*>(&packed->PictureCount);
    uint8_t* target = unpacked;
    for (int i = 0; i < 4; i++) {
        *target++ = *source++;
    }
    for (int32_t done = 4; done < size;) {
        const uint8_t code = *source++;
        if (code > 0x80) {
            const int words = code - 0x80;
            done += words * 2;
            for (int i = 0; i < words; i++) {
                *target++ = *source++;
                *target++ = *source++;
            }
        } else {
            done += code * 2;
            for (int i = 0; i < code; i++) {
                *target++ = source[0];
                *target++ = source[1];
            }
            source += 2;
        }
    }
    return unpacked;
}

// Writes the high-colour sheet's path for a JAM name to g_JamPath: "gp3jams\..." becomes "gp3jamsh\..." and
// "gamejips\....jip" becomes "gp3jamsh\main\....jam". Returns false when the name is of neither kind.
static __declspec(noinline) bool BuildHiColourPath(const char* name) {
    char lower[256];
    CopyText(lower, name);
    gp4::cdecl_<0x0046f430, void>(lower);

    if (gp4::cdecl_<0x005db400, const char*>(name, GP4_ARRAY(const char, 0x0064b0d0)) != nullptr) {   // "gp3jams"
        CopyText(g_JamPath, GP4_ARRAY(const char, 0x0064b0c4));   // "gp3jamsh\"
    } else {
        if (gp4::cdecl_<0x005db400, const char*>(name, GP4_ARRAY(const char, 0x0064b0b8)) == nullptr) {   // "gamejips"
            return false;
        }
        CopyText(g_JamPath, GP4_ARRAY(const char, 0x0064b0a8));   // "gp3jamsh\main\"
        char* extension = FindEnd(lower) - 3;
        extension[0] = 'j';
        extension[1] = 'a';
        extension[2] = 'm';
    }
    const char* separator = lower;
    while (*separator != '\\' && *separator != '\0') {
        separator++;
    }
    CopyText(FindEnd(g_JamPath), separator + 1);
    return true;
}

// Loads the high-colour version of a JAM picture sheet and unpacks it when it is run-length packed.
// Returns the heap block, or null when the name has no such version or the file does not open.
// FUNCTION: GP4 0x004a9960
uint8_t* __cdecl Jam_LoadHiColourFile(const char* name) {
    if (!BuildHiColourPath(name)) {
        return nullptr;
    }

    void* file = gp4::stdcall_<0x0046b1a0, void*>(gp4::stdcall_<0x0046b070, const char*>(g_JamPath),
                                                  GP4_ARRAY(const char, 0x0063ea60));   // "rb"
    if (file == nullptr) {
        return nullptr;
    }
    gp4::cdecl_<0x005dcb47, int>(file, 0, 2);
    const int32_t fileSize = gp4::cdecl_<0x005dcc00, int32_t>(file) + 2;
    PackedJam* packed = static_cast<PackedJam*>(AllocateBlock(fileSize));
    gp4::cdecl_<0x005dd922, void>(file);
    gp4::cdecl_<0x005dc726, uint32_t>(packed, 1, fileSize, file);
    gp4::cdecl_<0x005dc52c, int>(file);
    if (packed->Magic != kPackedMagic) {
        return reinterpret_cast<uint8_t*>(packed);
    }

    uint8_t* unpacked = Unpack(packed);
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, packed);
    return unpacked;
}
// Names: "gp3jams\ab.jam" / "gamejips\xy.jip" style, one of neither kind. Files: units of 4 literal words and
// a run, one in three without the packed mark.
GP4_IMPL(0x004a9960, Jam_LoadHiColourFile,
    "cdecl(ptr[0x40]:{0:u32{=0x6a337067,0x6a337067,0x656d6167}, 4:u32{=0x5c736d61,0x5c736d61,0x7370696a}, "
    "8:u32{=0x625c615c,0x6d616a5c,0x4241785c}, 0xc:u32{=0x00786574,0x0070696a,0}, 0x10:u32{=0}}) -> i32; "
    "gfields={0x00a05c28:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}}; "
    "files={*:buf[0x2000]:{*bytes, 0:u16{=0x967f,0x967f,0x1234}, 4:u16{=0,1,2,7,20}, 6:u16{=0,0,1,2}, "
    "8*600/12:u8{=0x84}, 0x11*600/12:u8{=0,1,5,12,12,12,20,0x80}}}")
