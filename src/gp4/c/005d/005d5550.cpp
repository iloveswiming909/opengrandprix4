#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>


// FUNCTION: GP4 0x005d5550
uint8_t __fastcall FUN_005d5550(Class_005fa8cc* self, void* /*edx*/) {
    if (self->field_1cc == 3) {
        GP4_GLOBAL(int32_t, 0x00b4764c) = self->field_28;
    }
    self->field_1d8 = 1;
    return 0;
}
GP4_IMPL(0x005d5550, FUN_005d5550, "thiscall(ptr[0x200]:{0x1cc:i32{=0,3,4}}) -> u8; globals=fuzz:i32")
