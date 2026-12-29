#include <gp4/gp4.h>

// Loads the float argument on the x87 stack and calls the runtime helper 0x005ddab0 (excluded library
// code); the value it leaves in st0 is the result, and eax/edx hold its integer part.
// FUNCTION: GP4 0x005a7a10
double __cdecl FUN_005a7a10(float value) {
    gp4::Regs call = {};
    call.st[0] = value;
    call.st_in = 1;
    call.st_out = 1;
    gp4::call_regs(0x005ddab0, call);
    return call.st[0];
}
GP4_IMPL(0x005a7a10, FUN_005a7a10, "cdecl(f32[-100000.0..100000.0]) -> f64")
