#include <gp4/gp4.h>

// Runs 0x005cadd0 on the object for the handle, then reads one 4-byte item from the handle into each of the
// dwords at +0x18 and +0x1c (0x005c2890); returns the last read's result.
// FUNCTION: GP4 0x005cb0c0
uint32_t __fastcall FUN_005cb0c0(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005cadd0, void>(self, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(self + 0x18, 4, 1, handle);
    return gp4::cdecl_<0x005c2890, uint32_t>(self + 0x1c, 4, 1, handle);
}
GP4_IMPL(0x005cb0c0, FUN_005cb0c0, "thiscall(ptr[0x100]:bytes, i32[0..7]) -> u32; gfields={0x00b2ec24:i32{=0,0x420,0x421,0x500}, 0x00b47670*32/4:ptr[0x100]:bytes, 0x00b476b0*32/4:i32{=4,5,8,16,40}, 0x00b476d0*32/4:i32{=0,1,2,3}, 0x00b4771b*8/1:u8{=0,0,1}}")
