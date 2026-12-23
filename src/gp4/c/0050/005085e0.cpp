#include <gp4/gp4.h>

typedef int(__stdcall* MoveToEx_t)(void* hdc, int x, int y, void* previous);

// Moves the current position of the device context in 0x00b1bfa4 to (x, y) when the print-to-text-file
// flag byte at 0x007ab53c is zero.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005085e0
void __stdcall Print_MoveTo_Stack(int x, int y) {
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0) {
        GP4_IAT(MoveToEx_t, 0x005f0044)(GP4_GLOBAL(void*, 0x00b1bfa4), x, y, nullptr);
    }
}
GP4_IMPL(0x005085e0, Print_MoveTo_Stack, "stdcall(i32, i32) -> void; globals=fuzz:i32; gfields={0x007ab53c:u8{=0,1}}; emu=skip:win32 MoveToEx")
