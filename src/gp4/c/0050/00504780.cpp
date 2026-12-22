#include <gp4/gp4.h>

// Returns the dword global at 0x00abc114 and clears it when it was nonzero.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00504780
int __cdecl Bink_ClearInitCompletedFlag() {
    int value = GP4_GLOBAL(int, 0x00abc114);
    if (value != 0) {
        GP4_GLOBAL(int, 0x00abc114) = 0;
    }
    return value;
}
GP4_IMPL(0x00504780, Bink_ClearInitCompletedFlag, "cdecl() -> i32; globals=fuzz:i32")
