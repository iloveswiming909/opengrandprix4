#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar deleting destructor: stamps the vtable (0x005f0504), runs the destructor body FUN_00450ff0 and
// frees the object from the process heap when bit 0 of flags is set. Returns this.
// FUNCTION: GP4 0x0044ef20
void* __fastcall FUN_0044ef20(void* self, void* /*edx*/, uint8_t flags) {
    *(uint32_t*)self = 0x005f0504;
    gp4::thiscall_<0x00450ff0, void>(self);
    if (flags & 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x0044ef20, FUN_0044ef20, "thiscall(ptr[0xc00]:{0x8:u32{=0}, 0x24:u32{=0}, 0x28:u32{=0}, 0x2c:u32{=0}, 0x44:u32{=0}, 0xb7c:u8{=0}}, u32{0,1,2,3}) -> i32")
