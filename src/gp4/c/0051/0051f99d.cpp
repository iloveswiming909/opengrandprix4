#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f99d
uint32_t __cdecl CarAnimFb_GetJackValueBufPtr_RetEAX() {
    return GP4_GLOBAL(uint32_t, 0x00a95b9c);
}
GP4_IMPL(0x0051f99d, CarAnimFb_GetJackValueBufPtr_RetEAX, "cdecl() -> u32; globals=fuzz:i32")
