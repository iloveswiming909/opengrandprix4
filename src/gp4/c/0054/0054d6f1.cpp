#include <gp4/gp4.h>

// A single `ret`: every register and flag is left as the caller set it
// (callers read eax afterwards, so this is a regs routine, not a void cdecl).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054d6f1
void __cdecl MenuText_RemovedGlyphWidthStub_54d6f1(gp4::Regs*) {}
GP4_IMPL(0x0054d6f1, MenuText_RemovedGlyphWidthStub_54d6f1, "regs() -> ()")
