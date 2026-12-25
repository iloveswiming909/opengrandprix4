#include <gp4/gp4.h>

// Enables or disables three menu controls (0xc69, 0xc65, 0xc6a) and two more (0x11e, 0x11f)
// according to the flag bytes at 0x007ab190..0x007ab195.
// FUNCTION: GP4 0x005015e0
void __cdecl FUN_005015e0() {
    if (GP4_GLOBAL(uint8_t, 0x007ab195) == 0) {
        gp4::cdecl_<0x005b4da0, void>(0xc69, 0);
        gp4::cdecl_<0x005b4da0, void>(0xc65, 0);
        gp4::cdecl_<0x005b4da0, void>(0xc6a, 0);
        GP4_GLOBAL(uint8_t, 0x007ab192) = 0;
    } else if (GP4_GLOBAL(uint8_t, 0x007ab192) == 0) {
        gp4::cdecl_<0x005b4da0, void>(0xc65, 0);
        gp4::cdecl_<0x005b4da0, void>(0xc6a, 0);
    } else {
        gp4::cdecl_<0x005b4da0, void>(0xc69, 1);
        gp4::cdecl_<0x005b4da0, void>(0xc65, 1);
        gp4::cdecl_<0x005b4da0, void>(0xc6a, 1);
        if (GP4_GLOBAL(uint8_t, 0x007ab191) == 0) {
            gp4::cdecl_<0x005b4b30, void>(0x11f, 0);
            gp4::cdecl_<0x005b4da0, void>(0xc65, 0);
        }
    }
    if (GP4_GLOBAL(uint8_t, 0x007ab190) == 0) {
        gp4::cdecl_<0x005b4da0, void>(0x11e, 0);
        gp4::cdecl_<0x005b4b30, void>(0x11e, 0);
        GP4_GLOBAL(uint8_t, 0x007ab18f) = 0;
    }
}
GP4_IMPL(0x005015e0, FUN_005015e0, "cdecl() -> void; gfields={0x007ab190:u8{=0,1}, 0x007ab191:u8{=0,1}, 0x007ab192:u8{=0,1}, 0x007ab195:u8{=0,1}}")
