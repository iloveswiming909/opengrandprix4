#include <gp4/gp4.h>

// pushal/popal wrapper: passes its stack argument (slot 1..3) in eax to 0x00510309; every register
// (eax included) comes back as it was on entry, which the caller reads.
// FUNCTION: GP4 0x00510700
void __cdecl FUN_00510700(gp4::Regs* r, int slot) {
    gp4::Regs c = *r;
    c.eax = (uint32_t)slot;
    gp4::call_regs(0x00510309, c);
}
GP4_IMPL(0x00510700, FUN_00510700, "regs(eax:u32, arg0:i32[1..3]) -> (eax); pop=4; globals=fuzz:i32")
