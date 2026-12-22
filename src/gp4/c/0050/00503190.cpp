#include <gp4/gp4.h>
#include <gp4/x87.h>

// FUNCTION: GP4 0x00503190
void __stdcall Options_FormatMillimetres(int kind, int value) {
    using namespace gp4::x87;
    char buffer[0x20];
    double mm = narrow(ext_i32(value) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x0066b94c), mm);
    int slot;
    if (kind == 0x29) slot = 0x287;
    else if (kind == 0x2a) slot = 0x288;
    else if (kind == 0x2b) slot = 0x289;
    else if (kind == 0x2c) slot = 0x28a;
    else return;
    gp4::Regs c{};
    const uint32_t args[2] = {(uint32_t)slot, (uint32_t)(uintptr_t)buffer};
    gp4::call_regs_cdecl(0x005b4b50, c, args);
}
GP4_IMPL(0x00503190, Options_FormatMillimetres, "stdcall(i32{=0x29,0x2a,0x2b,0x2c,0x2d}, i32[-1000..1000]) -> void")
