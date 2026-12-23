#include <gp4/gp4.h>

// Stores the negated byte at 0x007a8de1 (zero-extended) in 0x009e16a8, then stores in 0x009e16b8
// the dword at 0x009e16bc with that byte subtracted from its low byte, minus 0x009e16a8, cut to
// 16 bits.
// FUNCTION: GP4 0x0050b253
void __cdecl FUN_0050b253() {
    GP4_GLOBAL(uint32_t, 0x009e16a8) = static_cast<uint8_t>(0 - GP4_GLOBAL(uint8_t, 0x007a8de1));
    uint32_t angles = GP4_GLOBAL(uint32_t, 0x009e16bc);
    angles = (angles & 0xffffff00u) | static_cast<uint8_t>(angles - GP4_GLOBAL(uint8_t, 0x007a8de1));
    GP4_GLOBAL(uint32_t, 0x009e16b8) = (angles - GP4_GLOBAL(uint32_t, 0x009e16a8)) & 0xffffu;
}
GP4_IMPL(0x0050b253, FUN_0050b253, "cdecl() -> void; globals=fuzz:i32; gfields={0x007a8de1:u8, 0x009e16bc:u32}")
