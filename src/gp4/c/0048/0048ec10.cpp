#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar deleting destructor: runs the destructor body CockpitWheels_Dtor on the object and frees the object
// itself from the process heap when bit 0 of flags is set. Returns this.
// FUNCTION: GP4 0x0048ec10
void* __fastcall FUN_0048ec10(void* self, void* /*edx*/, uint8_t flags) {
    gp4::thiscall_<0x0048ec40, void>(self);
    if (flags & 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x0048ec10, FUN_0048ec10, "thiscall(ptr[0x9a00]:{0xc:ptr[0x10]:bytes, 0x15c8*3/4:u32{=0xffffffff}, 0x8b2c*2/4:u32{=0xffffffff}}, u32{=0,1,2,3}) -> i32; gfields={0x009fa984:u32{=1}}")
