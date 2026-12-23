#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

typedef int (__fastcall* FindKeyFn)(Class_005f9e28* self, void* edx, int rewind, const char* key);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Virtual slot 0x48: finds a key in the open mix file and returns its offset, or -1.
static __forceinline int FindKey(Class_005f9e28* self, int rewind, const char* key) {
    return (*(FindKeyFn* const*)self)[0x48 / 4](self, 0, rewind, key);
}

// Reads the one-character flag that follows the key found at `offset`.
static __forceinline bool ReadFlag(Class_005f9e28* self, const char* key, int offset) {
    char text[2];
    gp4::cdecl_<0x004d4720, int>(self->stream_030, (int)strlen(key) + offset, 0);
    gp4::cdecl_<0x004d4790, int>(self->stream_030, text, 1);
    text[1] = 0;
    return gp4::cdecl_<0x005ddbb4, int>(text, 0, 10) == 1;
}

// Loads each fader's and group's mute and solo flags from the open mix file.
// FUNCTION: GP4 0x005affd0
void __fastcall FUN_005affd0(Class_005f9e28* self, void* /*edx*/) {
    char key[20];
    int offset = FindKey(self, 1, "GFader,000,");
    if (offset == -1) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("** MIXFILE ** 'GFader,000,' not found\n");
        return;
    }
    gp4::cdecl_<0x004d4720, int>(self->stream_030, offset, 0);

    for (int i = 0; i < self->columns; i++) {
        gp4::cdecl_<0x005db088, int>(key, "GFader,%03i,Mute,", i);
        offset = FindKey(self, 0, key);
        if (offset == -1) break;
        self->column_pairs_028[i * 2] = ReadFlag(self, key, offset);

        gp4::cdecl_<0x005db088, int>(key, "Solo,");
        offset = FindKey(self, 0, key);
        if (offset == -1) break;
        self->column_pairs_028[i * 2 + 1] = ReadFlag(self, key, offset);
    }

    offset = FindKey(self, 1, "GGroup,000,");
    if (offset == -1) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("** MIXFILE ** 'GGroup,000,' not found\n");
        return;
    }
    gp4::cdecl_<0x004d4720, int>(self->stream_030, offset, 0);

    for (int j = 0; j < self->lines; j++) {
        gp4::cdecl_<0x005db088, int>(key, "GGroup,%03i,Mute,", j);
        offset = FindKey(self, 0, key);
        if (offset == -1) return;
        self->line_pairs_02c[j * 2] = ReadFlag(self, key, offset);

        gp4::cdecl_<0x005db088, int>(key, "Solo,");
        offset = FindKey(self, 0, key);
        if (offset == -1) return;
        self->line_pairs_02c[j * 2 + 1] = ReadFlag(self, key, offset);
    }
}
GP4_IMPL(0x005affd0, FUN_005affd0,
         "thiscall(ptr[0x34]:{0:u32{=0x005f9e28}, 8:i32[-1..3], 0xc:i32[-1..3], 0x28:ptr[8]:bytes, 0x2c:ptr[8]:bytes, 0x30:ptr[0x40]:{0:ptr[0x800]:{0:u32{=0x64614647,0x64614647,0x64614647,0x64614647,0x64614647,0x64614647,0x58585858}, 4:u32{=0x302c7265}, 8:u32{=0x002c3030}, 128:u32{=0x64614647,0x64614647,0x64614647,0x64614647,0x64614647,0x64614647,0x58585858}, 132:u32{=0x302c7265}, 136:u32{=0x4d2c3030}, 140:u32{=0x2c657475}, 256:u8{=0x30,0x31}, 257:u32{=0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x58585858}, 261:u32{=0x0000002c}, 385:u8{=0x30,0x31}, 386:u32{=0x64614647,0x64614647,0x64614647,0x64614647,0x64614647,0x64614647,0x58585858}, 390:u32{=0x302c7265}, 394:u32{=0x4d2c3130}, 398:u32{=0x2c657475}, 514:u8{=0x30,0x31}, 515:u32{=0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x58585858}, 519:u32{=0x0000002c}, 643:u8{=0x30,0x31}, 644:u32{=0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x58585858}, 648:u32{=0x302c7075}, 652:u32{=0x002c3030}, 772:u32{=0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x58585858}, 776:u32{=0x302c7075}, 780:u32{=0x4d2c3030}, 784:u32{=0x2c657475}, 900:u8{=0x30,0x31}, 901:u32{=0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x58585858}, 905:u32{=0x0000002c}, 1029:u8{=0x30,0x31}, 1030:u32{=0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x6f724747,0x58585858}, 1034:u32{=0x302c7075}, 1038:u32{=0x4d2c3130}, 1042:u32{=0x2c657475}, 1158:u8{=0x30,0x31}, 1159:u32{=0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x58585858}, 1163:u32{=0x0000002c}, 1287:u8{=0x30,0x31}}, 4:i32{=1288}, 0xc:u32{=0x100}, 0x10:u32{=0}, 0x18:i32{=0x1000}}}) -> void")
