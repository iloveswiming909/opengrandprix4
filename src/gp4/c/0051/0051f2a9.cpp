#include <gp4/gp4.h>

// Tail wrapper: "call 0x00510f1d; ret". The registers and flags are 0x00510f1d's.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f2a9
void __cdecl Cmd_DispatchOpcodeAX_SetFlag7a9792_Thunk(gp4::Regs* r) {
    gp4::call_regs(0x00510f1d, *r);
}
GP4_IMPL(0x0051f2a9, Cmd_DispatchOpcodeAX_SetFlag7a9792_Thunk, "regs(eax:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=dw_00532d48")
