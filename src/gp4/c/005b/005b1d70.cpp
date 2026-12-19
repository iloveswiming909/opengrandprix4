#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005b1d70 {
    uint8_t Pad00[4];
    uint16_t Duration04;
    uint8_t Pad06[0x24];
    uint16_t Target2a;
    int32_t Target2c;
    uint8_t Pad30[2];
    uint16_t Start32;
    int32_t Start34;
    int32_t Cur38;
    int32_t Cur3c;
};
#pragma pack(pop)

// Interpolates the two current values (+0x3c, +0x38) between start (+0x34, +0x32) and target
// (+0x2c, +0x2a) at step `t` of a total of +4 steps; the +0x38 value is clamped to 0..10000.
// FUNCTION: GP4 0x005b1d70
void __fastcall FUN_005b1d70(Unknown_005b1d70* self, void* /*edx*/, uint32_t step) {
    const uint16_t total = self->Duration04;
    if (total == 0) {
        self->Cur3c = self->Target2c;
        self->Cur38 = self->Target2a;
        return;
    }
    if (static_cast<uint16_t>(step) > total) step = total;
    const int32_t t = static_cast<int32_t>(step & 0xffff);
    const int32_t start = self->Start34;
    self->Cur3c = ((self->Target2c - start) / static_cast<int32_t>(total)) * t + start;
    const gp4::x87::Ext e = gp4::x87::ext_i32(static_cast<int32_t>(total)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424));
    gp4::Regs rr = {};
    rr.st_in = 1;
    gp4::x87::set_in_st(rr, 0, e);
    gp4::call_regs(0x005daabc, rr);
    int32_t n = static_cast<int32_t>(rr.eax);
    if (n == 0) n = 1;
    if (t < n) {
        const int16_t diff = static_cast<int16_t>(self->Target2a - self->Start32);
        const int16_t q = static_cast<int16_t>(static_cast<int32_t>(diff) / n);
        self->Cur38 = static_cast<int32_t>(q) * t + self->Start32;
    } else {
        self->Cur38 = self->Target2a;
    }
    if (self->Cur38 > 10000) self->Cur38 = 10000;
    if (self->Cur38 < 0) self->Cur38 = 0;
}
GP4_IMPL(0x005b1d70, FUN_005b1d70, "thiscall(ptr[0x50]:{4:u16{=0,1,3,10,200}, 0x2a:u16[0..20000], 0x2c:i32[-100000..100000], 0x32:u16[0..20000], 0x34:i32[-100000..100000]}, u32[0..300]) -> void")
