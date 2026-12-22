#include <gp4/gp4.h>

// Empty stdcall routine with two arguments: `ret 8`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c9050
void __stdcall STLVector12B_DestroyRange_NoOp(int /*a*/, int /*b*/) {}
GP4_IMPL(0x004c9050, STLVector12B_DestroyRange_NoOp, "stdcall(i32, i32) -> void")
