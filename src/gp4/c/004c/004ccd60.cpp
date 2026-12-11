#include <gp4/gp4.h>

// Constructor: runs the base initialiser 0x004d4800 with (a, b, 0, 0, 2), then installs the vtables at +0 and +0xc.
// Returns this.
// FUNCTION: GP4 0x004ccd60
int32_t __fastcall FUN_004ccd60(void* self, void* /*edx*/, int32_t a, int32_t b) {
    gp4::thiscall_<0x004d4800, int32_t>(self, a, b, 0, 0, 2);
    uint8_t* p = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint32_t*>(p) = 0x005f0e18;
    *reinterpret_cast<uint32_t*>(p + 0xc) = 0x005f0e10;
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(self));
}
GP4_IMPL(0x004ccd60, FUN_004ccd60, "thiscall(ptr[0x100]:bytes, i32, i32) -> i32")
