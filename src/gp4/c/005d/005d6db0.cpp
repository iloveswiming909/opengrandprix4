#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>


// Returns the dword at +0x1ef0 when the argument is 0, else the dword at +0x1ef4.
// FUNCTION: GP4 0x005d6db0
int32_t __fastcall FUN_005d6db0(Class_005fa958* self, void* /*edx*/, int32_t which) {
    if (which == 0) {
        return self->field_1ef0;
    }
    return self->field_1ef4;
}
GP4_IMPL(0x005d6db0, FUN_005d6db0, "thiscall(ptr[0x1f00]:bytes, i32{=0,1,2}) -> i32")
