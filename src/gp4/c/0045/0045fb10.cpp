#include <gp4/gp4.h>

// Stub taking three stack arguments and returning true in al.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0045fb10
uint8_t __stdcall CarSoundBridge_PerCar_RemovedStub(int a, int b, int c) { (void)a; (void)b; (void)c; return 1; }
GP4_IMPL(0x0045fb10, CarSoundBridge_PerCar_RemovedStub, "stdcall(i32, i32, i32) -> u8")
