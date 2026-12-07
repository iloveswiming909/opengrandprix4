#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b9640 { uint32_t Unknown00; uint32_t Unknown04; uint32_t Unknown08; uint32_t Unknown0C; };
#pragma pack(pop)

// Zeroes the four dwords at this+0..+0xc and returns this in eax.
// FUNCTION: GP4 0x005b9640
int32_t __fastcall FUN_005b9640(Unknown_005b9640* self, void* /*edx*/) {
    self->Unknown00 = 0;
    self->Unknown04 = 0;
    self->Unknown08 = 0;
    self->Unknown0C = 0;
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x005b9640, FUN_005b9640, "thiscall(ptr[0x100]:bytes) -> i32")
