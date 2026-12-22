#include <gp4/gp4.h>

#define g_abLight_SunDirByte120_3 GP4_GLOBAL(int8_t, 0x009e1668)
#define DAT_009e1669 GP4_GLOBAL(int8_t, 0x009e1669)
#define DAT_009e166a GP4_GLOBAL(int8_t, 0x009e166a)
#define g_abLight_ToCamDirByte120_3 GP4_GLOBAL(int8_t, 0x009e166b)
#define DAT_009e166c GP4_GLOBAL(int8_t, 0x009e166c)
#define DAT_009e166d GP4_GLOBAL(int8_t, 0x009e166d)
#define g_bLight_HalfVecPitchRel_NoReader GP4_GLOBAL(uint8_t, 0x009e1685)
#define g_bLight_HalfVecYawRel_NoReader GP4_GLOBAL(uint8_t, 0x009e1686)
#define g_dwLight_HalfVecRelAngles GP4_GLOBAL(uint32_t, 0x009e1698)
#define g_dwLight_HalfVecRelAnglesCopy GP4_GLOBAL(uint32_t, 0x009e16bc)
#define g_abLight_HalfVecByte_3 GP4_GLOBAL(int8_t, 0x009e1713)
#define DAT_009e1714 GP4_GLOBAL(int8_t, 0x009e1714)
#define DAT_009e1715 GP4_GLOBAL(int8_t, 0x009e1715)
#define g_bLight_HalfVecYawHigh_NoReader GP4_GLOBAL(uint8_t, 0x009e1719)
#define g_bLight_HalfVecPitchHigh_NoReader GP4_GLOBAL(uint8_t, 0x009e171a)
#define g_wLight_HalfAngleYaw GP4_GLOBAL(uint16_t, 0x009beb6c)
#define g_wLight_HalfAnglePitch GP4_GLOBAL(uint16_t, 0x009beb6e)

// Normalises the sum vector of two signed-byte triples to a unit-ish byte vector (scaled by 2^14 / length),
// converts it to two angle bytes, and stores the differences to the reference angles (and their packed word).
// All registers are preserved (pushal/popal).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abLight_HalfVecByte_3, g_abLight_SunDirByte120_3, g_abLight_ToCamDirByte120_3, g_bLight_HalfVecPitchHigh_NoReader, g_bLight_HalfVecPitchRel_NoReader, g_bLight_HalfVecYawHigh_NoReader, g_bLight_HalfVecYawRel_NoReader, g_dwLight_HalfVecRelAngles, g_dwLight_HalfVecRelAnglesCopy, g_wLight_HalfAnglePitch, g_wLight_HalfAngleYaw.
// FUNCTION: GP4 0x0050b974
void __cdecl Light_CalcHalfVector_NoReader(gp4::Regs* /*r*/) {
    const int32_t sx = (int32_t)g_abLight_SunDirByte120_3 + (int32_t)g_abLight_ToCamDirByte120_3;
    const int32_t sy = (int32_t)DAT_009e1669 + (int32_t)DAT_009e166c;
    const int32_t sz = (int32_t)DAT_009e166a + (int32_t)DAT_009e166d;
    gp4::Regs r{};
    r.eax = (uint32_t)(sx * sx + sy * sy + sz * sz) * 0x4432u;
    gp4::call_regs(0x004010f3, r);
    int32_t len = (int32_t)r.eax;
    if (len < 1) {
        len = 1;
    }
    g_abLight_HalfVecByte_3 = (int8_t)((sx << 14) / len);
    DAT_009e1714 = (int8_t)((sy << 14) / len);
    DAT_009e1715 = (int8_t)((sz << 14) / len);
    gp4::Regs q{};
    q.edx = 0x009e1713u;
    gp4::call_regs(0x0050aa00, q);
    uint8_t al = (uint8_t)q.eax;
    uint8_t ah = (uint8_t)(q.eax >> 8);
    g_bLight_HalfVecYawHigh_NoReader = al;
    g_bLight_HalfVecPitchHigh_NoReader = ah;
    g_bLight_HalfVecPitchRel_NoReader = (uint8_t)(ah - (uint8_t)(g_wLight_HalfAnglePitch >> 8));
    g_bLight_HalfVecYawRel_NoReader = (uint8_t)(al - (uint8_t)(g_wLight_HalfAngleYaw >> 8));
    const uint32_t packed = (uint32_t)g_bLight_HalfVecYawRel_NoReader | ((uint32_t)g_bLight_HalfVecPitchRel_NoReader << 8);
    g_dwLight_HalfVecRelAngles = packed;
    g_dwLight_HalfVecRelAnglesCopy = packed;
}
GP4_IMPL(0x0050b974, Light_CalcHalfVector_NoReader, "regs(ecx:u32, edx:u32) -> (ecx, edx); globals=fuzz:i32; gfields={0x009e1668*6/1:u8{=0,0,0,0,1,0xff}, 0x009beb6c*4/1:u8}")
