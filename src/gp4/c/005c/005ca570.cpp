#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Slot 22 of Class_005fa2f8: forwards both arguments to virtual slot 0x58 of the member at +0x180.
// When the float at +0x90 minus twice the float at +0x3b4 is below (or unordered with) the float at
// +0x170 (80-bit compare), stores -((+0x170) - ((+0x90) - 2 * (+0x3b4))) * (the member's 0x005d4fe0
// quotient, kept at 80 bits in st0) at +0x178. Always returns 1.
// FUNCTION: GP4 0x005ca570
uint8_t __fastcall FUN_005ca570(Class_005fa2f8* self, void* /*edx*/, int32_t first, int32_t second) {
    using namespace gp4::x87;
    void* member = &self->member_180;
    typedef uint8_t(__fastcall * Slot)(void*, void*, int32_t, int32_t);
    (*reinterpret_cast<Slot**>(member))[0x58 / 4](member, 0, first, second);
    Ext twice = ext_f32(GP4_FIELD(float, self, 0x3b4));
    twice = twice + twice;
    Ext limit = ext_f32(self->field_90) - twice;
    if (fcom(limit, ext_f32(GP4_FIELD(float, self, 0x170))) & 0x0100) {
        gp4::Regs r = {};
        r.ecx = reinterpret_cast<uint32_t>(member);
        r.st_out = 1;
        gp4::call_regs(0x005d4fe0, r);
        Ext quotient = out_st(r, 0);
        Ext again = ext_f32(self->field_90) - twice;
        Ext diff = ext_f32(GP4_FIELD(float, self, 0x170)) - again;
        GP4_FIELD(float, self, 0x178) = narrow_f32(fchs(diff * quotient));
    }
    return 1;
}
GP4_IMPL(0x005ca570, FUN_005ca570, "thiscall(ptr[0x400]:{0x90:f32{=0.25,1.0,4.0,-2.0,10.0,1073741824.0,0.1}, 0x170:f32{=0.25,1.0,4.0,-2.0,10.0,1073741824.0,0.7}, 0x3b4:f32{=0.25,1.0,-2.0,9.313225746154785e-10,0.3}, 0x180:u32{=0x005fa8cc}, 0x359:u8{=0,1}, 0x2e0:nptr[0x120]:{0x11c:u32{=0,1}}, 0x2e4:nptr[0x120]:{0x11c:u32{=0,1}}, 0x2f0:i32{=0,1,2}, 0x2f4:f32{=1.0,3.0,0.1,7.7}, 0x334:i32{=0,1065353216}, 0x338:i32{=0,1065353216,1073741824}, 0x33c:f32{=3.0,7.0,0.3}, 0x318:i32{=0,1}, 0x31c:i32{=0,1}}, i32[-100..100], i32) -> u8")
// audit 2026-12-11: 80-bit compare and callee quotient kept in Ext (was narrowed to double)
