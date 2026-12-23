#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws the race position list: 22 rows of 16 pixels in race order (ordinal, driver name at x + 0x45,
// time at x + 0x16f). The leader shows the total time, the others "+gap" or "-n Lap(s)". esi points
// at a record whose words +4/+6/+8/+10 are the rectangle. pushal/popal routine: registers are restored
// and the flags are those of the final row-count compare (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00548f99
void __cdecl RacePosScreen_DrawPositionList(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.ebx = GP4_FIELD(uint16_t, record, 4);
    c.eax = GP4_FIELD(uint16_t, record, 6);
    c.ebp = GP4_FIELD(uint16_t, record, 8);
    c.ecx = GP4_FIELD(uint16_t, record, 10);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b3d, c);

#define g_nMenuDraw_RecordTextX GP4_GLOBAL(uint32_t, 0x00822288)
#define g_nMenuDraw_RecordTextY GP4_GLOBAL(uint32_t, 0x0082228c)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nRacePos_LeaderTimeMs GP4_GLOBAL(int32_t, 0x0081749c)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(uint8_t, 0x00823100)

    g_nMenuDraw_RecordTextX = c.ebx;
    g_nMenuDraw_RecordTextY = c.eax;
    g_nResults_RowIndex = 0;

    do {
        c.ebx = g_nMenuDraw_RecordTextX;
        c.eax = g_nMenuDraw_RecordTextY;
        gp4::call_regs(0x0054cb7e, c);

        c.eax = g_nResults_RowIndex;
        c.eax = (c.eax & 0xffffff00u) | GP4_ARRAY(uint8_t, 0x007c31dc)[c.eax];
        c.eax = (c.eax & 0x3fu) - 1u;
        if (c.eax < 0x16u) {
            g_nResults_CurDriverIdx = c.eax;
            const uint32_t time = GP4_ARRAY(uint32_t, 0x007c3208)[c.eax];
            c.eax = time;
            if (time != 0x80000000u && static_cast<int32_t>(time) > -1000) {
                c.edi = 0x00823100u;
                c.eax = g_nResults_RowIndex + 1u;
                gp4::call_regs(0x0054dac1, c);
                gp4::call_regs(0x0054d763, c);
                gp4::call_regs(0x0054d798, c);
                c.esi = 0x00823100u;
                gp4::call_regs(0x0054d211, c);

                c.ebx = g_nMenuDraw_RecordTextX + 0x45u;
                c.eax = g_nMenuDraw_RecordTextY;
                gp4::call_regs(0x0054cb7e, c);
                c.esi = g_nResults_CurDriverIdx + 0xb90u;
                gp4::call_regs(0x0054d1a2, c);

                c.eax = time;
                bool draw = false;
                if (g_nResults_RowIndex == 0) {
                    g_nRacePos_LeaderTimeMs = static_cast<int32_t>(time);
                    if (time <= 0x03e7fc18u) {
                        gp4::call_regs(0x0052ad37, c);
                        draw = true;
                    }
                } else if (time != 0) {
                    if (static_cast<int32_t>(time) < 0) {
                        c.eax = 0u - time;
                        if (c.eax < 0x3e8u) {
                            c.edi = 0x00823100u;
                            g_szMenuDraw_NumberTextBuf[0] = 0x2d;
                            c.edi += 1u;
                            gp4::call_regs(0x0054dac1, c);
                            c.esi = 0x26eu;
                            if (c.eax == 1u) {
                                c.esi = 0x26fu;
                            }
                            gp4::call_regs(0x0054d798, c);
                            draw = true;
                        }
                    } else if (time < 0x03e7fc18u) {
                        const int32_t leader = g_nRacePos_LeaderTimeMs;
                        c.eax = time - static_cast<uint32_t>(leader);
                        if (static_cast<int32_t>(time) > leader) {
                            c.edi = 0x00823100u;
                            g_szMenuDraw_NumberTextBuf[0] = 0x2b;
                            c.edi += 1u;
                            c.ebp = 0;
                            gp4::call_regs(0x0052ad57, c);
                            draw = true;
                        }
                    }
                }
                if (draw) {
                    c.ebx = g_nMenuDraw_RecordTextX + 0x16fu;
                    c.esi = 0x00823100u;
                    gp4::call_regs(0x0054d708, c);
                    gp4::call_regs(0x0054d211, c);
                }
            }
        }
        g_nMenuDraw_RecordTextY += 0x10u;
        g_nResults_RowIndex += 1u;
        c.eax = g_nResults_RowIndex;
    } while (c.eax < 0x16u);

    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(c.eax, 0x16u));
}
GP4_IMPL(0x00548f99, RacePosScreen_DrawPositionList, "regs(esi:ptr[0x40]:bytes) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_all_00835846+textout_0054d211; gfields={0x007c31dc*24/1:u8{=0,1,2,3,0x16,0x17,0x41,0x42,0x56}, 0x007c3208*22/4:u32{=0x80000000,0xfffffc18,0xfffffc19,0xffffffff,0xfffffffe,0,1,1000,60000,3600000,0x3e7fc17,0x3e7fc18,0x3e7fc19}}")
