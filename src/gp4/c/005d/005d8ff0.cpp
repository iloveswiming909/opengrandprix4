#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>


// Stores the first stack argument at +0x130 and the second at +0x134 (`ret 8`).
// FUNCTION: GP4 0x005d8ff0
void __fastcall FUN_005d8ff0(Class_005faacc* self, void* /*edx*/, int32_t first, int32_t second) {
    self->field_130 = first;
    self->field_134 = second;
}
GP4_IMPL(0x005d8ff0, FUN_005d8ff0, "thiscall(ptr[0x138]:bytes, i32, i32) -> void")
