#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00421eed
void __cdecl RigidBody_ResetContactLoadMax() {
    GP4_GLOBAL(uint32_t, 0x0060810c) = 0x80000000u;
}
GP4_IMPL(0x00421eed, RigidBody_ResetContactLoadMax, "cdecl() -> void; globals=fuzz:i32")
