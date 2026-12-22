#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00433fec
uint32_t* __cdecl FlagPost_GetEventMasksPtr() {
    return GP4_ARRAY(uint32_t, 0x0062fc18);
}
GP4_IMPL(0x00433fec, FlagPost_GetEventMasksPtr, "cdecl() -> u32")
