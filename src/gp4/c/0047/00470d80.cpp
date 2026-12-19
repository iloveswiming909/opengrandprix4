#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00470d80 {
    uint8_t Unknown00[0xcb4];
    uint32_t SizeCb4;
    uint32_t SizeCb8;
};
#pragma pack(pop)

// Rounds a value up to a power of two, capped at 0x200.
static uint32_t PowerOfTwoCap(uint32_t n) {
    uint32_t p = 1;
    while (p <= n) {
        p += p;
        if (p > 0x200) return 0x200;
    }
    return p;
}

// Computes the two texture-size fields (+0xcb4, +0xcb8) from `scale` and the float globals 0x5f07b0,
// 0x5f07ac, 0x5f07a8, each truncated by __ftol (0x005daabc) and rounded up to a power of two (max 0x200).
// The second argument is unused.
// FUNCTION: GP4 0x00470d80
void __fastcall FUN_00470d80(Unknown_00470d80* self, void* /*edx*/, int32_t scale, int32_t /*unused*/) {
    using namespace gp4::x87;
    const Ext base = ext_i32(scale) * ext_f32(GP4_GLOBAL(float, 0x005f07b0));
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, ext_f32(GP4_GLOBAL(float, 0x005f07ac)) * base);
    gp4::call_regs(0x005daabc, c);
    self->SizeCb4 = PowerOfTwoCap(c.eax);
    gp4::Regs d = {};
    d.st_in = 1;
    set_in_st(d, 0, base * ext_f32(GP4_GLOBAL(float, 0x005f07a8)));
    gp4::call_regs(0x005daabc, d);
    self->SizeCb8 = PowerOfTwoCap(d.eax);
}
GP4_IMPL(0x00470d80, FUN_00470d80, "thiscall(ptr[0x100]:bytes, i32[0..100000], i32) -> void")
