#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Slot 19 of Class_005fa2f8. With the flag byte at +0x174 set it forwards its argument to slot 0x4c of the
// member at +0x180 and, when (+0x90 - 2 * (+0x3b4)) is below (or unordered with) +0x170, stores
// -((+0x170) - ((+0x90) - 2 * (+0x3b4))) * (the 0x005d4fe0 quotient, kept at 80 bits) at +0x178 and returns 1.
// With the flag clear and a current value at +0x3a0 (not -1) it copies it to +0x39c, hands the scaled value
// to 0x005cd400 on the member at +0x120, then for each of the +0x3c4 indices listed at +0x3c8 marks it in the
// tables 0x00b304d4 / 0x00b2f494 (counter = field_28), calls the object's virtual method 0x18 and queues it
// (0x005bb130), and finally registers the record of kind 7 (0x005b7bf0); it returns 0 then (1 when +0x3a0 is -1).
// The 0x00b36aa4 child is pinned null (skips todo 0x005ccf40). Clears +0x175 on every path but the first return.
// FUNCTION: GP4 0x005ca5e0
uint8_t __fastcall FUN_005ca5e0(Class_005fa2f8* self, void* /*edx*/, int32_t arg) {
    using namespace gp4::x87;
    uint8_t result = 1;
    if (GP4_FIELD(uint8_t, self, 0x174) != 0) {
        void* member = &self->member_180;
        typedef uint32_t(__fastcall * Slot)(void*, void*, int32_t);
        (*reinterpret_cast<Slot**>(member))[0x4c / 4](member, 0, arg);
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
            GP4_FIELD(uint8_t, self, 0x175) = 0;
            GP4_FIELD(float, self, 0x178) = narrow_f32(fchs(diff * quotient));
            return 1;
        }
    } else {
        int32_t current = GP4_FIELD(int32_t, self, 0x3a0);
        if (current != -1) {
            int32_t* shown = &GP4_FIELD(int32_t, self, 0x39c);
            float scaled = narrow_f32(ext_i32(current) * ext_f32(GP4_FIELD(float, self, 0x168)));
            *shown = current;
            gp4::thiscall_<0x005cd400, int>(&self->member_120, 0, *reinterpret_cast<int32_t*>(&scaled));
            const int32_t* indices = reinterpret_cast<const int32_t*>(self->field_3c8);
            for (int32_t i = 0; i < self->field_3c4; i++) {
                void* object = gp4::thiscall_<0x005bcd00, void*>(GP4_GLOBAL(void*, 0x00b471c4), indices[i]);
                gp4::thiscall_<0x005bb230, int>(reinterpret_cast<void*>(0x00b36aa0), indices[i]);
                GP4_ARRAY(uint8_t, 0x00b304d4)[indices[i]] = 1;
                GP4_ARRAY(int32_t, 0x00b2f494)[indices[i]] = self->field_28;
                typedef uint32_t(__fastcall * Virt)(void*, void*, int32_t, int32_t, int32_t);
                uint32_t ret = (*reinterpret_cast<Virt**>(object))[0x18 / 4](
                    object, 0, GP4_FIELD(int32_t, object, 0x1c) + *shown, 1, 1);
                gp4::Regs c = {};
                c.eax = ret;
                c.ecx = 0x00b348f8;
                c.edx = static_cast<uint32_t>(indices[i]);
                const uint32_t a[2] = {static_cast<uint32_t>(indices[i]), 0u};
                gp4::call_regs_stdcall(0x005bb130, c, a);
            }
            gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 7u,
                                                 static_cast<uint32_t>(self->field_28),
                                                 reinterpret_cast<uint32_t>(shown), 0u, 0u);
            result = 0;
        }
        GP4_GLOBAL(uint32_t, 0x00b4764c) = 0;
    }
    GP4_FIELD(uint8_t, self, 0x175) = 0;
    return result;
}
GP4_IMPL(0x005ca5e0, FUN_005ca5e0, "thiscall(ptr[0x400]:{0x28:i32[0..3], 0x90:f32{=0.25,1.0,4.0,-2.0,10.0,0.1}, 0x168:f32{=0.5,1.0,2.0}, 0x170:f32{=0.25,1.0,4.0,-2.0,10.0,0.7}, 0x174:u8{=0,1}, 0x180:u32{=0x005fa8cc}, 0x3a0:i32{=-1,0,5,9}, 0x3b4:f32{=0.25,1.0,-2.0,0.3}, 0x3c4:i32[0..3], 0x3c8:ptr[0x40]:i32[1..30], 0x359:u8{=0,1}, 0x2e0:nptr[0x120]:{0x11c:u32{=0,1}}, 0x2e4:nptr[0x120]:{0x11c:u32{=0,1}}, 0x2f0:i32{=0,1,2}, 0x2f4:f32{=1.0,3.0,0.1,7.7}, 0x334:i32{=0,1065353216}, 0x338:i32{=0,1065353216,1073741824}, 0x33c:f32{=3.0,7.0,0.3}, 0x318:i32{=0,1}, 0x31c:i32{=0,1}}, i32[-100..100]) -> u8; gfields={0x00b471c4:ptr[0x200]:{0x10*31/4:ptr[0x80]:{0:ptr[0x80]:{0x18:u32{=0x005a8350}}, 0x1c:i32[0..8]}}, 0x00b36aa4:u32{=0}}")
