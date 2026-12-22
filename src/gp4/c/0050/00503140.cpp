#include <gp4/gp4.h>
#include <gp4/x87.h>

// Formats "%2.3f : %2.3f" with (C - v, v) where v = (float)arg * scale + bias (x87 extended intermediate), into a
// 0x20-byte stack buffer, then hands the text to 0x005b4b50 (slot 0x286).
// FUNCTION: GP4 0x00503140
void __stdcall Options_FormatScaledPair(int value) {
    using namespace gp4::x87;
    char buffer[0x20];
    Ext v = ext_i32(value) * ext_f32(GP4_GLOBAL(float, 0x005f06e0)) + ext_f32(GP4_GLOBAL(float, 0x005f0a50));
    double second = narrow(v);
    double first = narrow(ext_f32(GP4_GLOBAL(float, 0x005f051c)) - v);
    gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x0066b93c), first, second);
    gp4::Regs c{};
    const uint32_t args[2] = {0x286u, (uint32_t)(uintptr_t)buffer};
    gp4::call_regs_cdecl(0x005b4b50, c, args);
}
GP4_IMPL(0x00503140, Options_FormatScaledPair, "stdcall(i32[-1000..1000]) -> void")
