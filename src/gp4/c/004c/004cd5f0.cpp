#include <gp4/gp4.h>

// Constructor: runs the base constructor Class_005f0f38_Constructor, constructs the member at +0x78 (Class_005f0efc_Constructor),
// stamps the two vtables (+0 and +0xc) and clears the flag byte at +0x3cc.
// FUNCTION: GP4 0x004cd5f0
uint8_t* __fastcall FUN_004cd5f0(uint8_t* self, void* /*edx*/, int a, int b) {
    gp4::thiscall_<0x004d4800, int>(self, a, b, 0, 0, 0);
    gp4::thiscall_<0x004d3940, uint32_t>(self + 0x78);
    GP4_FIELD(uint32_t, self, 0) = 0x005f0e54;
    GP4_FIELD(uint32_t, self, 0xc) = 0x005f0e4c;
    GP4_FIELD(uint8_t, self, 0x3cc) = 0;
    return self;
}
GP4_IMPL(0x004cd5f0, FUN_004cd5f0, "thiscall(ptr[0x3e0]:bytes, i32, i32) -> i32")
