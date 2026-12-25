#include <gp4/gp4.h>

// Reads the object's six dwords (+0x0c, +0x10, +0x14, +0x18, +0x04, +0x08, in that order) from a stream.
// FUNCTION: GP4 0x005c2470
void __fastcall FUN_005c2470(uint8_t* self, void* /*edx*/, int32_t stream) {
    gp4::cdecl_<0x005c2890, void>(self + 0xc, 4, 1, stream);  // Stream_ReadBuffer
    gp4::cdecl_<0x005c2890, void>(self + 0x10, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 0x14, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 0x18, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 4, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 8, 4, 1, stream);
}
GP4_IMPL(0x005c2470, FUN_005c2470, "thiscall(ptr[0x100]:bytes, i32[0..3]) -> void; gfields={0x00b4771b*4/1:u8{=0,0,1}, 0x00b476b0*4/4:i32[0x40..0x100], 0x00b476d0*4/4:i32[0..0x40], 0x00b47670*4/4:ptr[0x1000]:bytes}")
