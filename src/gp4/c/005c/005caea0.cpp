#include <gp4/gp4.h>
#include <gp4/types/Class_005fa3e8.h>


// Stores the argument at +0x18, lowered to the upper bound at +0x1c when it is above it.
// FUNCTION: GP4 0x005caea0
void __fastcall FUN_005caea0(Class_005fa3e8* self, void* /*edx*/, int32_t value) {
    self->field_18 = value;
    if (self->field_1c < value) {
        self->field_18 = self->field_1c;
    }
}
GP4_IMPL(0x005caea0, FUN_005caea0, "thiscall(ptr[0x100]:{0x18:i32, 0x1c:i32[-8..8]}, i32[-8..8]) -> void")
