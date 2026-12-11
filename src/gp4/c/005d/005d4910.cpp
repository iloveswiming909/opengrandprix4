#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Stores a value into one of two slot pairs (index 0: +0x178/+0x188, index 1: +0x180/+0x190; the first of
// each pair only when the flag byte is set), then hands it to member +0xe0 / +0x120 (0x005cd650) and
// passes the paired field (+0x18c / +0x194) to 0x005cd6f0.
// FUNCTION: GP4 0x005d4910
void __fastcall FUN_005d4910(Class_005fa8cc* self, void* /*edx*/, int32_t index, uint32_t value, uint8_t store) {
    if (store) {
        if (index == 0) {
            self->field_178 = value;
            goto slot0;
        }
        if (index == 1) {
            self->field_180 = value;
            goto slot1;
        }
    }
    if (index == 0) {
    slot0:
        self->field_188 = value;
        gp4::thiscall_<0x005cd650, int32_t>(&self->member_0e0, value);
        gp4::thiscall_<0x005cd6f0, int32_t>(&self->member_0e0, self->field_18c);
        return;
    }
    if (index == 1) {
    slot1:
        self->field_190 = value;
        gp4::thiscall_<0x005cd650, int32_t>(&self->member_120, value);
        gp4::thiscall_<0x005cd6f0, int32_t>(&self->member_120, self->field_194);
    }
}
// Callee state is pinned (value 0, members zero = their early-return path): strengthen 0x005cd650/0x005cd6f0 deep paths later.
GP4_IMPL(0x005d4910, FUN_005d4910, "thiscall(ptr[0x1a0]:{0x178:i32, 0x180:i32, 0x188:i32, 0x190:i32, 0xf0:i32{=5}, 0x130:i32{=7}, 0x18c:i32{=5}, 0x194:i32{=7}}, i32[0..2], i32{=0}, u8{=0,1}) -> void")
