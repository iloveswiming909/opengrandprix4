#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004015b1
// Copies the three words at 0x00629bc4/c6/c8 to 0x0066d8be/c0/c2.
void __cdecl Rand_RestoreStateFromBackup() {
    GP4_GLOBAL(uint16_t, 0x0066d8be) = GP4_GLOBAL(uint16_t, 0x00629bc4);
    GP4_GLOBAL(uint16_t, 0x0066d8c0) = GP4_GLOBAL(uint16_t, 0x00629bc6);
    GP4_GLOBAL(uint16_t, 0x0066d8c2) = GP4_GLOBAL(uint16_t, 0x00629bc8);
}
GP4_IMPL(0x004015b1, Rand_RestoreStateFromBackup, "cdecl() -> void; globals=fuzz:i32")
