#include <gp4/gp4.h>

// pushal/popal wrapper (every register comes back unchanged) that moves the GDI pen to (x1, y) with 0x005085e0
// and draws a line to (x2, y) with 0x00508610.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005466af
void __stdcall Print_DrawHLinePixels_Stack(int32_t x1, int32_t y, int32_t x2) {
    gp4::stdcall_<0x005085e0, void>(x1, y);
    gp4::stdcall_<0x00508610, void>(x2, y);
}
GP4_IMPL(0x005466af, Print_DrawHLinePixels_Stack, "stdcall(i32, i32, i32) -> void; globals=fuzz:i32+layout=gdi_007ab53c")
