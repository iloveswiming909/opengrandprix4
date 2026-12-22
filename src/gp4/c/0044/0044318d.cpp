#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0044318d
void __cdecl AiRun_SaveRandSeed_Dead() {
    GP4_GLOBAL(uint16_t, 0x00679b8c) = GP4_GLOBAL(uint16_t, 0x0066d8c4);
}
GP4_IMPL(0x0044318d, AiRun_SaveRandSeed_Dead, "cdecl() -> void; globals=fuzz:i32")
