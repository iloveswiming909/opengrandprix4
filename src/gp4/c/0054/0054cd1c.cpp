#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cd1c
// Returns the (unaligned) dword at 0x00833cd7.
uint32_t __cdecl MenuText_GetColourRaw_RetEAX_Unreferenced() {
    return GP4_GLOBAL(uint32_t, 0x00833cd7);
}
GP4_IMPL(0x0054cd1c, MenuText_GetColourRaw_RetEAX_Unreferenced, "cdecl() -> u32; globals=fuzz:i32")
