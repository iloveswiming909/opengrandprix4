#include <gp4/gp4.h>

// Finds the end of the NUL-terminated string, walks back to the last '.', zeroes the byte two past it
// (keeping a 1-char extension) and returns the pointer to that '.'.
// FUNCTION: GP4 0x005ba100
uint8_t* __stdcall FUN_005ba100(uint8_t* text) {
    if (*text != 0) {
        uint8_t next;
        do {
            next = text[1];
            text++;
        } while (next != 0);
    }
    while (*text != 0x2e) {
        text--;
    }
    text[2] = 0;
    return text;
}
GP4_IMPL(0x005ba100, FUN_005ba100, "stdcall(ptr[0x40]:{0:u8{=0x2e}, 1*0x3e/1:u8{=0x41,0x42,0x2e,0}}) -> u32")
