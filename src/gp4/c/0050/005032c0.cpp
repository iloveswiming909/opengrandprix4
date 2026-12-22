#include <gp4/gp4.h>

// FUNCTION: GP4 0x005032c0
void __stdcall Options_FormatIntUnit(int kind, int value) {
    char buffer[0x20];
    gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x0066a0c8), value * 10, GP4_GLOBAL(uint32_t, 0x00836036));
    int slot;
    if (kind == 0x25) slot = 0x2ca;
    else if (kind == 0x26) slot = 0x2cb;
    else if (kind == 0x27) slot = 0x2cc;
    else if (kind == 0x28) slot = 0x2cd;
    else return;
    gp4::Regs c{};
    const uint32_t args[2] = {(uint32_t)slot, (uint32_t)(uintptr_t)buffer};
    gp4::call_regs_cdecl(0x005b4b50, c, args);
}
GP4_IMPL(0x005032c0, Options_FormatIntUnit, "stdcall(i32{=0x25,0x26,0x27,0x28,0x29}, i32[-1000..1000]) -> void; gfields={0x00836036:u32{=0}}")
