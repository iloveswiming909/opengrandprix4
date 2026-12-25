#include <gp4/gp4.h>

// Ends the current render pass: when 0x006459f0 is -1 the D3D engine ends the render (argument 1),
// otherwise the render texture manager ends and pops its viewport render.
// FUNCTION: GP4 0x00499f20
void __cdecl FUN_00499f20() {
    if (GP4_GLOBAL(int32_t, 0x006459f0) != -1) {
        gp4::thiscall_<0x0045e740, void>(GP4_GLOBAL(void*, 0x00a51f9c));
        return;
    }
    gp4::thiscall_<0x0044c4c0, void>(GP4_GLOBAL(void*, 0x00a4dc28), 1);
}
GP4_IMPL(0x00499f20, FUN_00499f20, "cdecl() -> void; gfields={0x006459f0:i32{=-1,0},0x00a51f9c:ptr[0x100]:{4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8,0x24b9:u8{=0}},0x1c:i32[0..3],0x40:i32{=-1,0,1}},0x00a4dc28:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8}}")
