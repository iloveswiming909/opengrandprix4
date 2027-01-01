#include <gp4/gp4.h>

// Runs the main menu loop, which never returns.
// FUNCTION: GP4 0x0051e4fb
void __cdecl GameFlow_RunMainMenuLoop_NoReturn()
{
    gp4::Regs r = {};
    gp4::call_regs(0x00512240, r);  // GameFlow_MainMenuLoop
    for (;;) {
    }
}
GP4_IMPL(0x0051e4fb, GameFlow_RunMainMenuLoop_NoReturn, "cdecl() -> void; model=0x512240; stop=1")
