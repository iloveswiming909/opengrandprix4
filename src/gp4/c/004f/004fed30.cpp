#include <gp4/gp4.h>

#define g_nMenuBridge_TargetControlId GP4_GLOBAL(uint32_t, 0x00aa357c)

// Fills up to 8 rows of the current target list with the race result order.
// FUNCTION: GP4 0x004fed30
void __cdecl FUN_004fed30() {
    gp4::stdcall_<0x004fed40, void>(g_nMenuBridge_TargetControlId, 8);
}
GP4_IMPL(0x004fed30, FUN_004fed30, "cdecl() -> void; gfields={0x00831a61:i32[0..6], 0x007c31dc*8/1:u8{=1,2,3,0x16,0x41}, 0x0083595e*8/4:u32{=0x0066a0c8,0x0066a0ec,0x0066a0f4}, 0x00aa357c:u32{=0,1,2,3}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}}")
