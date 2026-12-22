#include <gp4/gp4.h>

// `push eax; push ebx; push edi; pop edi; pop ebx; pop eax; ret`: every register and flag comes
// back unchanged, so the body is empty.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052d30a
void __cdecl DriverSelect_EmptyRefreshStub(gp4::Regs* /*r*/) {}
GP4_IMPL(0x0052d30a, DriverSelect_EmptyRefreshStub, "regs() -> ()")
