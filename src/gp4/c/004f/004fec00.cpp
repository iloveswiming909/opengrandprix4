#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fec00
void __cdecl FUN_004fec00() {
    gp4::stdcall_<0x004fec10, void>(0xec4, 6);
}
GP4_IMPL(0x004fec00, FUN_004fec00, "cdecl() -> void; globals=layout=items_0054d7c0+script_0053afa7+script_0054d798+script_0052ad37; gfields={0x00831a65:i32[0..6], 0x00831a69*8/1:u8{=0,1,2,3,0x41}, 0x0083595e*8/4:u32{=0x0066a0ec,0x0066a0f4}, 0x007c3184*4/4:u32{=0,59999,3723004}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b4103c:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}}")
