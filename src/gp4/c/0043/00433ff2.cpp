#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00433ff2
uint8_t* __cdecl FlagPost_GetEventRecArrayPtr() {
    return GP4_ARRAY(uint8_t, 0x0062fc28);
}
GP4_IMPL(0x00433ff2, FlagPost_GetEventRecArrayPtr, "cdecl() -> u32")
