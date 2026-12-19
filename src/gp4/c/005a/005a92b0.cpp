#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>


// Stores its three stack arguments into the consecutive dwords at +0x130, +0x134 and +0x138 and returns 0.
// FUNCTION: GP4 0x005a92b0
int32_t __fastcall FUN_005a92b0(CAAudioDriverDX8EAX* self, void* /*edx*/, int32_t a, int32_t b, int32_t c) {
    self->block_130[0] = a;
    self->block_130[2] = c;
    self->block_130[1] = b;
    return 0;
}
GP4_IMPL(0x005a92b0, FUN_005a92b0, "thiscall(ptr[0x140]:{0x130*3/4:i32}, i32, i32, i32) -> i32")
