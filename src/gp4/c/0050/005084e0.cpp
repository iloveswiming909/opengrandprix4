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

// Draws the control-character-terminated string `text` at x, with y moved back by the text's
// measured width (vertical text), on the device context at 0x00b1bfa4; returns TextOutA's result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005084e0
int __stdcall PrintGdi_TextOutVertical(int x, int y, const uint8_t* text) {
    int32_t size[2];
    GP4_IAT(GetTextExtentPoint32A_t, 0x005f0050)(GP4_GLOBAL(void*, 0x00b1bfa4),
                                                 reinterpret_cast<const char*>(text), TextLength(text), size);
    int count = TextLength(text);
    return GP4_IAT(TextOutA_t, 0x005f0054)(GP4_GLOBAL(void*, 0x00b1bfa4), x, y - size[0],
                                           reinterpret_cast<const char*>(text), count);
}
GP4_IMPL(0x005084e0, PrintGdi_TextOutVertical, "stdcall(i32, i32, ptr[0x100]:bytes) -> i32; globals=fuzz:i32; emu=skip:win32 TextOutA")
