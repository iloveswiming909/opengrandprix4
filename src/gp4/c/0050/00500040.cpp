#include <gp4/gp4.h>

#define g_bSession_ExitReasonBits GP4_GLOBAL(uint8_t, 0x007c2ead)

// When either of exit reason bits 0x60 is set, passes (0xcd, 0) to 0x005b4ac0.
// FUNCTION: GP4 0x00500040
void __cdecl FUN_00500040() {
    if (g_bSession_ExitReasonBits & 0x60) {
        gp4::cdecl_<0x005b4ac0, void>(0xcd, 0);
    }
}
GP4_IMPL(0x00500040, FUN_00500040, "cdecl() -> void; gfields={0x007c2ead:u8{=0,0x20,0x40,0x60,0x9f,0xff}, 0x00b2dd0c:nptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}}, 0x009ed5b4:u32{=0,2,4}}")
