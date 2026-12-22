#include <gp4/gp4.h>

// Clears slot 0x12d0 (0x005b4650), then registers entries 0..count-1 with 0x005b4620: for each index it passes
// the 0x18-byte record at table[bytes[index]] (table pointer at 0x0066a658).
// FUNCTION: GP4 0x004fe2f0
void __stdcall Options_RegisterEntries(int count, const uint8_t* indices) {
    {
        gp4::Regs c{};
        const uint32_t args[1] = {0x12d0u};
        gp4::call_regs_cdecl(0x005b4650, c, args);
    }
    for (int i = 0; i < count; i++) {
        const uint8_t* table = GP4_GLOBAL(const uint8_t*, 0x0066a658);
        gp4::Regs c{};
        const uint32_t args[4] = {0x12d0u, (uint32_t)i, 0u, (uint32_t)(uintptr_t)(table + (uint32_t)indices[i] * 0x18)};
        gp4::call_regs_cdecl(0x005b4620, c, args);
    }
}
GP4_IMPL(0x004fe2f0, Options_RegisterEntries, "stdcall(i32[0..3], ptr[0x10]:u8{=0,1,2}) -> void; gfields={0x0066a658:ptr[0x100]:bytes}")
