#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

// Appends a formatted piece of text to the open mix file.
static __forceinline void WriteText(Class_005f9e28* self, const char* text) {
    gp4::cdecl_<0x004d47b0, unsigned int>(self->stream_030, text, (int)strlen(text));
}

// Saves each fader's and group's mute and solo flags to the open mix file, then a padding block.
// FUNCTION: GP4 0x005b0250
void __fastcall FUN_005b0250(Class_005f9e28* self, void* /*edx*/) {
    char text[100];

    gp4::cdecl_<0x005db088, int>(text, "***GLOBAL***\n");
    WriteText(self, text);

    for (int i = 0; i < self->columns; i++) {
        gp4::cdecl_<0x005db088, int>(text, "GFader,%03i,Mute,", i);
        WriteText(self, text);
        gp4::cdecl_<0x005db088, int>(text, "%i,", self->column_pairs_028[i * 2]);
        WriteText(self, text);
        gp4::cdecl_<0x005db088, int>(text, "Solo,", i);
        WriteText(self, text);
        gp4::cdecl_<0x005db088, int>(text, "%i;\n", self->column_pairs_028[i * 2 + 1]);
        WriteText(self, text);
    }

    for (int j = 0; j < self->lines; j++) {
        gp4::cdecl_<0x005db088, int>(text, "GGroup,%03i,Mute,", j);
        WriteText(self, text);
        gp4::cdecl_<0x005db088, int>(text, "%i,", self->line_pairs_02c[j * 2]);
        WriteText(self, text);
        gp4::cdecl_<0x005db088, int>(text, "Solo,", j);
        WriteText(self, text);
        gp4::cdecl_<0x005db088, int>(text, "%i;\n", self->line_pairs_02c[j * 2 + 1]);
        WriteText(self, text);
    }

    gp4::cdecl_<0x005db088, int>(text, "\nBuffer Stuff\n");
    WriteText(self, text);

    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n");
    WriteText(self, text);
    gp4::cdecl_<0x005db088, int>(text, "12345678901234567890123456789012\n\n");
    WriteText(self, text);
}
GP4_IMPL(0x005b0250, FUN_005b0250,
         "thiscall(ptr[0x34]:{8:i32[0..3], 0xc:i32[0..3], 0x28:ptr[0x10]:bytes, 0x2c:ptr[0x10]:bytes, 0x30:u32{=0x9edc80}}) -> void; globals=layout=crtw_009edc80")
