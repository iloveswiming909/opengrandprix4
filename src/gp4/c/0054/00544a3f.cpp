#include <gp4/gp4.h>

#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nMenuDraw_RecordTextX GP4_GLOBAL(uint32_t, 0x00822288)
#define g_nResults_NumRows GP4_GLOBAL(uint32_t, 0x00831a61)
#define g_bResults_NamesOnlyForHumans GP4_GLOBAL(uint8_t, 0x00831a97)
#define g_bGrid_QualiDoneLayout GP4_GLOBAL(uint8_t, 0x00831ad8)
#define g_wTrackHdr_PoleSideWord0C GP4_GLOBAL(uint16_t, 0x007c2eba)
#define g_nQualiSessionsCompleted GP4_GLOBAL(int8_t, 0x007c2e7f)
#define g_abGrid_StartOrder_22 GP4_ARRAY(uint8_t, 0x007c31f2)
#define g_abEntry_CarIdWithFlags GP4_ARRAY(uint8_t, 0x007c2a48)
#define g_anQuali_GridTimeByDriver GP4_ARRAY(uint32_t, 0x007c30d4)

// Prints the starting grid page: title, track line, planned laps and column head, then per car a
// staggered position number, driver name and (after a qualifying session) qualifying time.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00544a3f
void __cdecl ResultPrint_StartingGrid(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0054acd3, c);
    if (c.eflags & 1u) {
        const uint32_t orientation[1] = {1u};
        gp4::call_regs_stdcall(0x00544911, c, orientation);
        if (!(c.eflags & 1u)) {
            c.esi = 0x360;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b41, c);
            c.esi = (g_wTrackHdr_PoleSideWord0C & 0x8000) ? 0x361 : 0x362;
            gp4::call_regs(0x00545efe, c);
            g_nResults_RowIndex = 0;
            do {
                uint32_t column = 0x34;
                if (g_wTrackHdr_PoleSideWord0C & 0x8000) {
                    column = 0x50 - column;
                }
                if (g_nResults_RowIndex & 1) {
                    column = 0x50 - column;
                }
                g_nMenuDraw_RecordTextX = column;
                c.esi = g_nResults_RowIndex;
                c.ebx = 0x007c31f2;
                g_nResults_CurDriverIdx =
                    static_cast<uint32_t>((g_abGrid_StartOrder_22[g_nResults_RowIndex] & 0x3f) - 1);
                c.eax = 0;
                if (g_bGrid_QualiDoneLayout == 0xff) {
                    c.eax = g_nResults_RowIndex << 1;
                }
                c.eax += 8;
                const uint32_t position[2] = {g_nMenuDraw_RecordTextX, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, position);

                c.edi = 0x00823100;
                c.eax = g_nResults_RowIndex + 1;
                c.ebx = (c.ebx & 0xffff0000u) | 0x4020u;
                c.ecx = (c.ecx & 0xffffff00u) | 2u;
                gp4::call_regs(0x0054642c, c);
                c.esi = 0x00823100;
                gp4::call_regs(0x005461b9, c);

                c.eax = g_nResults_RowIndex * 2 + 9;
                const uint32_t namePosition[2] = {g_nMenuDraw_RecordTextX, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, namePosition);

                c.esi = g_nResults_CurDriverIdx;
                if (g_bResults_NamesOnlyForHumans == 0 || (g_abEntry_CarIdWithFlags[c.esi] & 0xc0)) {
                    c.esi += 0xb90;
                    gp4::call_regs(0x00546168, c);
                    if (g_nQualiSessionsCompleted >= 1) {
                        c.eax = g_nResults_RowIndex * 2 + 0xa;
                        const uint32_t timePosition[2] = {g_nMenuDraw_RecordTextX, c.eax};
                        gp4::call_regs_stdcall(0x00546293, c, timePosition);
                        c.esi = 0x007c30d4 + g_nResults_CurDriverIdx * 4;
                        c.eax = g_anQuali_GridTimeByDriver[g_nResults_CurDriverIdx];
                        c.ebp = 0;
                        c.edi = 0x00823100;
                        gp4::call_regs(0x00545d7f, c);
                        c.esi = 0x00823100;
                        gp4::call_regs(0x005461b9, c);
                    }
                }
                g_nResults_RowIndex = g_nResults_RowIndex + 1;
                c.eax = g_nResults_RowIndex;
            } while (g_nResults_RowIndex < g_nResults_NumRows);
            c.ecx = 0x16 * 2 + 0xc;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    *r = c;
}
GP4_IMPL(0x00544a3f, ResultPrint_StartingGrid, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846+cursor_00545f09+surf_0054654a; gfields={0x00831ad8:u8{=0,0xff}, 0x00831a97:u8{=0,0,1}, 0x007c2e7f:u8{=0,1,2}, 0x007c2a48*0x40/1:u8{=0,1,0x40,0x80,0xc0}, 0x00831a61:u32{=1,2,3,4}, 0x007c31f2:u8{=1,2,3,0x41,0x82}, 0x007c31f3:u8{=1,2,3,0x41,0x82}, 0x007c31f4:u8{=4,5,0x45}, 0x007c31f5:u8{=6,0x16}, 0x007c2a48*24:u8{=0,1,0x40,0x80,0xc1}, 0x007c2eba:u16{=0,1,0x8000,0x8001}, 0x007c30d4*24:u32{=0,1000,60000,3600000,0xffffffff}}; model=0x544911+0x544993+0x545afa+0x545b41+0x546168+0x5461b9+0x54acd3+0x54ad3c+0x545efe+0x546293+0x54642c")
