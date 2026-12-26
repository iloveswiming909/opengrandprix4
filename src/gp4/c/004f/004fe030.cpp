#include <gp4/gp4.h>

// For each of the count list entries, routes the entry's state byte (selected by the first byte
// of its string: 1 -> 0xffffff00, 2 -> 0xff, otherwise 0) and the string itself into the GUI
// manager bridge (channel 0x8b6), bracketed by bridge open/close calls.
// FUNCTION: GP4 0x004fe030
void __stdcall FUN_004fe030(uint32_t count, char** list) {
    char buf[0x104];
    gp4::cdecl_<0x005b4650, int>(0x8b6);
    for (uint32_t i = 0; i < count; i++) {
        int mode;
        const char first = *list[i];
        if (first == 1) {
            mode = -0x100;
        } else {
            mode = static_cast<int>((0u - static_cast<uint32_t>(first != 2)) & 0xff0000u) - 0xff0001;
        }
        gp4::cdecl_<0x005b4e30, void>(0x8b6, static_cast<int32_t>(i), mode);
        gp4::stdcall_<0x004fdcf0, void>(list[i], buf, 0x104);
        gp4::cdecl_<0x005b4620, void>(0x8b6, static_cast<int32_t>(i), 0, buf);
    }
    gp4::cdecl_<0x005b4b30, int>(0x1c0, 0);
}
GP4_IMPL(0x004fe030, FUN_004fe030, "stdcall(i32[0..21], ptr[0x60]:{0*22/4:ptr[0x40]:{0:u8{=0,1,2,0x20,0x41,0x61}}}) -> void")
