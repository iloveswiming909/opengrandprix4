#include <gp4/gp4.h>

// Writes `value` as four big-endian bytes at `bytes`; returns the value (left in eax).
// FUNCTION: GP4 0x005b1510
uint32_t __stdcall FUN_005b1510(uint8_t* bytes, uint32_t value) {
    bytes[0] = (uint8_t)(value >> 24);
    bytes[1] = (uint8_t)(value >> 16);
    bytes[2] = (uint8_t)(value >> 8);
    bytes[3] = (uint8_t)value;
    return value;
}
GP4_IMPL(0x005b1510, FUN_005b1510, "stdcall(ptr[0x10]:bytes, u32) -> u32")
