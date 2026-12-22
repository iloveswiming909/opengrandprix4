#include <gp4/gp4.h>

// pushal / call 0x00433fe0 / mov [0xa6987c], eax / popal / ret: stores the result of 0x00433fe0
// into the global at 0x00a6987c; every register and flag is preserved.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f9d4
void __cdecl CarAnimBridge_GetCoreCarEvtRawMaskArrayPtr(gp4::Regs* /*r*/) {
    const uint32_t value = gp4::cdecl_<0x00433fe0, uint32_t>();
    GP4_GLOBAL(uint32_t, 0x00a6987c) = value;
}
GP4_IMPL(0x0051f9d4, CarAnimBridge_GetCoreCarEvtRawMaskArrayPtr, "regs() -> (); globals=fuzz:i32")
