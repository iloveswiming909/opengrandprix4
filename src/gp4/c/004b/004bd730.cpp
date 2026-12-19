#include <gp4/gp4.h>

// Constructor: initialises the eight sub-objects at +0x1b1c..+0x1b38 (stride 4); returns this.
// FUNCTION: GP4 0x004bd730
uint8_t* __fastcall FUN_004bd730(uint8_t* self) {
    for (int offset = 0x1b1c; offset <= 0x1b38; offset += 4) {
        gp4::thiscall_<0x005c0250, int>(self + offset);
    }
    return self;
}
GP4_IMPL(0x004bd730, FUN_004bd730, "thiscall(ptr[0x1b40]:bytes) -> u32")
