#include <gp4/gp4.h>

// FUNCTION: GP4 0x0050a2f0
int32_t __cdecl FUN_0050a2f0(void* device, void* name, void* out, uint32_t levels) {
    char path[260];
    gp4::cdecl_<0x0050a690, int32_t>(path, name);
    return gp4::cdecl_<0x00464bb0, int32_t>(device, gp4::stdcall_<0x0046b070, int32_t>(path), -1, -1, 1, 0,
                                            levels, 1, 0x70004, 0x70004, 0, 0, 0, out);
}
GP4_IMPL(0x0050a2f0, FUN_0050a2f0, "cdecl(nptr[16]:com=IDirect3DDevice8, ptr[0x48]:{0*32/1:u8{=0x41,0x62,0x2e,0}}, nptr[0x10]:bytes, u32) -> i32")
