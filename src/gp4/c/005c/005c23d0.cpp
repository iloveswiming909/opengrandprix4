#include <gp4/gp4.h>

// Releases the image buffer held at +0x1c, then runs the empty routine 0x005ae990 on it
// (a destructor: the member's release followed by its empty base).
// FUNCTION: GP4 0x005c23d0
void __fastcall FUN_005c23d0(void* self, void* /*edx*/) {
    uint8_t* buffer = static_cast<uint8_t*>(self) + 0x1c;
    gp4::thiscall_<0x005cd720, int>(buffer);
    gp4::thiscall_<0x005ae990, void>(buffer);
}
GP4_IMPL(0x005c23d0, FUN_005c23d0, "thiscall(ptr[0x100]:{0x1c*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x30:u32{=0,1,2}, 0x38:nptr[0x40]:bytes}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
