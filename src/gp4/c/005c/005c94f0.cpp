#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Slot 25 of the vtable 0x005fa2f8. Rebuilds the items (0x005c9f00) when one of the listed flags at
// 0x00b304d4 is set or the byte at +0x3a5 is set. In state 4 (+0x4c) with no current index, derives
// the index at +0x3a0 from the member at +0x180 and switches every 0x28-byte item to it (0x005c8f50).
// Then, if the byte at +0x17d is set and the value at +0x170 exceeds the height, resets the member's
// position to 1.0 (0x005d4f50) and stores the offset at +0x178. Tail: the base routine 0x005cebf0.
// +0x17c is left clear and +0x9c.. zero in the spec, so the callees' other paths are not exercised.
// FUNCTION: GP4 0x005c94f0
int32_t __fastcall FUN_005c94f0(Class_005fa2f8* self, void* /*edx*/) {
    using namespace gp4::x87;
    bool changed = false;
    int32_t n = self->field_3c4;
    if (n > 0) {
        const uint32_t* ids = reinterpret_cast<const uint32_t*>(self->field_3c8);
        do {
            if (GP4_ARRAY(uint8_t, 0x00b304d4)[*ids] != 0) {
                changed = true;
            }
            ids++;
        } while (--n != 0);
    }
    if (changed || GP4_FIELD(uint8_t, self, 0x3a5) != 0) {
        gp4::thiscall_<0x005c9f00, void>(self);
        GP4_FIELD(uint8_t, self, 0x3a5) = 0;
        if (GP4_FIELD(uint8_t, self, 0x35c) != 0) {
            GP4_FIELD(uint8_t, self, 0x17d) = 1;
        }
    }
    if (self->field_4c == 4 && GP4_FIELD(int32_t, self, 0x3a0) == -1) {
        gp4::Regs q = {};
        q.ecx = reinterpret_cast<uint32_t>(&self->member_180);
        q.st_out = 1;
        gp4::call_regs(0x005d4fe0, q);
        const Ext value = out_st(q, 0) * ext_i32(GP4_FIELD(int32_t, self, 0x160));
        gp4::Regs c = {};
        c.st_in = 1;
        set_in_st(c, 0, value);
        gp4::call_regs(0x005daabc, c);
        GP4_FIELD(int32_t, self, 0x3a0) = static_cast<int32_t>(c.eax);
        if (GP4_FIELD(uint8_t, self, 0x35c) == 0 && GP4_FIELD(uint8_t*, self, 0x3d8) != nullptr) {
            for (int32_t i = 0; i < self->field_3c4; i++) {
                gp4::thiscall_<0x005c8f50, void>(GP4_FIELD(uint8_t*, self, 0x3d8) + i * 0x28,
                                                 GP4_FIELD(int32_t, self, 0x3a0));
            }
        }
    }
    if (GP4_FIELD(uint8_t, self, 0x17d) != 0) {
        if (GP4_FIELD(float, self, 0x170) > self->field_90) {
            gp4::thiscall_<0x005d4f50, void>(&self->member_180, 1.0f);
            const float inset = GP4_FIELD(float, self, 0x3b4);
            Ext t = ext_f32(inset);
            t = t + t;
            t = ext_f32(self->field_90) - t;
            t = ext_f32(GP4_FIELD(float, self, 0x170)) - t;
            GP4_FIELD(float, self, 0x178) = narrow_f32(fchs(t));
        }
        GP4_FIELD(uint8_t, self, 0x17d) = 0;
    }
    if (changed && GP4_FIELD(uint8_t, self, 0x35c) != 0) {
        GP4_FIELD(uint8_t, self, 0x17d) = 1;
    }
    return gp4::thiscall_<0x005cebf0, int32_t>(self);
}
GP4_IMPL(0x005c94f0, FUN_005c94f0,
         "thiscall(ptr[0x3e0]:{0x4c:u32{=4,4,4,0,3}, 0x90:f32[-100..100], 0x160:i32{=0,1,1}, 0x170:f32[-100..100], "
         "0x17d:u8{=0,1}, 0x204:f32[-100..100], 0x208:f32[-100..100], 0x20c:f32[-100..100], 0x210:f32[-100..100], "
         "0x2f0:u32{=0,1}, 0x2f4:f32{=-1.0,0.0,1.0,2.5,3.5}, 0x328:f32[-10..10], 0x32c:f32[-10..10], 0x33c:f32{=1.0,2.0}, "
         "0x359:u8{=1,1,1,0}, 0x35c:u8{=0,1}, 0x3a0:i32{=-1,-1,-1,2}, 0x3a5:u8{=0,0,1}, 0x3b4:f32[-100..100], "
         "0x3c4:i32[-1..2], 0x3c8:ptr[0x10]:{0*4/4:u32[0..7]}, "
         "0x3d8:nptr[0x50]:{0:ptr[0x1800]:{0*4/0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350},0x38:u32{=0x005a82a0}}}, 8:i32[-1..3], 0x10:i32[0..4], 0x1c:ptr[0x20]:i32[0..3], "
         "0x28:ptr[0x1800]:{0*4/0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350},0x38:u32{=0x005a82a0}}}, 0x30:i32[-1..3], 0x38:i32[0..4], 0x44:ptr[0x20]:i32[0..3]}}) -> i32; "
         "gfields={0x00b304d4*8/1:u8{=0,0,0,1}, 0x00b47630:u32{=0,5}}")
