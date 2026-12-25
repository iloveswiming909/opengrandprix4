#include <gp4/gp4.h>

// Forwards the constant 0x14af to FUN_005b4cc0 (a no-op while the GUI manager pointer is null).
// FUNCTION: GP4 0x004fe4d0
void __cdecl FUN_004fe4d0() {
    gp4::cdecl_<0x005b4cc0, void>(0x14af);
}
GP4_IMPL(0x004fe4d0, FUN_004fe4d0, "cdecl() -> void; gfields={0x00b2dd0c:nptr[0x58]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0x30:i32{=0xf,0,1}, 0x3c4:i32{=0}}}")
