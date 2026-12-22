#include <gp4/gp4.h>

// Stub taking two stack arguments and returning true (al = 1).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050a050
uint8_t __stdcall SoundCpp_PlaySample_RemovedStub(int a, int b) { return 1; }
GP4_IMPL(0x0050a050, SoundCpp_PlaySample_RemovedStub, "stdcall(i32, i32) -> u8")
