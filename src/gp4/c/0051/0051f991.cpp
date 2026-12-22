#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f991
uint32_t __cdecl CarAnimFb_GetPerCarJackIdxBufPtr_RetEAX() {
    return GP4_GLOBAL(uint32_t, 0x00a95a08);
}
GP4_IMPL(0x0051f991, CarAnimFb_GetPerCarJackIdxBufPtr_RetEAX, "cdecl() -> u32; globals=fuzz:i32")
