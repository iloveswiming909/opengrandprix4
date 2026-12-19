#include <gp4/gp4.h>

#define DAT_009630a8 GP4_GLOBAL(int32_t, 0x009630a8)
#define DAT_009630ac GP4_GLOBAL(int32_t, 0x009630ac)
#define DAT_009630b0 GP4_GLOBAL(int32_t, 0x009630b0)

static uint8_t ScaleComponent(int32_t v) {
    int32_t a = v < 0 ? -v : v;
    int32_t s = (a - (a >> 4) + 0x40) >> 7;
    if (s > 0x78) s = 0x78;
    if (v < 0) s = -s;
    return static_cast<uint8_t>(s);
}

// Packs the three vector components at 0x009630b0/ac/a8, each scaled by about 1/128 and clamped to
// +-0x78, into the bytes of eax (b0 in bits 16..23, ac in 8..15, a8 in 0..7).
// FUNCTION: GP4 0x0050a952
void __cdecl FUN_0050a952(gp4::Regs* regs) {
    uint32_t r = ScaleComponent(DAT_009630b0);
    r = (r << 8) | ScaleComponent(DAT_009630ac);
    r = (r << 8) | ScaleComponent(DAT_009630a8);
    regs->eax = r;
}
GP4_IMPL(0x0050a952, FUN_0050a952, "regs() -> (eax, ecx); globals=fuzz:i32")
