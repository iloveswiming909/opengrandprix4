#include <gp4/gp4.h>

#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_bResults_ShowSpeedNotTime GP4_GLOBAL(uint8_t, 0x008222ed)
#define g_nResults_NumRows GP4_GLOBAL(uint32_t, 0x00831a61)
#define g_dwPrint_FontNormal GP4_GLOBAL(uint32_t, 0x00b1bf24)
#define g_dwPrint_FontItalic GP4_GLOBAL(uint32_t, 0x00b1bf2c)
#define bestLapOrder GP4_ARRAY(uint8_t, 0x00675958)
#define g_anTiming_BestLapTime GP4_ARRAY(uint32_t, 0x00675970)

// Prints the driver best laps page (text 0x5ec): one row pair per result, with the position, driver
// name, best lap time or speed (empty for a time of 0x20000000 or more), team and engine.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00544fa6
void __cdecl ResultPrint_DriverBestLaps(gp4::Regs* r) {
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
            c.esi = 0x5ec;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);
            g_nResults_RowIndex = 0;
            do {
                c.eax = g_nResults_RowIndex * 2 + 8;
                const uint32_t position[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, position);
                c.eax = g_nResults_RowIndex + 1;
                c.edi = 0x00823100;
                gp4::call_regs(0x00546740, c);
                c.esi = 0x00823100;
                gp4::call_regs(0x005461e9, c);
                const uint32_t nameColumn[1] = {0x16u};
                gp4::call_regs_stdcall(0x005462cb, c, nameColumn);

                c.esi = 0x00675958 + g_nResults_RowIndex;
                const int32_t driver = static_cast<int32_t>(bestLapOrder[g_nResults_RowIndex] & 0x3f) - 1;
                c.eax = static_cast<uint32_t>(driver);
                if (driver >= 0) {
                    g_nResults_CurDriverIdx = c.eax;
                    gp4::call_regs(0x00545ea5, c);
                    const uint32_t timeColumn[1] = {0x3cu};
                    gp4::call_regs_stdcall(0x005462cb, c, timeColumn);

                    c.esi = 0x00675970 + g_nResults_CurDriverIdx * 4;
                    c.eax = g_anTiming_BestLapTime[g_nResults_CurDriverIdx];
                    if (c.eax < 0x20000000u) {
                        uint32_t mode = g_bResults_ShowSpeedNotTime;
                        if (mode >= 2) {
                            mode = 1;
                        }
                        c.ebx = 0x00545070 + mode * 4;
                        switch (mode) {
                        case 0:
                            gp4::call_regs(0x005450f4, c);
                            break;
                        case 1:
                            gp4::call_regs(0x00545147, c);
                            break;
                        }
                    }

                    c.eax = g_nResults_RowIndex * 2 + 9;
                    const uint32_t teamPosition[2] = {0x16u, c.eax};
                    gp4::call_regs_stdcall(0x00546293, c, teamPosition);
                    c.eax = g_nResults_CurDriverIdx;
                    c.edi = 0x00823100;
                    gp4::call_regs(0x00545ed0, c);
                    const uint32_t italic[1] = {g_dwPrint_FontItalic};
                    gp4::call_regs_stdcall(0x00546636, c, italic);
                    c.esi = 0x00823100;
                    gp4::call_regs(0x00545f09, c);
                    const uint32_t normal[1] = {g_dwPrint_FontNormal};
                    gp4::call_regs_stdcall(0x00546636, c, normal);
                }
                g_nResults_RowIndex = g_nResults_RowIndex + 1;
                c.eax = g_nResults_RowIndex;
            } while (g_nResults_RowIndex < g_nResults_NumRows);
            c.ecx = g_nResults_NumRows * 2 + 0xa;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    *r = c;
}
GP4_IMPL(0x00544fa6, ResultPrint_DriverBestLaps, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846+cursor_00545f09+surf_0054654a; gfields={0x00831a61:u32{=1,2,3}, 0x00675958:u8{=0,1,2,3,4}, 0x00675959:u8{=0,1,2,3,4}, 0x0067595a:u8{=0,1,2,3,4}, 0x00675970*4:u32{=0,1000,60000,0x1fffffff,0x20000000,0xffffffff}, 0x008222ed:u8{=0,1,2,0xff}}; model=0x544911+0x544993+0x5450f4+0x545147+0x545afa+0x545b4e+0x5461e9+0x54acd3+0x54ad3c")
