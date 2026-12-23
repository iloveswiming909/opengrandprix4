#include <gp4/gp4.h>

typedef int(__stdcall* MoveToEx_t)(void* hdc, int x, int y, void* old);
typedef int(__stdcall* LineTo_t)(void* hdc, int x, int y);

// Draws the outline of the rectangle (x0, y0)-(x1, y1) on the device context in 0x00b1bfa4 when the flag
// byte at 0x007ab53c is zero.
// FUNCTION: GP4 0x00508640
void __stdcall Print_DrawRectOutline_Stack(int x0, int y0, int x1, int y1) {
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0) {
        GP4_IAT(MoveToEx_t, 0x005f0044)(GP4_GLOBAL(void*, 0x00b1bfa4), x0, y0, nullptr);
        const LineTo_t lineTo = GP4_IAT(LineTo_t, 0x005f0040);
        lineTo(GP4_GLOBAL(void*, 0x00b1bfa4), x1, y0);
        lineTo(GP4_GLOBAL(void*, 0x00b1bfa4), x1, y1);
        lineTo(GP4_GLOBAL(void*, 0x00b1bfa4), x0, y1);
        lineTo(GP4_GLOBAL(void*, 0x00b1bfa4), x0, y0);
    }
}
GP4_IMPL(0x00508640, Print_DrawRectOutline_Stack, "stdcall(i32, i32, i32, i32) -> void; globals=fuzz:i32; gfields={0x007ab53c:u8{=0,1}}; emu=skip:win32 MoveToEx+LineTo")
