#include <gp4/gp4.h>

#define g_wLight_SunAzimuth GP4_GLOBAL(uint16_t, 0x008911f6)
#define g_wLight_SunElevation GP4_GLOBAL(uint16_t, 0x008911f8)
#define g_abLight_SunDirByte120_3 GP4_GLOBAL(uint8_t, 0x009e1668)
#define DAT_009e1669 GP4_GLOBAL(uint8_t, 0x009e1669)
#define DAT_009e166a GP4_GLOBAL(uint8_t, 0x009e166a)
#define g_nLight_SunDirX GP4_GLOBAL(int32_t, 0x009e171c)
#define g_nLight_SunDirY GP4_GLOBAL(int32_t, 0x009e1720)
#define g_nLight_SunDirZ GP4_GLOBAL(int32_t, 0x009e1724)

static int32_t sineOf(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) {
        angle = static_cast<uint16_t>(-angle);
    }
    const uint32_t byteOffset = (angle >> 2) & 0xfffeu;
    return *reinterpret_cast<const int16_t*>(0x007c5c5cu + byteOffset);
}

// Builds the three direction components from two 16-bit angles via the sine table (one cosine term each),
// then scales them with 0x0050ad3a and stores the three result bytes.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abLight_SunDirByte120_3, g_nLight_SunDirX, g_nLight_SunDirY, g_nLight_SunDirZ, g_wLight_SunAzimuth, g_wLight_SunElevation.
// FUNCTION: GP4 0x0050adac
void __cdecl Light_CalcSunDirVector(gp4::Regs* r) {
    const uint16_t a8 = g_wLight_SunElevation;
    const uint16_t a6 = g_wLight_SunAzimuth;
    const int32_t y = sineOf(static_cast<uint16_t>(0x4000 - a8));
    g_nLight_SunDirY = y;
    const int32_t s8 = sineOf(a8);
    g_nLight_SunDirX = (sineOf(static_cast<uint16_t>(0x4000 - a6)) * s8) >> 14;
    g_nLight_SunDirZ = (sineOf(a6) * s8) >> 14;
    gp4::Regs c = *r;
    c.eax = static_cast<uint32_t>(g_nLight_SunDirX);
    c.ebx = static_cast<uint32_t>(g_nLight_SunDirY);
    c.ecx = static_cast<uint32_t>(g_nLight_SunDirZ);
    gp4::call_regs(0x0050ad3a, c);
    g_abLight_SunDirByte120_3 = static_cast<uint8_t>(c.eax);
    DAT_009e1669 = static_cast<uint8_t>(c.ebx);
    DAT_009e166a = static_cast<uint8_t>(c.ecx);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0050adac, Light_CalcSunDirVector, "regs() -> (eax, ecx); gfields={0x008911f6:u32{=0x10001000,0x50001000,0xf0001000,0x10005000,0x10009000,0x1000f000,0x50005000,0xf000f000,0x90009000,0x90001000,0x1000c000,0xc0001000,0x70003000}}")
