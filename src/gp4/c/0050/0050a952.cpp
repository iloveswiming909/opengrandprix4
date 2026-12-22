#include <gp4/gp4.h>

#define g_nVec_WorkX GP4_GLOBAL(int32_t, 0x009630a8)
#define g_nVec_WorkY GP4_GLOBAL(int32_t, 0x009630ac)
#define g_nVec_WorkZ GP4_GLOBAL(int32_t, 0x009630b0)

static uint8_t ScaleComponent(int32_t v) {
    int32_t a = v < 0 ? -v : v;
    int32_t s = (a - (a >> 4) + 0x40) >> 7;
    if (s > 0x78) s = 0x78;
    if (v < 0) s = -s;
    return static_cast<uint8_t>(s);
}

// Packs the three vector components at 0x009630b0/ac/a8, each scaled by about 1/128 and clamped to
// +-0x78, into the bytes of eax (b0 in bits 16..23, ac in 8..15, a8 in 0..7).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nVec_WorkX, g_nVec_WorkY, g_nVec_WorkZ.
// FUNCTION: GP4 0x0050a952
void __cdecl Vec_PackWorkVecToByte120_RetEAX(gp4::Regs* regs) {
    uint32_t r = ScaleComponent(g_nVec_WorkZ);
    r = (r << 8) | ScaleComponent(g_nVec_WorkY);
    r = (r << 8) | ScaleComponent(g_nVec_WorkX);
    regs->eax = r;
}
GP4_IMPL(0x0050a952, Vec_PackWorkVecToByte120_RetEAX, "regs() -> (eax, ecx); globals=fuzz:i32")
