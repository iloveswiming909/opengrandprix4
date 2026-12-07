#include <gp4/gp4.h>

// Calls 0x005c0250 with this in ecx (the original does not modify it), then returns this in eax.
// FUNCTION: GP4 0x005d9280
int32_t __fastcall FUN_005d9280(void* self, void* /*edx*/) {
    gp4::thiscall_<0x005c0250, void>(self);
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x005d9280, FUN_005d9280, "thiscall(ptr[0x100]:bytes) -> i32")
