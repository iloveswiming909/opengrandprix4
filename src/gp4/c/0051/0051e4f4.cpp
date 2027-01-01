#include <gp4/gp4.h>

// Runs the main menu loop, which never returns.
// FUNCTION: GP4 0x0051e4f4
void __cdecl FUN_0051e4f4()
{
    gp4::Regs r = {};
    gp4::call_regs(0x0051e4fb, r);  // GameFlow_RunMainMenuLoop_NoReturn
    for (;;) {
    }
}
GP4_IMPL(0x0051e4f4, FUN_0051e4f4, "cdecl() -> void; model=0x51e4fb; stop=1")
