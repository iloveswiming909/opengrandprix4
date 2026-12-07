#include <gp4/gp4.h>

// Selector 0 stores the value at +0x124, selector 1 at +0x12c; returns eax as the original leaves it
// (the value for selector 0, the selector for any other).
// FUNCTION: GP4 0x005d8750
int32_t __fastcall FUN_005d8750(uint8_t* self, void* /*edx*/, int32_t which, int32_t value, int32_t unused) {
    (void)unused;
    if (which == 0) {
        GP4_FIELD(int32_t, self, 0x124) = value;
        return value;
    }
    if (which == 1) {
        GP4_FIELD(int32_t, self, 0x12c) = value;
    }
    return which;
}
GP4_IMPL(0x005d8750, FUN_005d8750, "thiscall(ptr[0x140]:bytes, i32{=0,1,2}, i32, i32) -> i32")
