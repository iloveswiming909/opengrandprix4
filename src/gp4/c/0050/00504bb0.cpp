#include <gp4/gp4.h>

// FUNCTION: GP4 0x00504bb0
int32_t __cdecl FUN_00504bb0() {
    return gp4::stdcall_<0x0046ae90, int32_t>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x403u, 0u, 0u);
}
GP4_IMPL(0x00504bb0, FUN_00504bb0, "cdecl() -> i32; globals=fuzz:i32")
