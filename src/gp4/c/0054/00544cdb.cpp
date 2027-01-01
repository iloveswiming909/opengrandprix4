#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_abRace_ResultOrder_22 GP4_ARRAY(uint8_t, 0x007c31dc)
#define g_anRace_TimeAtLine GP4_ARRAY(uint32_t, 0x007c3208)
#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_bResults_ShowSpeedNotTime GP4_GLOBAL(uint8_t, 0x008222ed)
#define g_szMenuDraw_NumberTextBuf 0x00823100u
#define g_nResults_NumRows GP4_GLOBAL(uint32_t, 0x00831a61)
#define g_dwPrint_FontNormal GP4_GLOBAL(uint32_t, 0x00b1bf24)
#define g_dwPrint_FontItalic GP4_GLOBAL(uint32_t, 0x00b1bf2c)

// Prints the race-results page (text 0x5eb), then the track title line and the completed laps in
// brackets. Per row of g_abRace_ResultOrder_22 (empty entries skipped): row 2n+8 ordinal, name,
// the value cell at 0x3c (time or gap, "n Lap(s)" for a negative time, a retirement reason, or
// "Didn't Finish"), and row 2n+9 in italics "team-engine". The page ends 2 * rows + 10 lines
// below the start (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00544cdb
void __cdecl ResultPrint_RaceResults(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0054acd3, c);
    if (c.eflags & gp4::CF) {
        const uint32_t orientation[1] = {1u};
        gp4::call_regs_stdcall(0x00544911, c, orientation);
        if (!(c.eflags & gp4::CF)) {
            const uint32_t font_normal[1] = {g_dwPrint_FontNormal};
            gp4::call_regs_stdcall(0x00546636, c, font_normal);
            c.esi = 0x5ebu;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);
            g_nResults_RowIndex = 0;
            do {
                c.eax = g_nResults_RowIndex * 2u + 8u;
                const uint32_t ordinal_position[2] = {0x13u, c.eax};
                gp4::call_regs_stdcall(0x00546293, c, ordinal_position);
                c.edi = g_szMenuDraw_NumberTextBuf;
                c.eax = g_nResults_RowIndex + 1u;
                gp4::call_regs(0x00546740, c);
                c.esi = g_szMenuDraw_NumberTextBuf;
                gp4::call_regs(0x005461e9, c);
                const uint32_t name_column[1] = {0x16u};
                gp4::call_regs_stdcall(0x005462cb, c, name_column);

                c.esi = g_nResults_RowIndex + 0x007c31dcu;
                c.eax = (c.eax & 0xffffff00u) | g_abRace_ResultOrder_22[g_nResults_RowIndex];
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax & 0x3fu));
                c.eax &= 0x3fu;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(c.eax, c.eflags));
                c.eax -= 1u;
                if (static_cast<int32_t>(c.eax) >= 0) {
                    g_nResults_CurDriverIdx = c.eax;
                    c.esi = c.eax + 0xb90u;
                    gp4::call_regs(0x00545efe, c);
                    const uint32_t value_column[1] = {0x3cu};
                    gp4::call_regs_stdcall(0x005462cb, c, value_column);
                    c.eax = g_anRace_TimeAtLine[g_nResults_CurDriverIdx];
                    const uint32_t time_at_line = c.eax;
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0x80000000u));
                    if (time_at_line == 0x80000000u ||
                        (static_cast<int32_t>(time_at_line) < 0 &&
                         static_cast<int32_t>(time_at_line) <= -1000)) {
                        // Retirement reason by laps down, capped at 9 (text 0x609 + count);
                        // 0x80000000 itself is text 0x27b, "Didn't Finish".
                        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0x80000000u));
                        if (time_at_line == 0x80000000u) {
                            c.esi = 0x27bu;
                        } else {
                            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::neg32(c.eax));
                            c.eax = 0u - c.eax;
                            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 1000u));
                            c.eax -= 1000u;
                            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 9u));
                            if (c.eax > 9u) {
                                c.eax = 9u;
                            }
                            c.eax += 0x609u;
                            c.esi = c.eax;
                        }
                        gp4::call_regs(0x00546173, c);
                    } else if (static_cast<int32_t>(time_at_line) < 0) {
                        // Laps down: the negative count itself, then "Lap"/"Laps" (0xc3/0xc4).
                        c.edi = g_szMenuDraw_NumberTextBuf;
                        c.ebx = (c.ebx & 0xffff00ffu) | 0xa000u;
                        gp4::call_regs(0x0054642c, c);
                        gp4::call_regs(0x0054da9d, c);
                        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xffffffffu));
                        c.esi = (c.eax == 0xffffffffu) ? 0xc3u : 0xc4u;
                        gp4::call_regs(0x0054d798, c);
                        c.esi = g_szMenuDraw_NumberTextBuf;
                        gp4::call_regs(0x005461e9, c);
                    } else {
                        c.ebx = g_bResults_ShowSpeedNotTime;
                        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.ebx, 2u));
                        if (c.ebx >= 2u) {
                            c.ebx = 1u;
                        }
                        if (c.ebx == 0u) {
                            gp4::call_regs(0x00544ea8, c);
                        } else {
                            gp4::call_regs(0x00544ef9, c);
                        }
                    }
                    c.eax = g_nResults_RowIndex * 2u + 9u;
                    const uint32_t team_position[2] = {0x16u, c.eax};
                    gp4::call_regs_stdcall(0x00546293, c, team_position);
                    const uint32_t font_italic[1] = {g_dwPrint_FontItalic};
                    gp4::call_regs_stdcall(0x00546636, c, font_italic);
                    c.eax = g_nResults_CurDriverIdx;
                    c.edi = g_szMenuDraw_NumberTextBuf;
                    gp4::call_regs(0x00545ed0, c);
                    c.esi = g_szMenuDraw_NumberTextBuf;
                    gp4::call_regs(0x00545f09, c);
                    const uint32_t font_after[1] = {g_dwPrint_FontNormal};
                    gp4::call_regs_stdcall(0x00546636, c, font_after);
                }
                g_nResults_RowIndex += 1u;
                c.eax = g_nResults_RowIndex;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, g_nResults_NumRows));
            } while (c.eax < g_nResults_NumRows);
            c.ecx = g_nResults_NumRows * 2u + 10u;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    *r = c;
}
GP4_IMPL(0x00544cdb, ResultPrint_RaceResults, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+script_0054d798+drv22_0052d402; model=0x54acd3+0x54ad3c+0x544911+0x544993+0x546293+0x546636+0x545efe+0x545afa+0x545b4e+0x5461e9+0x5462cb+0x546173+0x545f09+0x544ea8+0x544ef9; gfields={0x00831a61:u32{=1,2,3}, 0x007c31dc*4/1:u8{=0,1,2,5,22,0x41}, 0x007c3208*22/4:u32{=1000,60000,3600000,0xffffffff,0xfffffc19,0xfffffc18,0xfffff830,0xfffffc17,0x80000000}, 0x008222ed:u8{=0,1,2,255}, 0x007ab53c:u8{=0,1}, 0x00b1bf24:u32, 0x00b1bf2c:u32}")
