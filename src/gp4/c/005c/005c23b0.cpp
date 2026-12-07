#include <gp4/gp4.h>

// Runs 0x005cd290 on the sub-object at +0x1c, clears the byte at +0 and returns this in eax.
// FUNCTION: GP4 0x005c23b0
int32_t __fastcall FUN_005c23b0(void* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd290, void>(static_cast<uint8_t*>(self) + 0x1c);
    *static_cast<uint8_t*>(self) = 0;
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x005c23b0, FUN_005c23b0, "thiscall(ptr[0x40]:bytes) -> i32")
