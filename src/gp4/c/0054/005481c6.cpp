#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(uint32_t, 0x00822284)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)

static const uint32_t kTextBuf = 0x00823100u;

// Draws the drivers' race points into the rectangle at esi (words at +4..+0xa): at most six rows in the order of
// 0x007c31dc (low six bits, one-based; numbers outside the 22 cars and cars whose line time is 0x80000000 or at
// most -1000 are skipped but take a row), ending at the first row without points. Each row is the position with
// its ordinal suffix, the driver name and the points. pushal/popal keeps every register; the flags are those of
// the last `or eax, eax` or row-count compare.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005481c6
void __cdecl RacePointsScreen_DrawDrivers(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);

    const uint16_t* rect = reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(c.esi));
    c.ebx = rect[2];
    c.eax = rect[3];
    c.ebp = rect[4];
    c.ecx = rect[5];
    g_nResultsDraw_RectX1 = c.ebx;
    g_nResultsDraw_RectY1 = c.eax;
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);

    uint32_t flags;
    g_nResults_RowIndex = 0u;
    do {
        c.ebx = g_nResults_RowIndex + 0x007c31dcu;
        c.eax = (*reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.ebx)) & 0x3fu) - 1u;
        if (c.eax < 0x16u) {
            g_nResults_CurDriverIdx = c.eax;
            c.eax = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>((c.eax << 2) + 0x007c3208u));
            if (c.eax != 0x80000000u && static_cast<int32_t>(c.eax) > -1000) {
                c.ebx = g_nResults_RowIndex + 0x007c3bb2u;
                c.eax = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.ebx));
                if (c.eax == 0u) {
                    flags = gp4::flags::logic32(c.eax);
                    break;
                }
                g_nResults_CurPoints = c.eax;

                c.ebx = g_nResultsDraw_RectX1;
                c.eax = g_nResultsDraw_RectY1;
                gp4::call_regs(0x0054cb7e, c);
                c.eax = 7u;
                gp4::call_regs(0x0054cb71, c);

                c.edi = kTextBuf;
                c.eax = g_nResults_RowIndex + 1u;
                c.ebx &= 0xffff00ffu;
                gp4::call_regs(0x0054dad5, c);
                gp4::call_regs(0x0054d763, c);
                gp4::call_regs(0x0054d798, c);
                c.esi = kTextBuf;
                gp4::call_regs(0x0054d211, c);

                c.ebx = g_nResultsDraw_RectX1 + 0x3du;
                gp4::call_regs(0x0054cbca, c);
                c.eax = 1u;
                gp4::call_regs(0x0054cb71, c);
                c.esi = g_nResults_CurDriverIdx + 0xb90u;
                gp4::call_regs(0x0054d1a2, c);

                c.eax = g_nResults_CurPoints;
                c.edi = kTextBuf;
                c.ebx &= 0xffff00ffu;
                gp4::call_regs(0x0054dad5, c);
                c.esi = kTextBuf;
                c.ebx = g_nResultsDraw_RectX1 + 0x11fu;
                gp4::call_regs(0x0054d708, c);
                gp4::call_regs(0x0054d211, c);
            }
        }
        g_nResultsDraw_RectY1 += 0x12u;
        g_nResults_RowIndex += 1u;
        flags = gp4::flags::sub32(g_nResults_RowIndex, 6u);
    } while (g_nResults_RowIndex < 6u);

    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x005481c6, RacePointsScreen_DrawDrivers,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:bytes, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=script_0054d798+script_all_00835846+list_00549db9+textout_0054d211; "
         "gfields={0x007c31dc*6/1:u8{=0,1,2,3,4,5,0xb,0x15,0x16,0x17,0x41,0x96,0xff}, "
         "0x007c3208*22/4:u32{=0x80000000,0x80000001,0xfffffc17,0xfffffc18,0xfffffc19,0,1,0x1000,0x7fffffff}, "
         "0x007c3bb2*6/1:u8{=0,1,2,3,4,6,10,26,99,255}}")
