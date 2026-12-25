#include <gp4/gp4.h>

// Records the requested viewport target at 0x006459f0; -1 calls 0x0044ad60 on the D3D engine, any other value
// begins a render into that target with the given rectangle.
// The spec keeps the engine on 0x0044ad60's short path (byte +0x24a4 clear).
// FUNCTION: GP4 0x00499ee0
int __cdecl FUN_00499ee0(void* rect, int target) {
    GP4_GLOBAL(int32_t, 0x006459f0) = target;
    if (target == -1) {
        return gp4::thiscall_<0x0044ad60, int>(GP4_GLOBAL(void*, 0x00a4dc28), 1);
    }
    return gp4::thiscall_<0x0045e5e0, int>(GP4_GLOBAL(void*, 0x00a51f9c), target, rect, 3, 0, 0x3f800000, 0);
}
GP4_IMPL(0x00499ee0, FUN_00499ee0, "cdecl(ptr[0x20]:bytes, i32{=0,1,2,3,0xffffffff}) -> i32; gfields={0x00a4dc28:ptr[0x2500]:{4:ptr[0x2500]:{4:ptr[0x40]:{0x24:ptr[0x140]:{0x40*4/76:ptr[0x10]:com=IDirect3DSurface8}}, 8:ptr[0x10]:com=IDirect3DDevice8}, 8:ptr[0x10]:com=IDirect3DDevice8, 0x24a4:u8{=0}}, 0x00a51f9c:ptr[0x100]:{4:ptr[0x2500]:{4:ptr[0x40]:{0x24:ptr[0x140]:{0x40*4/76:ptr[0x10]:com=IDirect3DSurface8, 0x44*4/76:nptr[0x10]:com=IDirectSound8, 0x48*4/76:u32{=0xffffffff}}}, 8:ptr[0x10]:com=IDirect3DDevice8},0xc:ptr[0x80]:{0x0c*4/28:u32{=0x4b,0x4d}, 0x10*4/28:u32{=0xffffffff,0,5}, 0*4/28:u32[0..640], 4*4/28:u32[0..480], 0x18*4/28:u32[0..3]}, 0x14:ptr[0x40]:bytes, 0x18:u32[0..3], 0x1c:u32[0..3]}}")
