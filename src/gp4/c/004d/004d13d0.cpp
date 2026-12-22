#include <gp4/gp4.h>

// Destructor body: stamps the two vptrs, deletes the owned object at +0x6c (slot 0, arg 1), then runs the base body.
// FUNCTION: GP4 0x004d13d0
int __fastcall Class_005f0ebc_Destructor(uint8_t* self, void* /*edx*/) {
    *(uint32_t*)self = 0x005f0ebc;
    *(uint32_t*)(self + 0xc) = 0x005f0eb4;
    void** owned = *(void***)(self + 0x6c);
    if (owned != 0) {
        (*(void(__fastcall**)(void*, void*, int))*owned)(owned, 0, 1);
    }
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004d13d0, Class_005f0ebc_Destructor, "thiscall(ptr[0x100]:{0x54:u32{=0}, 0x5c:u32{=0}, 0x60:u32{=0}, 0x6c:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}) -> i32")
