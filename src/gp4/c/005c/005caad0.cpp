#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// CRT __ftol (0x005daabc): fistp qword under a truncating control word; st0 in, eax out.
static int32_t ftol_005daabc(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Member call of Class_005fa2f8. When (field_8c + field_84) - (+0x3bc) is below or equal to the
// first argument it marks +0x174, resets the current index +0x3a0 to -1 and runs 0x005c8f50 on
// each of the +0x3c4 records (0x28 bytes each) at +0x3d8. Otherwise, while DAT_00b4764c is clear,
// it folds the second argument into a candidate index ftol(((+0x3b4-adjusted value) - +0x178) /
// +0x168): an in-range, changed index is stored at +0x3a0, applied to the table entries and queued
// as a kind-0xe record through 0x005b7bf0 on the object at 0x00b2ea18. The marked/DAT-set paths end
// in a virtual slot 0x48 call on member_180 and, when (+0x90 - 2 * +0x3b4) is below +0x170, store
// -((+0x170) - ((+0x90) - 2 * (+0x3b4))) * (the 0x005d4fe0 quotient, kept at 80 bits) at +0x178.
// Returns 0 in al on every path.
// FUNCTION: GP4 0x005caad0
uint8_t __fastcall FUN_005caad0(Class_005fa2f8* self, void* /*edx*/, float param_2, float param_3) {
    using namespace gp4::x87;
    self->unk_174 = 0;
    const Ext head = (ext_f32(self->field_8c) + ext_f32(self->field_84)) -
                     ext_f32(GP4_FIELD(float, self, 0x3bc));
    if (fcom(head, ext_f32(param_2)) & 0x4100) {
        self->unk_174 = 1;
        GP4_FIELD(int32_t, self, 0x3a0) = -1;
        uint8_t* table = GP4_FIELD(uint8_t*, self, 0x3d8);
        for (int32_t i = 0; i < self->field_3c4; i++) {
            gp4::thiscall_<0x005c8f50, int32_t>(table + i * 0x28,
                                                GP4_FIELD(int32_t, self, 0x3a0));
        }
    } else if (GP4_GLOBAL(uint32_t, 0x00b4764c) == 0) {
        const Ext fVar1 = (ext_f32(param_3) - ext_f32(self->field_88)) -
                          ext_f32(GP4_FIELD(float, self, 0x3b4));
        const float stored = narrow_f32(fVar1);           // fst [esp+0x10] keeps the Ext in st0
        const Ext twice = ext_f32(GP4_FIELD(float, self, 0x3b4)) +
                          ext_f32(GP4_FIELD(float, self, 0x3b4));
        if ((fcom(fVar1, ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x0100) ||
            (fcom(ext_f32(self->field_90) - twice, ext_f32(stored)) & 0x0100)) {
            GP4_FIELD(int32_t, self, 0x3a0) = -1;
            uint8_t* table = GP4_FIELD(uint8_t*, self, 0x3d8);
            if (table != nullptr) {
                for (int32_t i = 0; i < self->field_3c4; i++) {
                    gp4::thiscall_<0x005c8f50, int32_t>(table + i * 0x28,
                                                        GP4_FIELD(int32_t, self, 0x3a0));
                }
            }
        } else {
            const int32_t idx = ftol_005daabc(
                (ext_f32(stored) - ext_f32(GP4_FIELD(float, self, 0x178))) /
                ext_f32(GP4_FIELD(float, self, 0x168)));
            if (idx < GP4_FIELD(int32_t, self, 0x160) &&
                idx != GP4_FIELD(int32_t, self, 0x3a0)) {
                GP4_FIELD(int32_t, self, 0x3a0) = idx;
                uint8_t* table = GP4_FIELD(uint8_t*, self, 0x3d8);
                for (int32_t i = 0; i < self->field_3c4; i++) {
                    gp4::thiscall_<0x005c8f50, int32_t>(table + i * 0x28,
                                                        GP4_FIELD(int32_t, self, 0x3a0));
                }
                gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 0xe,
                                                    static_cast<uint32_t>(self->field_28), 0u,
                                                    static_cast<uint32_t>(idx), 0u);
            }
        }
        return 0;
    }
    void* member = &self->member_180;
    typedef uint32_t(__fastcall * Slot)(void*, void*, float, float);
    (*reinterpret_cast<Slot**>(member))[0x48 / 4](member, 0, param_2, param_3);
    Ext twice = ext_f32(GP4_FIELD(float, self, 0x3b4));
    twice = twice + twice;
    const Ext limit = ext_f32(self->field_90) - twice;
    if (fcom(limit, ext_f32(GP4_FIELD(float, self, 0x170))) & 0x0100) {
        gp4::Regs r = {};
        r.ecx = reinterpret_cast<uint32_t>(member);
        r.st_out = 1;
        gp4::call_regs(0x005d4fe0, r);
        const Ext quotient = out_st(r, 0);
        const Ext diff = ext_f32(GP4_FIELD(float, self, 0x170)) -
                         (ext_f32(self->field_90) - twice);
        GP4_FIELD(float, self, 0x178) = narrow_f32(fchs(diff * quotient));
    }
    return 0;
}
GP4_IMPL(0x005caad0, FUN_005caad0,
    "thiscall(ptr[0x400]:{0x28:i32[0..10], 0x84:f32{=0.5,1.0,4.0,-2.0,10.0}, 0x88:f32{=0.5,1.0,2.0}, 0x8c:f32{=0.5,1.0,4.0,-2.0,10.0}, 0x90:f32{=0.25,1.0,4.0,-2.0,10.0,0.1}, 0x160:i32{=-1,0,2,5}, 0x168:f32{=1.0,2.0}, 0x170:f32{=0.25,1.0,4.0,-2.0,10.0,0.7}, 0x178:f32{=0.0,0.5,-0.5,1.0}, 0x180:ptr[0x80]:{0x48:u32{=0x005a82a0}}, 0x2f4:f32{=1.0,3.0,0.1,7.7}, 0x33c:f32{=3.0,7.0,0.3}, 0x3a0:i32{=-1,0,1,2,3,4}, 0x3b4:f32{=0.25,0.3,1.0}, 0x3bc:f32{=0.5,1.0,4.0,-2.0}, 0x3c4:i32[0..4], 0x3d8:ptr[0x200]:{0*5/0x28:ptr[0x1800]:{0*4/0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350},0x38:u32{=0x005a82a0}}}, 8*5/0x28:i32[-1..3], 0x10*5/0x28:i32[0..4], 0x1c*5/0x28:ptr[0x20]:i32[0..3]}}, f32{=-4.0,0.0,1.0,2.0,4.0,8.0,12.0,20.0}, f32{=-1.0,0.0,0.5,1.0,1.5,2.0,3.0,6.0}) -> u8; gfields={0x00b4764c:u32{=0,1}, 0x00b47670:u32{0,0x12345678}}")
