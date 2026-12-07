#include <gp4/gp4.h>

// Copies the dwords at +0x130, +0x134 and +0x138 into the three output pointers; returns 0.
// FUNCTION: GP4 0x005a92e0
int32_t __fastcall FUN_005a92e0(uint8_t* self, void* /*edx*/, int32_t* outA, int32_t* outB, int32_t* outC) {
    *outA = GP4_FIELD(int32_t, self, 0x130);
    *outB = GP4_FIELD(int32_t, self, 0x134);
    *outC = GP4_FIELD(int32_t, self, 0x138);
    return 0;
}
GP4_IMPL(0x005a92e0, FUN_005a92e0, "thiscall(ptr[0x140]:bytes, ptr[0x10]:bytes, ptr[0x10]:bytes, ptr[0x10]:bytes) -> i32")
