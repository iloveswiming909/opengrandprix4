#include <gp4/gp4.h>
#include <gp4/types/Class_005fa3e8.h>


// Stores the argument at +0x1c, raised to the lower bound at +0x18 when it is below it.
// FUNCTION: GP4 0x005cae80
void __fastcall FUN_005cae80(Class_005fa3e8* self, void* /*edx*/, int32_t value) {
    self->field_1c = value;
    if (value < self->field_18) {
        self->field_1c = self->field_18;
    }
}
GP4_IMPL(0x005cae80, FUN_005cae80, "thiscall(ptr[0x100]:{0x18:i32[-8..8], 0x1c:i32}, i32[-8..8]) -> void")
