#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00538715
void __cdecl Hotlap_DisableDiskMode() {
    GP4_GLOBAL(uint8_t, 0x00829c68) = 0u;
}
GP4_IMPL(0x00538715, Hotlap_DisableDiskMode, "cdecl() -> void; globals=fuzz:i32")
