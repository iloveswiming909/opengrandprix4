#include <gp4/gp4.h>

// Stores the low byte of the argument at 0x00abc0fc and, when the dword at 0x00abc07c is set, sends the
// argument and the flag at 0x00828168 (as 0/1) through FUN_005b4df0. The flag byte is built in the
// argument's own slot, so it is sent with the upper 24 bits of the argument.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00503670
void __stdcall MenuBridge_SetJoystickMenuControl(uint32_t value) {
    GP4_GLOBAL(uint8_t, 0x00abc0fc) = static_cast<uint8_t>(value);
    if (GP4_GLOBAL(uint32_t, 0x00abc07c) != 0) {
        uint32_t flag = value & 0xffffff00u;
        if (GP4_GLOBAL(uint8_t, 0x00828168) != 0) {
            flag |= 1u;
        }
        gp4::cdecl_<0x005b4df0, void>(value, flag);
    }
}
GP4_IMPL(0x00503670, MenuBridge_SetJoystickMenuControl, "stdcall(u32) -> void; gfields={0x00abc07c:u32{=0,1}, 0x00828168:u8{=0,1,2}, 0x00b2dd0c:nptr[0x2800]:bytes}")
