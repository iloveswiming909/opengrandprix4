#include <gp4/gp4.h>

// Calls FUN_005b4620(0x1320, i, 0, record) for each of the DAT_00b1b3e0 records of 0x34 bytes
// at 0x00ae6b78.
// FUNCTION: GP4 0x00507840
void __cdecl FUN_00507840() {
    for (int i = 0; i < GP4_GLOBAL(int32_t, 0x00b1b3e0); ++i) {
        gp4::cdecl_<0x005b4620, void>(0x1320, i, 0, GP4_ARRAY(uint8_t, 0x00ae6b78) + i * 0x34);
    }
}
GP4_IMPL(0x00507840, FUN_00507840, "cdecl() -> void; gfields={0x00b1b3e0:i32[0..4], 0x00b2dd0c:nptr[0x100]:bytes, 0x00b421ac:ptr[0x40]:{0x30:i32{=0,1}}}")
