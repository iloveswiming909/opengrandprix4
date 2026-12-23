#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f09cc GP4_GLOBAL(float, 0x005f09cc)

static __forceinline int32_t Truncate_005af800(gp4::x87::Ext value) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);  // CRT __ftol
    return static_cast<int32_t>(c.eax);
}

// Writes `value` as text "NN.F" (two-digit whole part, one digit of fraction) into `out`, when `out`
// is not null.
// FUNCTION: GP4 0x005af800
void __stdcall FUN_005af800(char* out, float value) {
    using namespace gp4::x87;
    if (out != nullptr) {
        char text[12];
        int32_t whole = Truncate_005af800(ext_f32(value));
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed1e0), whole);
        out[0] = text[0];
        out[1] = text[1];
        out[2] = '.';
        int32_t fraction = Truncate_005af800((ext_f32(value) - ext_i32(whole)) * ext_f32(DAT_005f09cc));
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x009ed1dc), fraction);
        out[3] = text[0];
        out[4] = 0;
    }
}
GP4_IMPL(0x005af800, FUN_005af800, "stdcall(nptr[0x10]:bytes, f32[-99..999]) -> void")
