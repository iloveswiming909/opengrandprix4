#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>


// Stores its six stack arguments into the consecutive dwords at +0x13c..+0x150 and returns 0.
// FUNCTION: GP4 0x005a9370
int32_t __fastcall FUN_005a9370(CAAudioDriverDX8EAX* self, void* /*edx*/, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) {
    self->block_130[3] = a;
    self->block_130[4] = b;
    self->block_130[5] = c;
    self->block_130[6] = d;
    self->block_130[7] = e;
    self->block_130[8] = f;
    return 0;
}
GP4_IMPL(0x005a9370, FUN_005a9370, "thiscall(ptr[0x160]:{0x13c*6/4:i32}, i32, i32, i32, i32, i32, i32) -> i32")
