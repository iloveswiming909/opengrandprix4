#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d5550 { uint8_t Unknown00[0x28]; int32_t Value28; uint8_t Unknown2c[0x1a0]; int32_t Value1cc; uint8_t Unknown1d0[8]; uint8_t Flag1d8; uint8_t Unknown1d9[0x27]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005d5550
uint8_t __fastcall FUN_005d5550(Unknown_005d5550* self, void* /*edx*/) {
    if (self->Value1cc == 3) {
        GP4_GLOBAL(int32_t, 0x00b4764c) = self->Value28;
    }
    self->Flag1d8 = 1;
    return 0;
}
GP4_IMPL(0x005d5550, FUN_005d5550, "thiscall(ptr[0x200]:{0x1cc:i32{=0,3,4}}) -> u8; globals=fuzz:i32")
