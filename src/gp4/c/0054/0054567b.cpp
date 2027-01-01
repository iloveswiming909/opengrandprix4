#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_awChamp_DriverPoints GP4_ARRAY(int16_t, 0x007a93fa)
#define g_abChamp_DriverStandingOrder GP4_ARRAY(uint8_t, 0x007a943c)
#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(int32_t, 0x00822284)
#define g_nResultPrint_NumScoringEntries GP4_GLOBAL(uint32_t, 0x00822294)

// Prints the drivers championship page (text 0x365): every driver with points, in standing order, with
// the position (" =" when bit 15 of the points marks a tie), name and points.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054567b
void __cdecl ResultPrint_DriversChampionship(gp4::Regs* r) {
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
            gp4::call_regs(0x0054857e, c);
            gp4::call_regs(0x00548602, c);
            gp4::call_regs(0x0054868c, c);
            uint32_t scoring = 0;
            for (int i = 0; i < 0x16; ++i) {
                if (g_awChamp_DriverPoints[i] != 0) {
                    ++scoring;
                }
            }
            c.eax = scoring;
            c.ebx = 0x007a93fa + 0x2c;
            c.ecx = 0;
            g_nResultPrint_NumScoringEntries = scoring;
            c.esi = 0x365;
            gp4::call_regs(0x00545efe, c);
            const uint32_t heading[2] = {0x28u, 4u};
            gp4::call_regs_stdcall(0x00546293, c, heading);
            gp4::call_regs(0x00545e3f, c);
            g_nResults_RowIndex = 0;
            do {
                c.eax = g_nResults_RowIndex + 8;
                const uint32_t position[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, position);
                c.edi = 0x00823100;
                const uint32_t driver = g_abChamp_DriverStandingOrder[g_nResults_RowIndex];
                g_nResults_CurDriverIdx = driver;
                c.esi = 0x007a93fa + driver * 2;
                const int32_t points = g_awChamp_DriverPoints[driver];
                c.eax = static_cast<uint32_t>(points);
                g_nResults_CurPoints = points;
                if (points != 0) {
                    if (points < 0) {
                        c.esi = 0x8f;
                        gp4::call_regs(0x0054d798, c);
                    } else {
                        c.eax = g_nResults_RowIndex + 1;
                        c.ebx = (c.ebx & 0xffff0000u) | 0x4020u;
                        c.ecx = (c.ecx & 0xffffff00u) | 2u;
                        gp4::call_regs(0x0054642c, c);
                    }
                    c.esi = 0x00823100;
                    gp4::call_regs(0x005461e9, c);
                    const uint32_t nameColumn[1] = {0x16u};
                    gp4::call_regs_stdcall(0x005462cb, c, nameColumn);
                    c.eax = g_nResults_CurDriverIdx;
                    gp4::call_regs(0x00545ea5, c);
                    const uint32_t pointsColumn[1] = {0x3cu};
                    gp4::call_regs_stdcall(0x005462cb, c, pointsColumn);
                    c.edi = 0x00823100;
                    c.eax = static_cast<uint32_t>(g_nResults_CurPoints) & 0x7fffu;
                    c.ebx = (c.ebx & 0xffff0000u) | 0x4020u;
                    c.ecx = (c.ecx & 0xffffff00u) | 2u;
                    gp4::call_regs(0x0054642c, c);
                    c.esi = 0x00823100;
                    gp4::call_regs(0x005461e9, c);
                }
                g_nResults_RowIndex = g_nResults_RowIndex + 1;
            } while (g_nResults_RowIndex < 0x16u);

            c.ecx = g_nResultPrint_NumScoringEntries;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.ecx, 0xau));
            c.ecx += 0xa;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0054567b, ResultPrint_DriversChampionship, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=trk_007ad894+cnt_00548836+words_0054888e+idx_0054868c+script_all_00835846+cursor_00545f09+surf_0054654a; model=0x544911+0x544993+0x545e3f+0x5461e9+0x54acd3+0x54ad3c")
