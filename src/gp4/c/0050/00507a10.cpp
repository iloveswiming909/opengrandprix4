#include <gp4/gp4.h>

// Passes its argument in eax to the routine 0x00538a24 and returns its eax.
// Callers can read edx after the call, so the callee gets the incoming edx and its result is passed on.
// FUNCTION: GP4 0x00507a10
void __cdecl FUN_00507a10(gp4::Regs* r, uint32_t value) {
    gp4::Regs c = {};
    c.eax = value;
    c.edx = r->edx;
    gp4::call_regs(0x00538a24, c);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x00507a10, FUN_00507a10, "regs(edx:u32, arg0:i32) -> (eax, edx); globals=fuzz:i32")
