#include <gp4/gp4.h>

// Destructor body: stamps the two vptrs, destroys the member at +0x78, then runs the base body.
// FUNCTION: GP4 0x004cd690
int __fastcall FUN_004cd690(uint8_t* self, void* /*edx*/) {
    *(uint32_t*)self = 0x005f0e54;
    *(uint32_t*)(self + 0xc) = 0x005f0e4c;
    gp4::thiscall_<0x004d39c0, void>(self + 0x78);
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004cd690, FUN_004cd690, "thiscall(ptr[0x100]:{0x54:u32{=0}, 0x5c:u32{=0}, 0x60:u32{=0}}) -> i32")
