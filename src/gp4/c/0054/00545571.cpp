#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_CurTeamIdx GP4_GLOBAL(uint32_t, 0x0082227c)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(uint32_t, 0x00822284)

// Prints the constructors' race points page (text 0x364): at most six teams in the order of 0x00831aae, ending
// at the first team index of 11 or above or the first team without points.
// Nothing is printed unless 0x0054acd3 sets CF and 0x00544911 leaves it clear.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00545571
void __cdecl ResultPrint_ConstructorRacePoints(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

#define TEXT_BUF 0x00823100u
#define COLUMN(col) { const uint32_t a[1] = {col}; gp4::call_regs_stdcall(0x005462cb, c, a); }

    gp4::call_regs(0x0054acd3, c);
    if (c.eflags & gp4::CF) {
        const uint32_t mode[1] = {1u};
        gp4::call_regs_stdcall(0x00544911, c, mode);
        if (!(c.eflags & gp4::CF)) {
            gp4::call_regs(0x005488ca, c);
            c.esi = 0x364u;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);

            g_nResults_RowIndex = 0u;
            do {
                c.ebx = g_nResults_RowIndex + 0x00831aaeu;
                c.eax = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.ebx));
                if (c.eax >= 0xbu) break;
                g_nResults_CurTeamIdx = c.eax;
                c.ebx = (g_nResults_RowIndex << 1) + 0x00831ab9u;
                c.eax = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.ebx));
                if (c.eax == 0u) break;
                g_nResults_CurPoints = c.eax;

                c.eax = g_nResults_RowIndex + 8u;
                const uint32_t pos[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, pos);
                c.eax = g_nResults_RowIndex + 1u;
                c.edi = TEXT_BUF;
                gp4::call_regs(0x00546740, c);
                c.esi = TEXT_BUF;
                gp4::call_regs(0x005461e9, c);
                COLUMN(0x16u);
                c.eax = g_nResults_CurTeamIdx;
                c.edi = TEXT_BUF;
                gp4::call_regs(0x00545edb, c);
                c.esi = TEXT_BUF;
                gp4::call_regs(0x00545f09, c);
                COLUMN(0x3cu);
                c.eax = g_nResults_CurPoints;
                c.ebx &= 0xffff00ffu;
                c.edi = TEXT_BUF;
                gp4::call_regs(0x0054642c, c);
                c.esi = TEXT_BUF;
                gp4::call_regs(0x005461e9, c);
                g_nResults_RowIndex += 1u;
            } while (g_nResults_RowIndex < 6u);

            c.ecx = g_nResults_RowIndex + 0xau;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00545571, ResultPrint_ConstructorRacePoints, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+order_00532396+pairs_005487cb+script_0054d798; model=0x54acd3+0x54ad3c+0x544911+0x544993+0x546293+0x545efe+0x545afa+0x545b4e+0x5462cb+0x5461e9+0x545f09; gfields={0x00831aae*6/1:u8{=0,1,2,3,4,5,6,7,8,9,10,11}, 0x00831ab9*6/2:u8{=1,2,3,5,6,8,10,16,26,0}, 0x007ab53c:u8{=0,1}}")
