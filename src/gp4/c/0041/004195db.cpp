#include <gp4/gp4.h>

// Tail wrapper: `call 0x004023e8 ; ret`. Registers and flags come straight back from the callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004195db
void __cdecl Car_CalcGyroTermToGround_Call(gp4::Regs* r) {
    gp4::call_regs(0x004023e8, *r);
}
GP4_IMPL(0x004195db, Car_CalcGyroTermToGround_Call, "regs(esi:ptr[0x210]:bytes) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
