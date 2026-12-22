#include <gp4/gp4.h>

// Copies 0x3a980 dwords (960000 bytes, an 800x600x2 surface plus padding) from the buffer whose
// address is the dword at 0x00822258 to the buffer whose address is the dword at 0x00822260
// (`rep movsd`, forward). pushal/popal preserve every register and no flag is written.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00549d55
void __cdecl MenuScreen_SaveToBuf1B(gp4::Regs* r) {
    (void)r;
    const uint32_t* src = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(GP4_GLOBAL(uint32_t, 0x00822258)));
    uint32_t* dst = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(GP4_GLOBAL(uint32_t, 0x00822260)));

    for (uint32_t i = 0; i != 0x3a980u; ++i) {
        dst[i] = src[i];
    }
}
GP4_IMPL(0x00549d55, MenuScreen_SaveToBuf1B, "regs() -> (); cases=40; globals=fuzz:i32+layout=surfcopy_00549d55; wall=3600")
