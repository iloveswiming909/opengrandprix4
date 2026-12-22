#include <gp4/gp4.h>

// `call 0x0053646a; ret`: tail wrapper, the closer of the open file handle runs with the entry
// registers and leaves its registers and flags.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053862f
void __cdecl Hotlap_CloseTempFile(gp4::Regs* r) {
    gp4::call_regs(0x0053646a, *r);
}
GP4_IMPL(0x0053862f, Hotlap_CloseTempFile, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
