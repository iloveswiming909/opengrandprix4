#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

// Writes a formatted line to the open mix file.
static __forceinline void WriteText(Class_005f9e28* self, const char* text) {
    gp4::cdecl_<0x004d47b0, int>(self->stream_030, text, (int)strlen(text));
}

// Writes the ***MIXER*** header section of the mix file: the table sizes and the global mute/solo.
// FUNCTION: GP4 0x005afc40
void __fastcall FUN_005afc40(Class_005f9e28* self, void* /*edx*/) {
    char text[100];
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed3c4));
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed3b0), self->columns);
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed39c), self->lines);
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed388), self->row_bytes);
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed370), self->field_004);
    WriteText(self, text);
}
GP4_IMPL(0x005afc40, FUN_005afc40, "thiscall(ptr[0x40]:{4:i32[-5..200], 8:i32[0..999], 0xc:i32[0..99], 0x10:i32[0..99], 0x30:u32{=0x9edc80}}) -> void")
