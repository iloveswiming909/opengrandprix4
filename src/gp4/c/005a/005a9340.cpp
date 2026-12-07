#include <gp4/gp4.h>

// Copies the dwords at +0x154, +0x158 and +0x15c into the three output pointers; returns 0.
// FUNCTION: GP4 0x005a9340
int32_t __fastcall FUN_005a9340(uint8_t* self, void* /*edx*/, int32_t* outA, int32_t* outB, int32_t* outC) {
    *outA = GP4_FIELD(int32_t, self, 0x154);
    *outB = GP4_FIELD(int32_t, self, 0x158);
    *outC = GP4_FIELD(int32_t, self, 0x15c);
    return 0;
}
GP4_IMPL(0x005a9340, FUN_005a9340, "thiscall(ptr[0x168]:bytes, ptr[0x10]:bytes, ptr[0x10]:bytes, ptr[0x10]:bytes) -> i32")
