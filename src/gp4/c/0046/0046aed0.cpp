#include <gp4/gp4.h>

// Stores the argument in the global at 0x00a0360c and returns 1.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046aed0
int32_t __cdecl Win_SetPostedMsgResult(int32_t value) {
    GP4_GLOBAL(int32_t, 0x00a0360c) = value;
    return 1;
}
GP4_IMPL(0x0046aed0, Win_SetPostedMsgResult, "cdecl(i32) -> i32; globals=fuzz:i32")
