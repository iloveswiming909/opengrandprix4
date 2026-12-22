#include <gp4/gp4.h>

// Runs the initialiser 0x004e52d0, then points the three global table pointers at their static tables.
// Returns what the initialiser returned.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004e5400
int32_t __cdecl CarAnim_PublishFeedbackBufferPtrs() {
    int32_t result = gp4::cdecl_<0x004e52d0, int32_t>();
    GP4_GLOBAL(uint32_t, 0x00a95a08) = 0x00a954d8;
    GP4_GLOBAL(uint32_t, 0x00a96ad4) = 0x00a95568;
    GP4_GLOBAL(uint32_t, 0x00a95b9c) = 0x00a95460;
    return result;
}
GP4_IMPL(0x004e5400, CarAnim_PublishFeedbackBufferPtrs, "cdecl() -> i32; globals=fuzz:i32")
