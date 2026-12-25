#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005d4f50 {
    uint8_t Unknown00[0x8c];
    float Value08c;
    float Value090;
    uint8_t Unknown094[0xdc];
    int32_t Value170;
    uint8_t Unknown174[0x34];
    float Value1a8;
    float Value1ac;
};
#pragma pack(pop)

// Scales (limit - 2 * margin) and passes it to 0x005d4de0. Mode 1 at +0x170 uses the pair
// +0x8c / +0x1a8, otherwise +0x90 / +0x1ac. edx is left to the callee.
// FUNCTION: GP4 0x005d4f50
void __cdecl FUN_005d4f50(gp4::Regs* r, float scale) {
    using namespace gp4::x87;
    const Unknown_005d4f50* self = reinterpret_cast<const Unknown_005d4f50*>(r->ecx);
    float v;
    if (self->Value170 == 1) {
        Ext twice = ext_f32(self->Value1a8);
        twice = twice + twice;
        v = narrow_f32((ext_f32(self->Value08c) - twice) * ext_f32(scale));
    } else {
        Ext twice = ext_f32(self->Value1ac);
        twice = twice + twice;
        v = narrow_f32((ext_f32(self->Value090) - twice) * ext_f32(scale));
    }
    union { float f; uint32_t u; } bits;
    bits.f = v;
    const uint32_t args[1] = {bits.u};
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    gp4::call_regs_stdcall(0x005d4de0, c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005d4f50, FUN_005d4f50, "regs(ecx:ptr[0x1e0]:{*bytes, 0x8c:f32, 0x90:f32, 0x160:u32{=0}, 0x1d9:u8{=0}, 0x170:u32{=0,1,1,2}, 0x1a8:f32, 0x1ac:f32}, edx:u32, arg0:f32) -> (eax, edx); pop=4")
