#include <gp4/gp4.h>

// Forwards (tail jump) to 0x005da790 on the sub-object at +0xe0: ecx is advanced by 0xe0.
// FUNCTION: GP4 0x005d4400
int32_t __fastcall FUN_005d4400(void* self, void* /*edx*/) {
    return gp4::thiscall_<0x005da790, int32_t>((uint8_t*)self + 0xe0);
}
GP4_IMPL(0x005d4400, FUN_005d4400, "thiscall(ptr[0x140]:bytes) -> i32; model=0x5da790")
