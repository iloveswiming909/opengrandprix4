#include <gp4/gp4.h>

typedef void*(__stdcall* CreateRectRgn_t)(int left, int top, int right, int bottom);

// When the flag byte at 0x007ab53c is zero, creates a rectangular GDI region from the four
// coordinates and keeps its handle in 0x00b1bfb0.
// FUNCTION: GP4 0x00508550
void __stdcall FUN_00508550(int left, int top, int right, int bottom) {
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0) {
        GP4_GLOBAL(void*, 0x00b1bfb0) = GP4_IAT(CreateRectRgn_t, 0x005f004c)(left, top, right, bottom);
    }
}
GP4_IMPL(0x00508550, FUN_00508550, "stdcall(i32, i32, i32, i32) -> void; globals=fuzz:i32; gfields={0x007ab53c:u8{=0,1}}; emu=skip:win32 CreateRectRgn")
