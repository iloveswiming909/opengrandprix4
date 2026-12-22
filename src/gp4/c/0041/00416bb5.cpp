#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00416bb5
void __cdecl Wheel_LoadFirstRecordPtr_Dead(gp4::Regs* r) {
    r->ebx = reinterpret_cast<uint32_t>(GP4_ARRAY(uint8_t, 0x006380d8));
}
GP4_IMPL(0x00416bb5, Wheel_LoadFirstRecordPtr_Dead, "regs() -> (ebx)")
