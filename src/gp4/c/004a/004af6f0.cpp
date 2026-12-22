#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar deleting destructor: runs the destructor body FUN_00446b20 on the object and frees the object
// itself from the process heap when bit 0 of flags is set. Returns this.
// FUNCTION: GP4 0x004af6f0
void* __fastcall CReflectedScene_DeletingDestructor(void* self, void* /*edx*/, uint8_t flags) {
    gp4::thiscall_<0x004b00a0, void>(self);
    if (flags & 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x004af6f0, CReflectedScene_DeletingDestructor, "thiscall(ptr[0x140]:{0x4:ptr[0x2000]:{0x4:ptr[0x40]:bytes, 0x1f7c:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}}, 0xc*3/4:nptr[16]:com=IDirect3DTexture8, 0x30*3/4:nptr[16]:com=IDirect3DTexture8, 0x58:u32{=0,1}, 0xf0:u32{=0,1}, 0x100:nptr[0x40]:bytes, 0x120*6/4:nptr[0x40]:bytes}, u32{0,1,2,3}) -> i32")
