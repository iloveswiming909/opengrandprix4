#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

// Scalar deleting destructor of Class_005fa9d4: runs the destructor body 0x005d72d0 and, when bit 0
// of the argument is set, frees the object (0x00446a60). Returns the object.
// FUNCTION: GP4 0x005d72b0
Class_005fa9d4* __fastcall FUN_005d72b0(Class_005fa9d4* self, void* /*edx*/, uint32_t flags) {
    gp4::thiscall_<0x005d72d0, void>(self);
    if ((flags & 1u) != 0u) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
GP4_IMPL(0x005d72b0, FUN_005d72b0, "thiscall(ptr[0x744]:{0xd0:" H_ ", 0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xf4:u32{=0}, 0xfc:nptr[0x40]:bytes, 0x120:" V_ ", 0x1f0:" H_ ", 0x27c:u8{=0}, 0x278:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, 0x290:u32{=0}, 0x258:u32{=0}, 0x6ec:u32{=0}, 0x294:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}, u32{=0,1}) -> u32; globals=layout=d3ddev_00b2e808; comfail=off")
