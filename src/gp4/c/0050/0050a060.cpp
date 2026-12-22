#include <gp4/gp4.h>

// Empty stdcall routine with one argument: `ret 4`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050a060
void __stdcall SoundCpp_StopSample_RemovedStub(int /*a*/) {}
GP4_IMPL(0x0050a060, SoundCpp_StopSample_RemovedStub, "stdcall(i32) -> void")
