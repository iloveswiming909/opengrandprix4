#include <gp4/gp4.h>

// Tail wrapper: `call 0x00418afe ; ret`. Registers and flags come straight back from the callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00418af8
void __cdecl CarSound_FillRecordAfterNetCopy_ESI(gp4::Regs* r) {
    gp4::call_regs(0x00418afe, *r);
}
GP4_IMPL(0x00418af8, CarSound_FillRecordAfterNetCopy_ESI, "regs(esi:ptr[0x260]:layout=rec_00418c68) -> (cf, pf, af, zf, sf, of); globals=layout=state_00418c68")
