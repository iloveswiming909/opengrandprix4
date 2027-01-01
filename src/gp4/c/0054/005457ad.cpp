#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_awChamp_TeamPoints GP4_ARRAY(int16_t, 0x007a9426)
#define g_abChamp_TeamStandingOrder GP4_ARRAY(uint8_t, 0x007a9452)
#define g_nResults_CurTeamIdx GP4_GLOBAL(uint32_t, 0x0082227c)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(int32_t, 0x00822284)
#define g_nResultPrint_NumScoringEntries GP4_GLOBAL(uint32_t, 0x00822294)

static const uint32_t kTextBuf = 0x00823100u;

// Prints the constructors championship page (text 0x366): the standings are recalculated and each team
// with points gets a row with its position (text 0x8f for a full tie), team/engine name and points.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005457ad
void __cdecl ResultPrint_ConstructorsChampionship(gp4::Regs* r) {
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
            gp4::call_regs(0x005486f7, c);
            gp4::call_regs(0x0054873e, c);
            gp4::call_regs(0x005487cb, c);

            uint32_t scoring = 0;
            for (uint32_t team = 0; team < 11u; ++team) {
                if (g_awChamp_TeamPoints[team] != 0) {
                    ++scoring;
                }
            }
            g_nResultPrint_NumScoringEntries = scoring;
            c.eax = scoring;
            c.ebx = 0x007a943cu;
            c.ecx = 0;
            c.esi = 0x366u;
            gp4::call_regs(0x00545efe, c);
            const uint32_t heading[2] = {0x28u, 4u};
            gp4::call_regs_stdcall(0x00546293, c, heading);
            gp4::call_regs(0x00545e3f, c);

            g_nResults_RowIndex = 0;
            do {
                c.eax = g_nResults_RowIndex + 8u;
                const uint32_t position[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, position);
                c.edi = kTextBuf;
                const uint32_t team = g_abChamp_TeamStandingOrder[g_nResults_RowIndex];
                g_nResults_CurTeamIdx = team;
                c.esi = 0x007a9426u + team * 2u;
                c.eax = static_cast<uint32_t>(static_cast<int32_t>(g_awChamp_TeamPoints[team]));
                g_nResults_CurPoints = static_cast<int32_t>(c.eax);
                if (c.eax == 0u) {
                    break;
                }
                if (static_cast<int32_t>(c.eax) < 0) {
                    c.esi = 0x8fu;
                    gp4::call_regs(0x0054d798, c);
                } else {
                    c.eax = g_nResults_RowIndex + 1u;
                    c.ebx = (c.ebx & 0xffff0000u) | 0x4020u;
                    c.ecx = (c.ecx & 0xffffff00u) | 2u;
                    gp4::call_regs(0x0054642c, c);
                }
                c.esi = kTextBuf;
                gp4::call_regs(0x005461e9, c);
                const uint32_t nameColumn[1] = {0x16u};
                gp4::call_regs_stdcall(0x005462cb, c, nameColumn);
                c.eax = g_nResults_CurTeamIdx;
                c.edi = kTextBuf;
                gp4::call_regs(0x00545edb, c);
                c.esi = kTextBuf;
                gp4::call_regs(0x00545f09, c);
                const uint32_t pointsColumn[1] = {0x3cu};
                gp4::call_regs_stdcall(0x005462cb, c, pointsColumn);
                c.edi = kTextBuf;
                c.eax = static_cast<uint32_t>(g_nResults_CurPoints) & 0x7fffu;
                c.ebx = (c.ebx & 0xffff0000u) | 0x4020u;
                c.ecx = (c.ecx & 0xffffff00u) | 2u;
                gp4::call_regs(0x0054642c, c);
                c.esi = kTextBuf;
                gp4::call_regs(0x005461e9, c);
                g_nResults_RowIndex = g_nResults_RowIndex + 1u;
            } while (g_nResults_RowIndex < 11u);

            const uint32_t lines = g_nResultPrint_NumScoringEntries;
            c.ecx = lines + 0xcu;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(lines, 0xcu));
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005457ad, ResultPrint_ConstructorsChampionship, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=script_all_00835846+cursor_00545f09+surf_0054654a+cnt_00548836+words_0054888e+slots_005401a2+pairs_005487cb+state_0040dfe9+tabs_0043ced2; model=0x544911+0x544993+0x545e3f+0x5461e9+0x54acd3+0x54ad3c")
