#include <gp4/gp4.h>

// Runs 0x005bd350 on the object, clears the field at +0x5e0 and returns the object.
// FUNCTION: GP4 0x005c8c60
uint32_t __fastcall FUN_005c8c60(uint8_t* self, void* /*edx*/) {
    gp4::thiscall_<0x005bd350, int32_t>(self);
    GP4_FIELD(int32_t, self, 0x5e0) = 0;
    return (uint32_t)(uintptr_t)self;
}
GP4_IMPL(0x005c8c60, FUN_005c8c60, "thiscall(ptr[0x800]:bytes) -> u32")
