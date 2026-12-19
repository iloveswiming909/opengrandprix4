#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>


// Stores its three stack arguments into the consecutive dwords at +0x154, +0x158 and +0x15c and returns 0.
// FUNCTION: GP4 0x005a9310
int32_t __fastcall FUN_005a9310(CAAudioDriverDX8EAX* self, void* /*edx*/, int32_t a, int32_t b, int32_t c) {
    self->block_130[9] = a;
    self->block_130[11] = c;
    self->block_130[10] = b;
    return 0;
}
GP4_IMPL(0x005a9310, FUN_005a9310, "thiscall(ptr[0x168]:{0x154*3/4:i32}, i32, i32, i32) -> i32")
