#include <gp4/gp4.h>
#include <gp4/types/Class_005f0758.h>

// Splits the value at +0x2c into three counts: units of 3600000 (+0x10), 60000 (+0xc) and
// 6000 (+8), each taken from the remainder of the previous one.
// FUNCTION: GP4 0x0046bbf0
void __fastcall FUN_0046bbf0(Class_005f0758* self) {
    uint32_t rest = self->value;
    if (rest >= 3600000u) {
        self->part_010 = rest / 3600000u;
        rest %= 3600000u;
    } else {
        self->part_010 = 0;
    }
    if (rest >= 60000u) {
        self->part_00c = rest / 60000u;
        rest %= 60000u;
    } else {
        self->part_00c = 0;
    }
    if (rest >= 6000u) {
        self->part_008 = rest / 6000u;
    } else {
        self->part_008 = 0;
    }
}
GP4_IMPL(0x0046bbf0, FUN_0046bbf0, "thiscall(ptr[0x40]:{0x2c:u32{0,5999,6000,59999,60000,3599999,3600000,0x7fffffff,0xffffffff}}) -> void")
