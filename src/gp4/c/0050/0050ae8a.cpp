#include <gp4/gp4.h>

#define DAT_00679b5c GP4_GLOBAL(uint16_t, 0x00679b5c)
#define DAT_00679b5e GP4_GLOBAL(uint16_t, 0x00679b5e)
#define DAT_009e166b GP4_GLOBAL(uint8_t, 0x009e166b)
#define DAT_009e166c GP4_GLOBAL(uint8_t, 0x009e166c)
#define DAT_009e166d GP4_GLOBAL(uint8_t, 0x009e166d)
#define DAT_009e1728 GP4_GLOBAL(int32_t, 0x009e1728)
#define DAT_009e172c GP4_GLOBAL(int32_t, 0x009e172c)
#define DAT_009e1730 GP4_GLOBAL(int32_t, 0x009e1730)

static int32_t sineOf(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) {
        angle = static_cast<uint16_t>(-angle);
    }
    const uint32_t byteOffset = (angle >> 2) & 0xfffeu;
    return *reinterpret_cast<const int16_t*>(0x007c5c5cu + byteOffset);
}

// Builds the three negated direction components from two 16-bit angles via the sine table
// (one cosine term each), then scales them with 0x0050ad3a and stores the three result bytes.
// FUNCTION: GP4 0x0050ae8a
void __cdecl FUN_0050ae8a(gp4::Regs* r) {
    const uint16_t a5e = DAT_00679b5e;
    const uint16_t a5c = DAT_00679b5c;
    DAT_009e172c = -sineOf(static_cast<uint16_t>(0x4000 - a5e));
    const int32_t s = sineOf(a5e);
    DAT_009e1728 = -((sineOf(static_cast<uint16_t>(0x4000 - a5c)) * s) >> 14);
    DAT_009e1730 = -((sineOf(a5c) * s) >> 14);
    gp4::Regs c = *r;
    c.eax = static_cast<uint32_t>(DAT_009e1728);
    c.ebx = static_cast<uint32_t>(DAT_009e172c);
    c.ecx = static_cast<uint32_t>(DAT_009e1730);
    gp4::call_regs(0x0050ad3a, c);
    DAT_009e166b = static_cast<uint8_t>(c.eax);
    DAT_009e166c = static_cast<uint8_t>(c.ebx);
    DAT_009e166d = static_cast<uint8_t>(c.ecx);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0050ae8a, FUN_0050ae8a, "regs() -> (ecx, edx); gfields={0x00679b5c:u32{=0x10001000,0x50001000,0xf0001000,0x10005000,0x10009000,0x1000f000,0x50005000,0xf000f000,0x90009000,0x90001000,0x1000c000,0xc0001000,0x70003000}}")
