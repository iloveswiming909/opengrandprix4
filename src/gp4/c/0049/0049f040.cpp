#include <gp4/gp4.h>

// Frees the minimal collision data (the collision mesh grid) inside an init-step bracket.
// FUNCTION: GP4 0x0049f040
void __cdecl FUN_0049f040() {
    gp4::cdecl_<0x0046b080, void>(GP4_ARRAY(const char, 0x0064a7a0));
    gp4::cdecl_<0x004521d0, void>();
    gp4::cdecl_<0x0046b110, void>();
}
GP4_IMPL(0x0049f040, FUN_0049f040, "cdecl() -> void")
