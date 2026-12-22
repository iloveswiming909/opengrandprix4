#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar deleting destructor: runs the destructor body CockpitWheels_Dtor on the object and frees the object
// itself from the process heap when bit 0 of flags is set. Returns this.
// FUNCTION: GP4 0x00486d10
void* __fastcall FUN_00486d10(void* self, void* /*edx*/, uint8_t flags) {
    gp4::thiscall_<0x004871f0, void>(self);
    if (flags & 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x00486d10, FUN_00486d10, "thiscall(ptr[0x4a10]:{0xa8*3/4:u32{=0xffffffff}}, u32{=0,1,2,3}) -> i32; gfields={0x00a4d688:u8{=2,3}, 0x0064428c*5/1:u8{=0}}")
