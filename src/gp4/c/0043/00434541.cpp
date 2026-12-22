#include <gp4/gp4.h>

// Address of a 0x0063b98c block, or the value of the getter at 0x0051f991 when the byte at
// 0x006f29a1 is zero.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00434541
uint32_t __cdecl CarAnimFb_GetLivePerCarJackIdxPtr() {
    if (GP4_GLOBAL(uint8_t, 0x006f29a1) == 0u) {
        return gp4::cdecl_<0x0051f991, uint32_t>();
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(uint8_t, 0x0063b98c)));
}
GP4_IMPL(0x00434541, CarAnimFb_GetLivePerCarJackIdxPtr, "cdecl() -> u32; globals=fuzz:i32")
