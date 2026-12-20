#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_005fa110 GP4_GLOBAL(float, 0x005fa110)

#pragma pack(push, 1)
struct Unknown_005bafe0 {
    uint8_t Unknown00[0x20];
    uint8_t Clock20[4];
    float Time24;
    float PrevTime28;
    float Fade2c;
    float Duration30;
    uint8_t Restart34;
};
#pragma pack(pop)

static gp4::x87::Ext ReadClock(Unknown_005bafe0* self) {
    gp4::Regs c = {};
    c.ecx = (uint32_t)&self->Clock20;
    c.st_out = 1;
    gp4::call_regs(0x005c0260, c);
    return gp4::x87::out_st(c, 0);
}

static int32_t FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Advances a timed fade: reads the scaled clock, turns the elapsed time over the duration into a squared
// 0..1 fade value at +0x2c, draws the quad with that alpha (callee 0x005cce40/0x005ccda0), and returns
// 1 while the fade is still below 1.0, else 0 (arming the restart byte at +0x34).
// FUNCTION: GP4 0x005bafe0
int32_t __fastcall FUN_005bafe0(Unknown_005bafe0* self, void* /*edx*/, int32_t invert) {
    using namespace gp4::x87;
    self->PrevTime28 = self->Time24;
    self->Fade2c = 0.0f;
    if (self->Restart34 != 0) {
        self->Time24 = narrow_f32(ReadClock(self));
        self->Restart34 = 0;
    }
    Ext t = ReadClock(self);
    self->PrevTime28 = narrow_f32(t);
    if (!(fcom(t, ext_f32(self->Time24)) & 0x4000)) {
        self->Fade2c = narrow_f32((t - ext_f32(self->Time24)) / ext_f32(self->Duration30));
    }
    Ext x = ext_f32(self->Fade2c);
    Ext x2 = x * x;
    self->Fade2c = narrow_f32(x2);
    if (!(fcom(x2, ext_f32(DAT_005fa0d0)) & 0x4100)) {
        self->Fade2c = 1.0f;
    } else if (fcom(x2, ext_f32(DAT_005fa0c4)) & 0x0100) {
        self->Fade2c = 0.0f;
    }
    uint32_t fadeBits = *reinterpret_cast<uint32_t*>(&self->Fade2c);
    Ext v;
    if ((invert & 0xff) != 0) {
        v = ext_f32(self->Fade2c);
    } else {
        v = ext_f32(DAT_005fa0d0) - ext_f32(self->Fade2c);
    }
    int32_t alpha = FloatToInt(v * ext_f32(DAT_005fa110));
    gp4::Regs r = {};
    gp4::Regs q = {};
    q.eax = fadeBits;
    q.ecx = (uint32_t)self;
    const uint32_t args[2] = {fadeBits, (uint32_t)alpha << 24};
    gp4::call_regs_stdcall(0x005cce40, q, args);
    r.eax = q.eax;
    r.ecx = (uint32_t)self;
    gp4::call_regs(0x005ccda0, r);
    // fnstsw ax leaves the status word's high byte in ah, which the callers see in eax.
    const uint32_t status = fcom(ext_f32(self->Fade2c), ext_f32(DAT_005fa0d0)) & 0x4500u;
    const uint32_t upper = (r.eax & 0xffff0000u) | status;
    if (status & 0x0100u) {
        return (int32_t)(upper | 1u);
    }
    self->Restart34 = 1;
    return (int32_t)upper;
}
GP4_IMPL(0x005bafe0, FUN_005bafe0, "thiscall(ptr[0x40]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1c:u8, 0x24:u32{0x7fc00000,0,0x3f800000,0x40000000}, 0x30:u32{0x7fc00000,0x3f800000,0x40800000,0x3e800000,0x3f000000},0x34:u8{=0,1}}, u8{=0,1}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
