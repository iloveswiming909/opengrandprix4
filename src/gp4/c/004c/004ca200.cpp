#include <gp4/gp4.h>

// Constructor: runs the base constructor 0x004d4800(a, b, 0, 0, 0), stamps the two vtables (+0x00, +0x0c),
// calls the empty routine 0x005ae990, stores arg2 at +0x68 and clears +0x6c. Returns this.
// FUNCTION: GP4 0x004ca200
uint32_t __fastcall FUN_004ca200(uint8_t* self, void* /*edx*/, int32_t a, int32_t b, int32_t c) {
    gp4::thiscall_<0x004d4800, int32_t>(self, a, b, 0, 0, 0);
    *reinterpret_cast<uint32_t*>(self) = 0x005f0cdc;
    *reinterpret_cast<uint32_t*>(self + 0x0c) = 0x005f0cd4;
    gp4::cdecl_<0x005ae990, void>();
    *reinterpret_cast<int32_t*>(self + 0x68) = c;
    *reinterpret_cast<uint32_t*>(self + 0x6c) = 0;
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x004ca200, FUN_004ca200, "thiscall(ptr[0x100]:bytes, i32, i32, i32) -> i32")
