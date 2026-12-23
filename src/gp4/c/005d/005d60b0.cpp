#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Stores one value by channel index (0..3); with `both` set, the paired field gets it too.
// FUNCTION: GP4 0x005d60b0
void __fastcall FUN_005d60b0(Class_005fa958* self, void* /*edx*/, int32_t index, uint32_t value, uint8_t both) {
    if (both) {
        if (index == 0) {
            self->field_1ed8 = value;
            self->field_1ee8 = value;
            return;
        }
        if (index == 1) {
            self->field_1edc = value;
            self->field_1eec = value;
            return;
        }
        if (index == 2) {
            self->field_1ef8 = value;
            self->field_1efc = value;
            return;
        }
        if (index == 3) {
            self->field_1f08 = value;
            self->field_1f0c = value;
            return;
        }
    }
    if (index == 0) {
        self->field_1ee8 = value;
    } else if (index == 1) {
        self->field_1eec = value;
    } else if (index == 2) {
        self->field_1efc = value;
    } else if (index == 3) {
        self->field_1f0c = value;
    }
}
GP4_IMPL(0x005d60b0, FUN_005d60b0, "thiscall(ptr[0x1f20]:bytes, i32{=0,1,2,3,4,-1}, u32, i32{=0,1,0x100,0x101}) -> void")
