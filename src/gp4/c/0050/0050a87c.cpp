#include <gp4/gp4.h>

#define DAT_007c5c5c GP4_ARRAY(int16_t, 0x007c5c5c)
#define DAT_0089120e GP4_GLOBAL(uint16_t, 0x0089120e)
#define DAT_00891210 GP4_GLOBAL(uint16_t, 0x00891210)
#define DAT_009630a8 GP4_GLOBAL(int32_t, 0x009630a8)
#define DAT_009630ac GP4_GLOBAL(int32_t, 0x009630ac)
#define DAT_009630b0 GP4_GLOBAL(int32_t, 0x009630b0)

static int16_t SinTab(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) angle = static_cast<uint16_t>(-angle);
    return DAT_007c5c5c[((angle >> 2) & 0xfffe) >> 1];
}

// Q14 multiply of two table values, rounded the way the original shifts through dx:ax.
static int32_t MulQ(int16_t a, int16_t b) {
    uint32_t p = static_cast<uint32_t>(static_cast<int32_t>(a) * static_cast<int32_t>(b));
    uint16_t lo = static_cast<uint16_t>(p);
    uint16_t hi = static_cast<uint16_t>(p >> 16);
    return static_cast<int16_t>(static_cast<uint16_t>((hi << 2) | (lo >> 14)));
}

// Hand-written routine (pushal/popal wrapper): from the two angles at 0x0089120e/0x00891210 stores
// three Q14 products into 0x009630a8/ac/b0 (a direction vector from sines and cosines).
// FUNCTION: GP4 0x0050a87c
void __cdecl FUN_0050a87c(gp4::Regs* r) {
    (void)r;
    const uint16_t a = DAT_0089120e;
    const uint16_t b = DAT_00891210;
    const int16_t cosA = SinTab(static_cast<uint16_t>(0x4000 - a));
    const int16_t sinA = SinTab(a);
    const int16_t cosB = SinTab(static_cast<uint16_t>(0x4000 - b));
    const int16_t sinB = SinTab(b);
    DAT_009630ac = cosB;
    DAT_009630b0 = MulQ(sinA, sinB);
    DAT_009630a8 = MulQ(cosA, sinB);
}
GP4_IMPL(0x0050a87c, FUN_0050a87c, "regs() -> (); globals=fuzz:i32")
