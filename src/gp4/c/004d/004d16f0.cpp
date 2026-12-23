#include <gp4/gp4.h>

typedef uint32_t(__stdcall* GetDriveTypeA_t)(const char*);
typedef uint32_t(__stdcall* FindFirstFileA_t)(const char*, void*);

static __forceinline char* StringEnd(char* s) {
    while (*s != '\0') {
        ++s;
    }
    return s;
}

// Builds "<letter>:\" from the letter argument and, when the drive is in the mask and is a CD-ROM, looks
// for sound\PC\tk1.st1 on it; on success records the letter at self + 0x70 and returns 1 in al.
// Name: provisional, from gp4-decomp by deoka31.
// FUNCTION: GP4 0x004d16f0
int __fastcall Music_CheckDriveLetterForTk1St1(uint8_t* self, void* /*edx*/, uint32_t drives, int letter,
                                               uint32_t driveBit) {
    char path[0x100];
    uint8_t findData[0x140];
    const char* source = reinterpret_cast<const char*>(&letter);
    int i = 0;
    char ch;
    do {
        ch = source[i];
        path[i] = ch;
        ++i;
    } while (ch != '\0');
    char* end = StringEnd(path);
    *reinterpret_cast<uint16_t*>(end) = GP4_GLOBAL(uint16_t, 0x006602a0);
    end[2] = GP4_GLOBAL(char, 0x006602a2);
    uint32_t result = driveBit;
    if ((drives & driveBit) != 0) {
        result = GP4_IAT(GetDriveTypeA_t, 0x005f0230)(path);
        if (result == 5) {
            end = StringEnd(path);
            *reinterpret_cast<uint32_t*>(end) = GP4_GLOBAL(uint32_t, 0x0066028c);
            *reinterpret_cast<uint32_t*>(end + 4) = GP4_GLOBAL(uint32_t, 0x00660290);
            *reinterpret_cast<uint32_t*>(end + 8) = GP4_GLOBAL(uint32_t, 0x00660294);
            *reinterpret_cast<uint32_t*>(end + 0xc) = GP4_GLOBAL(uint32_t, 0x00660298);
            end[0x10] = GP4_GLOBAL(char, 0x0066029c);
            result = GP4_IAT(FindFirstFileA_t, 0x005f0234)(path, findData);
            if (result != 0xffffffffu) {
                self[0x70] = static_cast<uint8_t>(letter);
                return static_cast<int>((result & 0xffffff00u) | 1u);
            }
        }
    }
    return static_cast<int>(result & 0xffffff00u);
}
GP4_IMPL(0x004d16f0, Music_CheckDriveLetterForTk1St1,
         "thiscall(ptr[0x80]:bytes, u32, u32{=65,66,67,80,81,82,83,84,0x4443}, u32{1,2,4,0x8000,0x10000,0x20000,0x40000,0x80000}) -> i32")
