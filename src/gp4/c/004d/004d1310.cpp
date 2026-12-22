#include <gp4/gp4.h>

// Constructor: runs the base constructor Class_005f0f38_Constructor (arg0, arg1, 0, 0, 0), stores two vtables
// (+0x0 and +0xc), and seeds a random value in 0..2 at +0x78.
// FUNCTION: GP4 0x004d1310
int32_t __fastcall Class_005f0ebc_Constructor(void* self, void* /*edx*/, int32_t arg0, int32_t arg1, int32_t arg2) {
    gp4::thiscall_<0x004d4800, int>(self, arg0, arg1, 0, 0, 0);
    GP4_FIELD(uint32_t, self, 0x00) = 0x005f0ebc;
    GP4_FIELD(uint32_t, self, 0x0c) = 0x005f0eb4;
    GP4_FIELD(int32_t, self, 0x74) = arg2;
    GP4_FIELD(uint32_t, self, 0x6c) = 0;
    GP4_FIELD(uint8_t, self, 0x68) = 0;
    gp4::cdecl_<0x005a7a80, void>();
    int32_t r = gp4::cdecl_<0x005a7a60, int32_t>();
    GP4_FIELD(uint8_t, self, 0x80) = 1;
    GP4_FIELD(uint8_t, self, 0x79) = 0;
    GP4_FIELD(uint32_t, self, 0x7c) = 0;
    GP4_FIELD(uint8_t, self, 0x78) = (uint8_t)((r & 0xffff) % 3);
    return (int32_t)(intptr_t)self;
}
GP4_IMPL(0x004d1310, Class_005f0ebc_Constructor, "thiscall(ptr[0x100]:bytes, i32{=0}, i32{=0}, i32) -> i32")
