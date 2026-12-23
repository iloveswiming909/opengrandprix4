#include <gp4/gp4.h>

typedef int(__stdcall* GetTextExtentPoint32A_t)(void* hdc, const char* text, int count, int32_t* size);
typedef int(__stdcall* TextOutA_t)(void* hdc, int x, int y, const char* text, int count);

static int TextLength(const uint8_t* text) {
    const uint8_t* end = text;
    while (*end >= 0x20u) {
        end++;
    }
    return static_cast<int>(end - text);
}

// Draws the control-character-terminated string `text` horizontally centred on x, at y, on the
// device context stored in 0x00b1bfa4: measures it with GDI GetTextExtentPoint32A, then TextOutA;
// returns TextOutA's result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00508400
int __stdcall PrintGdi_TextOutCentred(int x, int y, const uint8_t* text) {
    int32_t size[2];
    int count = TextLength(text);
    GP4_IAT(GetTextExtentPoint32A_t, 0x005f0050)(GP4_GLOBAL(void*, 0x00b1bfa4),
                                                 reinterpret_cast<const char*>(text), count, size);
    count = TextLength(text);
    return GP4_IAT(TextOutA_t, 0x005f0054)(GP4_GLOBAL(void*, 0x00b1bfa4), x - (size[0] >> 1), y,
                                           reinterpret_cast<const char*>(text), count);
}
GP4_IMPL(0x00508400, PrintGdi_TextOutCentred, "stdcall(i32, i32, ptr[0x100]:bytes) -> i32; globals=fuzz:i32; emu=skip:win32 TextOutA")
