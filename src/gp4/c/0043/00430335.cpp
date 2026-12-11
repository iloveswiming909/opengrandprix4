#include <gp4/gp4.h>

// Clears the carry flag (`clc; ret`); every other flag is untouched.
// FUNCTION: GP4 0x00430335
void __cdecl FUN_00430335(gp4::Regs* r) {
    r->eflags &= ~1u;
}
GP4_IMPL(0x00430335, FUN_00430335, "regs() -> (cf)")
