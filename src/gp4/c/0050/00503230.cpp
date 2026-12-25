#include <gp4/gp4.h>

// Formats the front (kind 45) or rear (kind 46) anti-roll bar value for the setup screen.
// FUNCTION: GP4 0x00503230
void __stdcall FUN_00503230(int kind, int index) {
    char buffer[0x20];
    if (kind == 0x2d) {
        gp4::Regs c{};
        c.eax = gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x0066a0c8),
                                             GP4_ARRAY(uint32_t, 0x007ad8e8)[index], GP4_GLOBAL(uint32_t, 0x00836036));
        const uint32_t args[2] = {0x28b, (uint32_t)(uintptr_t)buffer};
        gp4::call_regs_cdecl(0x005b4b50, c, args);
    } else if (kind == 0x2e) {
        gp4::Regs c{};
        c.eax = gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x0066a0c8),
                                             GP4_ARRAY(uint32_t, 0x007ad8bc)[index], GP4_GLOBAL(uint32_t, 0x00836036));
        const uint32_t args[2] = {0x28c, (uint32_t)(uintptr_t)buffer};
        gp4::call_regs_cdecl(0x005b4b50, c, args);
    }
}
GP4_IMPL(0x00503230, FUN_00503230,
         "stdcall(i32{=0x2d,0x2e,0x2f}, i32[0..10]) -> void; gfields={0x00836036:u32{=0}}")
