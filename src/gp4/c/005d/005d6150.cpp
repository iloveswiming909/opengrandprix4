#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Stores one value by channel index (0..3); with `both` set, the paired field gets it too.
// FUNCTION: GP4 0x005d6150
void __fastcall FUN_005d6150(Class_005fa958* self, void* /*edx*/, int32_t index, uint32_t value, uint8_t both) {
    if (both) {
        if (index == 0) {
            self->field_1ee0 = value;
            self->field_1ef0 = value;
            return;
        }
        if (index == 1) {
            self->field_1ee4 = value;
            self->field_1ef4 = value;
            return;
        }
        if (index == 2) {
            self->field_1f00 = value;
            self->field_1f04 = value;
            return;
        }
        if (index == 3) {
            self->field_1f10 = value;
            self->field_1f14 = value;
            return;
        }
    }
    if (index == 0) {
        self->field_1ef0 = value;
    } else if (index == 1) {
        self->field_1ef4 = value;
    } else if (index == 2) {
        self->field_1f04 = value;
    } else if (index == 3) {
        self->field_1f14 = value;
    }
}
GP4_IMPL(0x005d6150, FUN_005d6150, "thiscall(ptr[0x1f20]:bytes, i32{=0,1,2,3,4,-1}, u32, i32{=0,1,0x100,0x101}) -> void")
