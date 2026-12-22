#include <gp4/gp4.h>

// Empty stdcall routine with one ignored argument: `push ebp; mov ebp, esp; leave; ret 4`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051c214
void __stdcall Jam_RemovedPrepStub_Ret4(int /*unused*/) {}
GP4_IMPL(0x0051c214, Jam_RemovedPrepStub_Ret4, "stdcall(i32) -> void")
