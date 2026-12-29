#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar deleting destructor: runs D3DEngine_Destructor on the object, then frees the object
// from the process heap when bit 0 of flags is set. Returns this.
// FUNCTION: GP4 0x0044a4c0
void* __fastcall Class_005f04b8_DeletingDestructor(void* self, void* /*edx*/, uint8_t flags) {
    gp4::thiscall_<0x0044a5b0, void>(self);
    if (flags & 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x0044a4c0, Class_005f04b8_DeletingDestructor, "thiscall(ptr[0x2ba0]:{*bytes, 4:ptr[0xbb8]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}, 8:u32[0..3], 0x24:ptr[0x100]:{4*3/0x4c:nptr[0x10]:bytes}, 0x28:nptr[0x10]:bytes, 0x2c:ptr[0x40]:{0*3/4:nptr[0x40]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0x44:u32[0..3], 0x90c*20/0x14:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0xb7c:u8[0..20], 0xb80:u32[0..3], 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8*3/0xc:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0xba0:u32[0..4], 0xba8:nptr[0x10]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0xc:ptr[16]:com=IDirect3D8, 0x34*256/4:u32{=0,1}, 0x434*256/1:i8[-1..1], 0x534*8/4:u32{=0,1}, 0x559:u8[0..2], 0x55c*4/4:u32[0..4], 0x574*256/1:u8{=0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1}, 0x678*256/8:u8, 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1}, 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8[0..1], 0x1fb0*4/4:u32{=0,1}, 0x1fc0*4/4:u32{=0,0xffffffff}, 0x1fd0*2/4:u32{=0,1}, 0x24b0:u32{=0,0x1234}, 0x24b4:u32{=0,0x1234}, 0x2ac8:u32{=0,0x00a80100,0x00a80200}}, u32{0,1,2,3}) -> i32; gfields={0x009fb3f8*20/4:nptr[8]:{0:ptr[16]:{4:u32{=0x005cb680}, 8:u32{=0x0046b3c0}}}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
