#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c53b0 { uint8_t Unknown00[0x3a0]; int32_t Value3a0; int32_t Value3a4; uint8_t Unknown3a8[0x58]; };
#pragma pack(pop)

// Stores `value` at +0x3a4, and also at +0x3a0 when the flag byte is nonzero. Returns value.
// FUNCTION: GP4 0x005c53b0
int32_t __fastcall FUN_005c53b0(Unknown_005c53b0* self, void* /*edx*/, int32_t /*unused*/, int32_t value, int32_t flag) {
    if ((uint8_t)flag != 0) {
        self->Value3a0 = value;
    }
    self->Value3a4 = value;
    return value;
}
GP4_IMPL(0x005c53b0, FUN_005c53b0, "thiscall(ptr[0x400]:bytes, i32, i32, i32{=0,1,2,0x100}) -> i32")
