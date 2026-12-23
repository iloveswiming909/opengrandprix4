#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_wRace_TotalLaps GP4_GLOBAL(uint16_t, 0x007c2e96)
#define DAT_0081e4fe GP4_GLOBAL(uint8_t, 0x0081e4fe)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectX2 GP4_GLOBAL(uint32_t, 0x00831a8b)
#define g_nResultsDraw_RectY2 GP4_GLOBAL(uint32_t, 0x00831a8f)
#define g_dwLapChart_RowLapPosBufPtr GP4_GLOBAL(uint32_t, 0x00831b61)
#define g_anLapChart_LapColumnX_100 GP4_ARRAY(uint32_t, 0x00831b65)
#define g_nLapChart_PrevPointX GP4_GLOBAL(uint32_t, 0x00831cf5)
#define g_nLapChart_PrevPointY GP4_GLOBAL(uint32_t, 0x00831cf9)
#define g_abLapChart_HighlightRows_6 GP4_ARRAY(uint8_t, 0x00831cfd)
#define g_anLapChart_HighlightColour15_6 GP4_ARRAY(uint32_t, 0x00831d1c)
#define g_bLapChart_ShowPitStops GP4_GLOBAL(uint8_t, 0x00831d66)

// Draw routine of the lap chart item (esi): rectangle from the words at +4..+0xa, grid lines through removed
// stubs, then one line per row (22 rows) through the position of every lap, sent to the C++ chart; a "P" marks
// a pit stop. DAT_0081e4fe = FFh skips once. pushal/popal keeps every register. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x005493af
void __cdecl LapChart_DrawChartItem(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    if (DAT_0081e4fe == 0xff) {
        DAT_0081e4fe = 0;
        // flags of the equal compare: ZF and PF
        r->eflags = gp4::flags::merge(r->eflags, 0x44u);
        return;
    }

    c.eax = 0;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x1084u;
    gp4::call_regs(0x00531af4, c);
    const uint8_t* item = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.esi));
    c.ebx = *reinterpret_cast<const uint16_t*>(item + 4);
    c.eax = *reinterpret_cast<const uint16_t*>(item + 6);
    c.ebp = *reinterpret_cast<const uint16_t*>(item + 8);
    c.ecx = *reinterpret_cast<const uint16_t*>(item + 0xa);
    g_nResultsDraw_RectX1 = c.ebx;
    g_nResultsDraw_RectY1 = c.eax;
    g_nResultsDraw_RectX2 = c.ebp;
    g_nResultsDraw_RectY2 = c.ecx;
    gp4::call_regs(0x00531b05, c);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b2e, c);
    c.eax = 0x2108u;
    gp4::call_regs(0x00531af4, c);

    c.edx = 0;
    do {
        c.ebx = g_nResultsDraw_RectX1;
        c.ecx = g_nResultsDraw_RectX2;
        c.eax = c.edx * 16 + 8 + g_nResultsDraw_RectY1;
        gp4::call_regs(0x00531b27, c);
        ++c.edx;
    } while (c.edx != 0x17);

    c.edx = 0;
    c.edi = 0x00831b65u;
    do {
        c.ebx = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c.edi)) + g_nResultsDraw_RectX1;
        c.eax = g_nResultsDraw_RectY1;
        c.ecx = g_nResultsDraw_RectY2;
        gp4::call_regs(0x00531b29, c);
        c.edi += 4;
        ++c.edx;
    } while (static_cast<uint16_t>(c.edx) != g_wRace_TotalLaps);

    c.esi = g_dwLapChart_RowLapPosBufPtr;
    g_nResults_RowIndex = 0;
    gp4::cdecl_<0x004fe860, void>();

    do {
        c.eax = g_nResults_RowIndex;
        int i = 0;
        while (i < 6 && static_cast<uint8_t>(c.eax) != g_abLapChart_HighlightRows_6[i])
            ++i;
        c.edi = 0x00831cfdu + i;
        c.ecx = 6 - i;
        if (i < 6)
            c.eax = g_anLapChart_HighlightColour15_6[i];
        else
            c.eax = 0x6318u;
        gp4::stdcall_<0x004fe890, void>(c.eax);
        gp4::call_regs(0x00531af4, c);
        gp4::call_regs(0x0054cc96, c);

        c.ebx = g_nResultsDraw_RectX1;
        g_nLapChart_PrevPointX = c.ebx;
        c.eax = g_nResults_RowIndex * 16 + 8 + g_nResultsDraw_RectY1;
        g_nLapChart_PrevPointY = c.eax;
        c.ecx = 0;
        c.edi = 0x00831b65u;
        do {
            const uint32_t savedEsi = c.esi;
            const uint32_t savedEdi = c.edi;
            const uint32_t lap = c.ecx;
            const uint8_t* pos = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.esi));
            c.eax = (c.eax & 0xffffff00u) | *pos;
            if (static_cast<uint8_t>(c.eax) != 0xff) {
                c.eax = (c.eax & 0x7f) * 16 + 8 + g_nResultsDraw_RectY1;
                c.ebx = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c.edi)) + g_nResultsDraw_RectX1;
                c.ebp = g_nLapChart_PrevPointX;
                c.ecx = g_nLapChart_PrevPointY;
                g_nLapChart_PrevPointX = c.ebx;
                g_nLapChart_PrevPointY = c.eax;
                gp4::stdcall_<0x004fe8e0, void>(c.ebx, c.eax, c.ebp, c.ecx);
                gp4::call_regs(0x00531b07, c);
                if ((*pos & 0x80) != 0 && g_bLapChart_ShowPitStops != 0) {
                    c.ebx -= 2;
                    c.eax -= 5;
                    gp4::call_regs(0x0054cb7e, c);
                    c.eax = (c.eax & 0xffffff00u) | 0x50u;
                    gp4::call_regs(0x0054d3a1, c);
                    c.ecx = lap;
                    gp4::stdcall_<0x004fe970, void>(c.ecx);
                }
            } else if (c.ecx != 0 && pos[-1] != 0xff) {
                c.ebx = g_nLapChart_PrevPointX;
                c.eax = g_nLapChart_PrevPointY;
                c.ebp = c.ebx;
                c.ecx = c.eax;
                c.ebx -= 1;
                c.eax -= 1;
                c.ebp += 1;
                c.ecx += 1;
                gp4::call_regs(0x00531b2e, c);
            }
            c.ecx = lap + 1;
            c.edi = savedEdi + 4;
            c.esi = savedEsi + 1;
        } while (static_cast<uint16_t>(c.ecx) != g_wRace_TotalLaps);

        gp4::stdcall_<0x004fea70, void>(c.eax, 7);
        ++g_nResults_RowIndex;
        c.eax = g_nResults_RowIndex;
    } while (c.eax != 0x16);

    gp4::call_regs(0x00531b04, c);
    c.eax = 1;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x005493af, LapChart_DrawChartItem,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:{4:u16, 6:u16, 8:u16, 0xa:u16}, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=log_004fd730+list_00549db9; "
         "gfields={0x0081e4fe:u8{=0xff,0,0,1}, 0x007c2e96:u16{=1,2,3,5}, 0x00831b61:ptr[0x80]:u8{=0,1,5,21,0x81,0x95,0xff,0xff}, "
         "0x00831b65*5/4:u32, 0x00831cfd*6/1:u8{=0,1,2,5,21,0xff}, 0x00831d1c*6/4:u32, 0x00831d66:u8{=0,0xff}, "
         "0x00abbc74:u32[0..40], 0x00abbc78:u32[0..12], 0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*57/4:nptr[0x40]:{0x30:i32{=0,1,2}}}")
