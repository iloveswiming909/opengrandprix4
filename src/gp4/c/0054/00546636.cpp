#include <gp4/gp4.h>

// Selects a GDI object into the device context [0x00b1bfa4] (thunk 0x005a4984: jmp [SelectObject]),
// unless the byte switch [0x007ab53c] is set.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00546636
void __stdcall Print_SelectFont_Stack(int32_t object) {
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0u) {
        gp4::stdcall_<0x005a4984, int32_t>(GP4_GLOBAL(int32_t, 0x00b1bfa4), object);
    }
}
GP4_IMPL(0x00546636, Print_SelectFont_Stack, "stdcall(i32) -> void; globals=fuzz:i32")
