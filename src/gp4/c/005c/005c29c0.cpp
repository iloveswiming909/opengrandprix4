#include <gp4/gp4.h>

// Stores base[index] + a + b into the table at 0x00b47670; the original leaves the index in eax.
// FUNCTION: GP4 0x005c29c0
int32_t __cdecl FUN_005c29c0(int32_t index, int32_t a, int32_t b) {
    int32_t sum = GP4_ARRAY(int32_t, 0x00b47690)[index] + a;
    sum += b;
    GP4_ARRAY(int32_t, 0x00b47670)[index] = sum;
    return index;
}
GP4_IMPL(0x005c29c0, FUN_005c29c0, "cdecl(i32[0..7], i32, i32) -> i32; globals=fuzz:i32")
