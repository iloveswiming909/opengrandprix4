#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

// Writes a formatted line to the open mix file.
static __forceinline void WriteText(Class_005f9e28* self, const char* text) {
    gp4::cdecl_<0x004d47b0, int>(self->stream_030, text, (int)strlen(text));
}

// Writes one group entry of a row to the mix file: group index, volume, sub-group, mute and solo.
// FUNCTION: GP4 0x005af700
void __fastcall FUN_005af700(Class_005f9e28* self, void* /*edx*/, int row, int line) {
    const uint8_t* entry = self->rows_020[row].lines_04 + line * 4;
    char text[100];
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed1d0), line);
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed19c), (entry[0] * 10) / 2);
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed1bc), (int)(int8_t)entry[1]);
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed160), (int)entry[2], (int)entry[3]);
    WriteText(self, text);
}
GP4_IMPL(0x005af700, FUN_005af700, "thiscall(ptr[0x40]:{0x20:ptr[0x40]:{4:ptr[0x40]:bytes, 0x14:ptr[0x40]:bytes, 0x24:ptr[0x40]:bytes, 0x34:ptr[0x40]:bytes}, 0x30:u32{=0x9edc80}}, i32[0..3], i32[0..15]) -> void")
