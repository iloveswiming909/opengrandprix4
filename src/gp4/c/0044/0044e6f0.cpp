#include <gp4/gp4.h>
#include <gp4/types/Class_005f04e8.h>


// Constructor-like routine: stores the vtable pointer 0x005f04e8 at +0, clears +4 and sets the 16
// floats at +8..+0x47 to the 4x4 identity matrix. Returns this.
// FUNCTION: GP4 0x0044e6f0
Class_005f04e8* __fastcall Class_005f04e8_Constructor(Class_005f04e8* self, void* /*edx*/) {
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f04e8);
    self->value_04 = 0;
    for (int i = 0; i < 16; i++) {
        self->matrix_08[i] = 0.0f;
    }
    self->matrix_08[0] = 1.0f;
    self->matrix_08[5] = 1.0f;
    self->matrix_08[10] = 1.0f;
    self->matrix_08[15] = 1.0f;
    return self;
}
GP4_IMPL(0x0044e6f0, Class_005f04e8_Constructor, "thiscall(ptr[0x50]:bytes) -> i32")
