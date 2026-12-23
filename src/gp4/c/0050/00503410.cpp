#include <gp4/gp4.h>

#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)

// Passes the track index to 0x005b4b30 with id 0x200.
// FUNCTION: GP4 0x00503410
void __cdecl FUN_00503410() {
    gp4::cdecl_<0x005b4b30, void>(0x200, trackIndex);
}
GP4_IMPL(0x00503410, FUN_00503410, "cdecl() -> void; gfields={0x007ad894:i32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
