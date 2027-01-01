#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_CurTeamIdx GP4_GLOBAL(uint32_t, 0x0082227c)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(uint32_t, 0x00822284)
#define g_abResults_TeamOrderByRacePoints_11 GP4_ARRAY(uint8_t, 0x00831aae)
#define g_abResults_TeamRacePointsAndBest_11x2 GP4_ARRAY(uint8_t, 0x00831ab9)

// Prints the constructors race points page (text 0x364): team race points are recalculated, then at most
// six teams with points get a row with position, team/engine name and points.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00545571
void __cdecl ResultPrint_ConstructorRacePoints(gp4::Regs* r) {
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
            gp4::call_regs(0x005488ca, c);
            c.esi = 0x364u;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);
            g_nResults_RowIndex = 0;
            do {
                c.ebx = g_nResults_RowIndex + 0x00831aaeu;
                c.eax = g_abResults_TeamOrderByRacePoints_11[g_nResults_RowIndex];
                if (c.eax >= 0xbu) {
                    break;
                }
                g_nResults_CurTeamIdx = c.eax;
                c.ebx = (g_nResults_RowIndex << 1) + 0x00831ab9u;
                c.eax = g_abResults_TeamRacePointsAndBest_11x2[g_nResults_RowIndex * 2u];
                if (c.eax == 0u) {
                    break;
                }
                g_nResults_CurPoints = c.eax;
                c.eax = g_nResults_RowIndex + 8u;
                const uint32_t position[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, position);
                c.eax = g_nResults_RowIndex + 1u;
                c.edi = 0x00823100u;
                gp4::call_regs(0x00546740, c);
                c.esi = 0x00823100u;
                gp4::call_regs(0x005461e9, c);
                const uint32_t nameColumn[1] = {0x16u};
                gp4::call_regs_stdcall(0x005462cb, c, nameColumn);
                c.eax = g_nResults_CurTeamIdx;
                c.edi = 0x00823100u;
                gp4::call_regs(0x00545edb, c);
                c.esi = 0x00823100u;
                gp4::call_regs(0x00545f09, c);
                const uint32_t pointsColumn[1] = {0x3cu};
                gp4::call_regs_stdcall(0x005462cb, c, pointsColumn);
                c.eax = g_nResults_CurPoints;
                c.ebx &= 0xffff00ffu;
                c.edi = 0x00823100u;
                gp4::call_regs(0x0054642c, c);
                c.esi = 0x00823100u;
                gp4::call_regs(0x005461e9, c);
                g_nResults_RowIndex = g_nResults_RowIndex + 1u;
            } while (g_nResults_RowIndex < 6u);

            c.ecx = g_nResults_RowIndex;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.ecx, 0xau));
            c.ecx += 0xau;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00545571, ResultPrint_ConstructorRacePoints, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=layout=texttable_00835846; gfields={0x007c31dc*22:u8{=1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22}, 0x007c3208*22:u32{=0,60000,0x80000000,0xffffffff}, 0x007c3bb2*22:u8{=0,1,2,6,10}, 0x007c2a48*22:u8{=1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22}}; model=0x52e1bc+0x53c8c8+0x54acd3+0x54ad3c+0x54faff+0x54fb87+0x544911+0x544993+0x545afa+0x545b4e+0x545efe+0x545f09+0x5461e9+0x546293+0x5462cb")
