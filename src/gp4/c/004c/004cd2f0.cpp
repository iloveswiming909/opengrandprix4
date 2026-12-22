#include <gp4/gp4.h>

// Destructor body: stamps the two vptrs, releases the object at +0x108 through its vtable slot +0x2c
// (argument 1), then runs the base destructor body Class_005f0f38_Destructor.
// FUNCTION: GP4 0x004cd2f0
int __fastcall FUN_004cd2f0(void* self, void* /*edx*/) {
    typedef void (__stdcall *Slot2c)(int);
    uint8_t* base = (uint8_t*)self;
    *(uint32_t*)base = 0x005f0e3c;
    *(uint32_t*)(base + 0xc) = 0x005f0e34;
    void* obj = *(void**)(base + 0x108);
    if (obj != nullptr) {
        ((Slot2c*)*(void**)obj)[0x2c / 4](1);
    }
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004cd2f0, FUN_004cd2f0, "thiscall(ptr[0x120]:{0x108:nptr[0x10]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}}) -> i32")
