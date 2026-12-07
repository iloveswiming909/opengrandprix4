#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d8700 { uint8_t Unknown00[0x54]; int32_t Table54[8]; int32_t Table74[8]; uint8_t Unknown94[0x6c]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005d8700
int32_t __fastcall FUN_005d8700(Unknown_005d8700* self, void* /*edx*/, int32_t index, int32_t value, int32_t flag) {
    if ((uint8_t)flag != 0) {
        self->Table54[index] = value;
    }
    self->Table74[index] = value;
    return value;
}
GP4_IMPL(0x005d8700, FUN_005d8700, "thiscall(ptr[0x100]:bytes, i32[0..7], i32, i32{=0,1,2,0x100}) -> i32")
