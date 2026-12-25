#include <gp4/gp4.h>

// Constructor of a CGP4Mesh subclass: runs the base constructor, stamps its vtable and
// sets three fields (0, -0.707, 0.707 as raw float bits).
// FUNCTION: GP4 0x0045f150
void* __fastcall FUN_0045f150(void* self, void* /*edx*/, uint32_t a, int32_t b) {
    gp4::thiscall_<0x00454370, uint32_t>(self, a, b);
    uint8_t* p = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint32_t*>(p) = 0x005f060c;
    *reinterpret_cast<uint32_t*>(p + 0x298) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x29c) = 0xbf34fdf4;
    *reinterpret_cast<uint32_t*>(p + 0x2a0) = 0x3f34fdf4;
    return self;
}
GP4_IMPL(0x0045f150, FUN_0045f150, "thiscall(ptr[0x2ac]:bytes, i32, i32) -> i32")
