#include <gp4/gp4.h>

// Tail wrapper: `call 0x0041743e ; ret`. Registers and flags come straight back from the callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0041746d
void __cdecl Tyre_CalcForcesFrontWheels_Call(gp4::Regs* r) {
    gp4::call_regs(0x0041743e, *r);
}
GP4_IMPL(0x0041746d, Tyre_CalcForcesFrontWheels_Call, "regs(esi:ptr[0x300]:bytes) -> (eax, ebx, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
