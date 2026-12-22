#include <gp4/gp4.h>

// `call 0x005ae990 ; call 0x005ae990 ; ret`: calls the empty routine at 0x005ae990 twice.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00533801
void __cdecl Menu_Op88_RemovedStubCalls() {
    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x005ae990, void>();
}
GP4_IMPL(0x00533801, Menu_Op88_RemovedStubCalls, "cdecl() -> void")
