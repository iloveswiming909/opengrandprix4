#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005357cd
void __cdecl LinkMenu_ResetSelectedTeamIndex() {
    GP4_GLOBAL(uint32_t, 0x00823690) = 0u;
}
GP4_IMPL(0x005357cd, LinkMenu_ResetSelectedTeamIndex, "cdecl() -> void; globals=fuzz:i32")
