#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

// Writes a formatted line to the open mix file.
static __forceinline void WriteText(Class_005f9e28* self, const char* text) {
    gp4::cdecl_<0x004d47b0, int>(self->stream_030, text, (int)strlen(text));
}

// Writes "%s;\n" for an entry's name, or the empty form when it has none.
static __forceinline void WriteName(Class_005f9e28* self, char* text, const uint32_t* name) {
    if (name) {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed3d4), name);
    } else {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed3dc));
    }
    WriteText(self, text);
}

// Writes the ***NAMES*** section of the mix file: the fader, group and row names.
// FUNCTION: GP4 0x005afd40
void __fastcall FUN_005afd40(Class_005f9e28* self, void* /*edx*/) {
    char text[100];
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed3e0));
    WriteText(self, text);

    for (int i = 0; i < self->columns; i++) {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed330), i);
        WriteText(self, text);
        WriteName(self, text, self->lists_024->columns_00[i]);
    }
    for (int j = 0; j < self->lines; j++) {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed324), j);
        WriteText(self, text);
        WriteName(self, text, self->lists_024->lines_04[j]);
    }
    for (int k = 0; k < self->rows; k++) {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed318), k);
        WriteText(self, text);
        WriteName(self, text, self->lists_024->rows_08[k]);
    }

    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0063e31c));
    WriteText(self, text);
}
GP4_IMPL(0x005afd40, FUN_005afd40, "thiscall(ptr[0x40]:{8:i32[0..3], 0xc:i32[0..3], 0x14:i32[0..3], 0x24:ptr[0x10]:{0:ptr[0x14]:{0*4/4:nptr[0x20]:{0:u32{=0x41424344,0x00414243,0x4241,0}}}, 4:ptr[0x14]:{0*4/4:nptr[0x20]:{0:u32{=0x41424344,0x00414243,0x4241,0}}}, 8:ptr[0x14]:{0*4/4:nptr[0x20]:{0:u32{=0x41424344,0x00414243,0x4241,0}}}}, 0x30:u32{=0x9edc80}}) -> void")
