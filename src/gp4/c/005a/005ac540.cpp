#include <gp4/gp4.h>

// Byte-swaps the low 16 bits of `value` in place and writes those 2 bytes to `file` through 0x004d47b0.
// FUNCTION: GP4 0x005ac540
uint32_t __cdecl FUN_005ac540(uint32_t file, uint32_t value) {
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    const uint8_t lowByte = static_cast<uint8_t>(value);
    const uint8_t highByte = static_cast<uint8_t>(value >> 8);
    bytes[1] = lowByte;
    bytes[0] = highByte;
    return gp4::cdecl_<0x004d47b0, uint32_t>(file, reinterpret_cast<uint32_t>(bytes), 2u);
}
GP4_IMPL(0x005ac540, FUN_005ac540, "cdecl(u32{=0x9edc80}, u32) -> u32; globals=layout=crtw_009edc80")
