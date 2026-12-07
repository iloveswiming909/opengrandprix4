#include <gp4/gp4.h>

// When the object pointer at 0x00b2dd0c is set, forwards its five arguments to the stdcall 0x005b7830
// (which looks the first one up in the control table); returns 0 (al) otherwise.
// FUNCTION: GP4 0x005b4c60
uint8_t __cdecl FUN_005b4c60(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
    void* obj = GP4_GLOBAL(void*, 0x00b2dd0c);
    if (obj == nullptr) {
        return 0;
    }
    return gp4::stdcall_<0x005b7830, uint8_t>(a0, a1, a2, a3, a4);
}
GP4_IMPL(0x005b4c60, FUN_005b4c60, "cdecl(i32[0..0x38], i32, i32, i32, i32) -> u8; gfields={0x00b2dd0c:nptr[0x58]:bytes, 0x00b3d52c*57/4:nptr[0x40]:{0x30:i32{=0,1,2}}}")
