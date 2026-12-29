#include <gp4/gp4.h>

// Returns 1 when the byte at index `index` of the byte table at 0x00b476f3 is nonzero, else 0.
// Callers can read more than eax after the call, so the outputs are the registers the original leaves.
// FUNCTION: GP4 0x005c29a0
void __cdecl FUN_005c29a0(gp4::Regs* r, int32_t index) {
    const uint8_t used = GP4_ARRAY(uint8_t, 0x00b476f3)[index];
    r->edx = (r->edx & 0xffffff00u) | used;
    r->eax = used != 0;
}
GP4_IMPL(0x005c29a0, FUN_005c29a0, "regs(edx:u32, arg0:i32[0..7]) -> (eax, edx); globals=fuzz:i32")
