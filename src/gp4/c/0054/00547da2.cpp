#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(int32_t, 0x00822284)
#define g_anScrollList_DriversChamp GP4_GLOBAL(uint32_t, 0x008222b0)
#define g_nChamp_NumScoringDrivers GP4_GLOBAL(uint32_t, 0x008236ac)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectX2 GP4_GLOBAL(uint32_t, 0x00831a8b)
#define g_nResultsDraw_RectY2 GP4_GLOBAL(uint32_t, 0x00831a8f)
#define g_nChampDraw_DriverRowY GP4_GLOBAL(uint32_t, 0x00831b50)

static const uint32_t kTextBuf = 0x00823100u;

// Draws the drivers' championship standings into the rectangle at esi (words at +4..+0xa): rows of 18 px starting
// at y1 - scroll * 9, only those inside the rectangle. Each row with points draws the position with its suffix (or
// text 0x8e for negative points), the driver name and, for non-negative points, the points. pushal/popal keeps every
// register; the flags are those of the last row-position or row-count compare.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00547da2
void __cdecl ChampScreen_DrawDriverStandings(gp4::Regs* r) {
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
    g_nResultsDraw_RectX2 = c.ebp;
    g_nResultsDraw_RectY2 = c.ecx;
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x0054cd42, c);

    uint32_t flags;
    c.eax = g_anScrollList_DriversChamp * 9u;
    c.eax = (0u - c.eax) + g_nResultsDraw_RectY1;
    g_nChampDraw_DriverRowY = c.eax;
    g_nResults_RowIndex = 0u;
    for (;;) {
        c.eax = g_nChampDraw_DriverRowY;
        if (static_cast<int32_t>(c.eax) >= static_cast<int32_t>(g_nResultsDraw_RectY2)) {
            flags = gp4::flags::sub32(c.eax, g_nResultsDraw_RectY2);
            break;
        }
        c.eax += 0x12u;
        if (static_cast<int32_t>(c.eax) > static_cast<int32_t>(g_nResultsDraw_RectY1)) {
            c.eax = g_nChampDraw_DriverRowY;
            gp4::call_regs(0x0054cbd1, c);
            c.esi = g_nResults_RowIndex + 0x007a943cu;
            c.ebx = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.esi));
            g_nResults_CurDriverIdx = c.ebx;
            c.ebx = (c.ebx << 1) + 0x007a93fau;
            c.eax = static_cast<uint32_t>(
                static_cast<int32_t>(*reinterpret_cast<const int16_t*>(static_cast<uintptr_t>(c.ebx))));
            g_nResults_CurPoints = static_cast<int32_t>(c.eax);
            c.edi = kTextBuf;
            if (c.eax != 0u) {
                if (static_cast<int32_t>(c.eax) < 0) {
                    c.esi = 0x8eu;
                    gp4::call_regs(0x0054d798, c);
                } else {
                    c.eax = g_nResults_RowIndex + 1u;
                    c.ebx &= 0xffff00ffu;
                    gp4::call_regs(0x0054dad5, c);
                    gp4::call_regs(0x0054d763, c);
                    gp4::call_regs(0x0054d798, c);
                }
                c.eax = 7u;
                gp4::call_regs(0x0054cb71, c);
                c.esi = kTextBuf;
                c.ebx = g_nResultsDraw_RectX1;
                gp4::call_regs(0x0054cbca, c);
                gp4::call_regs(0x0054d211, c);
                c.ebx = g_nResultsDraw_RectX1 + 0x3du;
                gp4::call_regs(0x0054cbca, c);
                c.eax = 1u;
                gp4::call_regs(0x0054cb71, c);
                c.esi = g_nResults_CurDriverIdx + 0xb90u;
                gp4::call_regs(0x0054d1a2, c);
                c.eax = static_cast<uint32_t>(g_nResults_CurPoints);
                if (static_cast<int32_t>(c.eax) >= 0) {
                    c.edi = kTextBuf;
                    c.ebx &= 0xffff00ffu;
                    c.eax &= 0x7fffu;
                    gp4::call_regs(0x0054dad5, c);
                    c.esi = kTextBuf;
                    c.ebx = g_nResultsDraw_RectX1 + 0x11fu;
                    gp4::call_regs(0x0054d708, c);
                    gp4::call_regs(0x0054d211, c);
                }
            }
        }
        g_nResults_RowIndex += 1u;
        c.eax = g_nResults_RowIndex;
        if (c.eax >= g_nChamp_NumScoringDrivers) {
            flags = gp4::flags::sub32(c.eax, g_nChamp_NumScoringDrivers);
            break;
        }
        g_nChampDraw_DriverRowY += 0x12u;
    }

    gp4::call_regs(0x0054cd61, c);
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x00547da2, ChampScreen_DrawDriverStandings,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:{4:u16, 6:u16{=0,20,100,200}, 8:u16, 0xa:u16{=0,100,200,300,400}}, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=script_0054d798+script_all_00835846+list_00549db9+textout_0054d211; "
         "gfields={0x008222b0:u32{=0,1,2,5,12,40}, 0x008236ac:u32{=0,1,2,3,6,10,22}, "
         "0x007a943c*22/1:u8{=0,1,2,3,4,5,11,21}, "
         "0x007a93fa*22/2:u16{=0,1,2,10,26,99,255,0xffff,0x8000,0x7fff}}")
