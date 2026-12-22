#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar deleting destructor: stamps the vtable (0x005f0548), runs the destructor body FUN_004545e0 and
// frees the object from the process heap when bit 0 of flags is set. Returns this.
// The body's member pointers are pinned to null in the spec, so only the wrapper is exercised.
// FUNCTION: GP4 0x00454480
void* __fastcall CGP4Mesh_DeletingDestructor(void* self, void* /*edx*/, uint8_t flags) {
    *(uint32_t*)self = 0x005f0548;
    gp4::thiscall_<0x004545e0, void>(self);
    if (flags & 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x00454480, CGP4Mesh_DeletingDestructor, "thiscall(ptr[0x300]:{0x1b0:u32{=0}, 0x1d4:u32{=0}, 0x1dc:u32{=0}, 0x1e4:u32{=0}, 0x1f0:u32{=0}, 0x204:u32{=0}, 0x20c:u32{=0}, 0x210:u32{=0}, 0x214:u32{=0}}, u32{0,1,2,3}) -> i32")
