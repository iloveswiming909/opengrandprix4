#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_awChamp_DriverPoints GP4_ARRAY(uint16_t, 0x007a93fa)
#define g_abSeason_FinishPosByDriverAndRace GP4_ARRAY(int8_t, 0x007c2f2d)
#define DAT_007c3bb1 GP4_ARRAY(uint8_t, 0x007c3bb1)
#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_bSeasonResults_DisplayMode GP4_GLOBAL(uint8_t, 0x008222ef)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nSeasonDraw_CellX GP4_GLOBAL(uint32_t, 0x00831b44)
#define g_nSeasonDraw_RowY_NoWriter GP4_GLOBAL(uint32_t, 0x00831b48)

static const uint32_t kTextBuf = 0x00823100u;

// Old season-table row for the driver in eax: name, 17 race cells (finishing position, only the top 6
// in mode != 0, or points by position in mode 2) and the points total. pushal/popal keeps every register;
// the flags are those of the points test or of the last colour call.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00547c14
void __cdecl SeasonScreen_DrawDriverRow_EAX_Unreferenced(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    g_nResults_CurDriverIdx = c.eax;
    c.esi = c.eax + 0xb90u;
    c.ebx = g_nResultsDraw_RectX1;
    g_nSeasonDraw_CellX = c.ebx;
    c.eax = g_nSeasonDraw_RowY_NoWriter;
    gp4::call_regs(0x0054cb7e, c);
    gp4::call_regs(0x0054d1a2, c);

    const int8_t* cell = g_abSeason_FinishPosByDriverAndRace + g_nResults_CurDriverIdx * 0x11u;
    g_nSeasonDraw_CellX += 0xc2u;
    for (uint32_t n = 0x11u; n != 0; --n, ++cell) {
        c.ecx = n;
        c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cell));
        c.eax = static_cast<uint32_t>(static_cast<int32_t>(*cell));
        if (static_cast<int32_t>(c.eax) > 0 && (g_bSeasonResults_DisplayMode == 0 || c.eax <= 6u)) {
            c.edi = kTextBuf;
            if (g_bSeasonResults_DisplayMode == 2) {
                c.eax = DAT_007c3bb1[c.eax];
            }
            c.ebx &= 0xffff00ffu;
            gp4::call_regs(0x0054dad5, c);
            c.esi = kTextBuf;
            gp4::call_regs(0x0054d6f2, c);
            c.ebx = 0u - (c.eax >> 1);
            c.ebx += g_nSeasonDraw_CellX;
            gp4::call_regs(0x0054cbca, c);
            gp4::call_regs(0x0054d211, c);
        }
        g_nSeasonDraw_CellX += 0x18u;
    }
    c.ecx = 0;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cell));
    g_nSeasonDraw_CellX += 0x10u;

    c.esi = (g_nResults_CurDriverIdx << 1) + 0x007a93fau;
    c.eax = *reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(c.esi));
    uint32_t flags = gp4::flags::logic32(c.eax);
    if (c.eax != 0) {
        c.edi = kTextBuf;
        c.ebx &= 0xffff00ffu;
        gp4::call_regs(0x0054dad5, c);
        c.eax = 0x1f1fu;
        gp4::call_regs(0x0054cc96, c);
        c.esi = kTextBuf;
        c.ebx = g_nSeasonDraw_CellX;
        gp4::call_regs(0x0054d708, c);
        gp4::call_regs(0x0054d211, c);
        c.eax = 0x7fffu;
        gp4::call_regs(0x0054cc96, c);
        flags = c.eflags;
    }

    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x00547c14, SeasonScreen_DrawDriverRow_EAX_Unreferenced,
         "regs(eax:u32[0..21], edx:u32) -> (eax, cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=textout_0054d211; "
         "gfields={0x00838686*22/4:ptr[0x40]:u8{0x20,0x41,0x42,0}, 0x007c2f2d*374/1:u8{=0,1,2,6,7,0x14,0x80,0xff}, "
         "0x007c3bb1*32/1:u8, 0x008222ef:u8{=0,1,2}, 0x007a93fa*22/2:u16{=0,0,1,10,123,0xffff}}")
