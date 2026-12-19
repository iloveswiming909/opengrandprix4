#include <gp4/gp4.h>

#define DAT_009e1668 GP4_GLOBAL(int8_t, 0x009e1668)
#define DAT_009e1669 GP4_GLOBAL(int8_t, 0x009e1669)
#define DAT_009e166a GP4_GLOBAL(int8_t, 0x009e166a)
#define DAT_009e166b GP4_GLOBAL(int8_t, 0x009e166b)
#define DAT_009e166c GP4_GLOBAL(int8_t, 0x009e166c)
#define DAT_009e166d GP4_GLOBAL(int8_t, 0x009e166d)
#define DAT_009e1685 GP4_GLOBAL(uint8_t, 0x009e1685)
#define DAT_009e1686 GP4_GLOBAL(uint8_t, 0x009e1686)
#define DAT_009e1698 GP4_GLOBAL(uint32_t, 0x009e1698)
#define DAT_009e16bc GP4_GLOBAL(uint32_t, 0x009e16bc)
#define DAT_009e1713 GP4_GLOBAL(int8_t, 0x009e1713)
#define DAT_009e1714 GP4_GLOBAL(int8_t, 0x009e1714)
#define DAT_009e1715 GP4_GLOBAL(int8_t, 0x009e1715)
#define DAT_009e1719 GP4_GLOBAL(uint8_t, 0x009e1719)
#define DAT_009e171a GP4_GLOBAL(uint8_t, 0x009e171a)
#define DAT_009beb6c GP4_GLOBAL(uint16_t, 0x009beb6c)
#define DAT_009beb6e GP4_GLOBAL(uint16_t, 0x009beb6e)

// Normalises the sum vector of two signed-byte triples to a unit-ish byte vector (scaled by 2^14 / length),
// converts it to two angle bytes, and stores the differences to the reference angles (and their packed word).
// All registers are preserved (pushal/popal).
// FUNCTION: GP4 0x0050b974
void __cdecl FUN_0050b974(gp4::Regs* /*r*/) {
    const int32_t sx = (int32_t)DAT_009e1668 + (int32_t)DAT_009e166b;
    const int32_t sy = (int32_t)DAT_009e1669 + (int32_t)DAT_009e166c;
    const int32_t sz = (int32_t)DAT_009e166a + (int32_t)DAT_009e166d;
    gp4::Regs r{};
    r.eax = (uint32_t)(sx * sx + sy * sy + sz * sz) * 0x4432u;
    gp4::call_regs(0x004010f3, r);
    int32_t len = (int32_t)r.eax;
    if (len < 1) {
        len = 1;
    }
    DAT_009e1713 = (int8_t)((sx << 14) / len);
    DAT_009e1714 = (int8_t)((sy << 14) / len);
    DAT_009e1715 = (int8_t)((sz << 14) / len);
    gp4::Regs q{};
    q.edx = 0x009e1713u;
    gp4::call_regs(0x0050aa00, q);
    uint8_t al = (uint8_t)q.eax;
    uint8_t ah = (uint8_t)(q.eax >> 8);
    DAT_009e1719 = al;
    DAT_009e171a = ah;
    DAT_009e1685 = (uint8_t)(ah - (uint8_t)(DAT_009beb6e >> 8));
    DAT_009e1686 = (uint8_t)(al - (uint8_t)(DAT_009beb6c >> 8));
    const uint32_t packed = (uint32_t)DAT_009e1686 | ((uint32_t)DAT_009e1685 << 8);
    DAT_009e1698 = packed;
    DAT_009e16bc = packed;
}
GP4_IMPL(0x0050b974, FUN_0050b974, "regs(ecx:u32, edx:u32) -> (ecx, edx); globals=fuzz:i32; gfields={0x009e1668*6/1:u8{=0,0,0,0,1,0xff}, 0x009beb6c*4/1:u8}")
