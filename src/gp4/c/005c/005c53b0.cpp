#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>


// Stores `value` at +0x3a4, and also at +0x3a0 when the flag byte is nonzero. Returns value.
// FUNCTION: GP4 0x005c53b0
int32_t __fastcall FUN_005c53b0(Class_005fa228* self, void* /*edx*/, int32_t /*unused*/, int32_t value, int32_t flag) {
    if ((uint8_t)flag != 0) {
        self->field_3a0 = value;
    }
    self->field_3a4 = value;
    return value;
}
GP4_IMPL(0x005c53b0, FUN_005c53b0, "thiscall(ptr[0x400]:bytes, i32, i32, i32{=0,1,2,0x100}) -> i32")
