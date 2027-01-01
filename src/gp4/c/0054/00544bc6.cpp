#include <gp4/gp4.h>

#define g_anTiming_QualiBestLapCopy GP4_ARRAY(uint32_t, 0x007c3184)
#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_anScrollList_QualiQuicklaps GP4_ARRAY(uint32_t, 0x008222c8)
#define g_bResults_ShowGapToLeader GP4_GLOBAL(uint8_t, 0x008222ec)
#define g_nResults_NumRows GP4_GLOBAL(uint32_t, 0x00831a61)
#define g_abResults_EntryOrder_22 GP4_ARRAY(uint8_t, 0x00831a69)
#define g_nResults_QuicklapsLeaderTimeMs GP4_GLOBAL(uint32_t, 0x00831b5c)
#define g_dwPrint_FontNormal GP4_GLOBAL(uint32_t, 0x00b1bf24)

static __declspec(noinline) uint32_t ScrollListRowCount(const uint32_t* list) {
    return list[1] >> 4;
}

// Prints the quicklaps result page (text 0xb40): one row per driver with position, driver name,
// best lap time and, from row 2 on, the gap to the quicklaps leader.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00544bc6
void __cdecl ResultPrint_QuicklapsResult(gp4::Regs* r) {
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
            const uint32_t font[1] = {g_dwPrint_FontNormal};
            gp4::call_regs_stdcall(0x00546636, c, font);
            c.esi = 0xb40u;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);

            c.ecx = ScrollListRowCount(g_anScrollList_QualiQuicklaps);
            g_nResults_NumRows = c.ecx;
            c.esi = 0x00831a69u;
            g_nResults_RowIndex = 0;
            do {
                gp4::Regs saved = c;

                c.eax = g_nResults_RowIndex + 8u;
                const uint32_t position[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, position);
                c.edi = 0x00823100u;
                c.eax = g_nResults_RowIndex + 1u;
                gp4::call_regs(0x00546740, c);
                c.esi = 0x00823100u;
                gp4::call_regs(0x005461e9, c);
                const uint32_t nameColumn[1] = {0x16u};
                gp4::call_regs_stdcall(0x005462cb, c, nameColumn);

                const uint32_t flagsAfterName = c.eflags;
                c = saved;
                c.eflags = flagsAfterName;

                c.ecx = static_cast<uint32_t>(
                    *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.esi))) & 0x3fu;
                g_nResults_CurDriverIdx = c.ecx;
                c.ecx += 0xb8fu;
                c.esi = c.ecx;
                gp4::call_regs(0x00545efe, c);
                const uint32_t timeColumn[1] = {0x37u};
                gp4::call_regs_stdcall(0x005462cb, c, timeColumn);

                c.ecx = (g_nResults_CurDriverIdx - 1u) << 2;
                c.eax = GP4_GLOBAL(uint32_t, 0x007c3184u + c.ecx);
                g_bResults_ShowGapToLeader = 0;
                gp4::call_regs(0x00544ea8, c);
                const uint32_t gapColumn[1] = {0x46u};
                gp4::call_regs_stdcall(0x005462cb, c, gapColumn);
                if (g_nResults_RowIndex != 0u) {
                    c.eax = GP4_GLOBAL(uint32_t, 0x007c3184u + c.ecx);
                    c.eax -= g_nResults_QuicklapsLeaderTimeMs;
                    g_bResults_ShowGapToLeader = 0xff;
                }
                gp4::call_regs(0x00544ea8, c);

                const uint32_t flagsAfterGap = c.eflags;
                c = saved;
                c.eflags = flagsAfterGap;

                g_nResults_RowIndex = g_nResults_RowIndex + 1u;
                c.esi += 1u;
                c.ecx -= 1u;
            } while (c.ecx != 0u);

            c.ecx = g_nResults_NumRows;
            c.ecx += 0x0au;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    r->eflags = c.eflags;
}
GP4_IMPL(0x00544bc6, ResultPrint_QuicklapsResult, "regs() -> (); globals=layout=texttable_00835846; gfields={0x008222cc:u32{=16,32,48}, 0x00831a69*22:u8{=1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,0x41}, 0x007c3184*22:u32{=0,1000,60000,3600000}, 0x00831b5c:u32{=0,1000,60000,3600000}}; model=0x52e1bc+0x53c8c8+0x54acd3+0x54ad3c+0x54faff+0x54fb87+0x544911+0x544993+0x544ea8+0x545afa+0x545b4e+0x545efe+0x5461e9+0x546293+0x5462cb+0x546636")
