#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00482d00 {
    uint8_t unknown00[0x68];
    uint32_t memory;
    uint8_t unknown6c[0x20];
    int32_t ready;
    uint8_t unknown90[0x100];
    uint8_t curve[3][0x100];
    uint8_t unknown490[0x40498 - 0x490];
    uint32_t engine;
    uint8_t unknown4049c[4];
    int32_t unknown404a0;
};
#pragma pack(pop)
enum { kEntries = 0x100 };

// scale * base to the power of index, cut off to a whole number.
static __declspec(noinline) uint8_t Point(const double& base, int32_t index)
{
    gp4::Regs power = {};
    power.st_in = 2;
    power.st_out = 1;
    gp4::x87::set_in_st(power, 0, gp4::x87::ext_i32(index));
    gp4::x87::set_in_st(power, 1, gp4::x87::ext(base));
    gp4::call_regs(0x005dbcd0, power);  // pow
    gp4::Regs whole = {};
    whole.st_in = 1;
    gp4::x87::set_in_st(whole, 0, gp4::x87::out_st(power, 0) * gp4::x87::ext(GP4_GLOBAL(double, 0x005f0910)));
    gp4::call_regs(0x005daabc, whole);  // _ftol
    return static_cast<uint8_t>(whole.eax);
}

static __declspec(noinline) void Fill(uint8_t* curve, const double& base, int32_t& index)
{
    for (index = 0; index < kEntries; ++index) curve[index] = Point(base, index);
}

// The original counts in the stack slot of its argument, which the caller owns no more.
static __declspec(noinline) void Prepare(Unknown_00482d00* self, uint32_t& engine)
{
    self->engine = engine;
    if (self->ready == 1) return;
    if (self->memory == 0) gp4::cdecl_<0x005db0da, void>(0x23232323);
    int32_t& index = reinterpret_cast<int32_t&>(engine);
    Fill(self->curve[0], GP4_GLOBAL(double, 0x005f0918), index);
    Fill(self->curve[1], GP4_GLOBAL(double, 0x005f0908), index);
    Fill(self->curve[2], GP4_GLOBAL(double, 0x005f0900), index);
    gp4::thiscall_<0x00483110, void>(self);
    self->unknown404a0 = 15;
    self->ready = 1;
}

// Notes the engine and, the first time, builds three curves that fall off at different rates and loads the textures.
// FUNCTION: GP4 0x00482d00
void __fastcall FUN_00482d00(Unknown_00482d00* self, void* /*edx*/, uint32_t engine) { Prepare(self, engine); }
GP4_IMPL(0x00482d00, FUN_00482d00, "thiscall(ptr[0x40600]:{0x68:u32{=1,0}, 0x8c:i32{=0,0,1}, 0x190*0x300/1:u8, 0x404a0:u32}, u32) -> void; cases=48; wall=3600; model=0x483110")
