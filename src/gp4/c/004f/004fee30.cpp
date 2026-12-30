#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwGP2001Menu_IsActive GP4_GLOBAL(int32_t, 0x00abc07c)
#define g_wRace_CurrentLap GP4_GLOBAL(uint16_t, 0x007c2e9c)
#define g_wRace_TotalLaps GP4_GLOBAL(uint16_t, 0x007c2e96)
#define g_abRace_ResultOrder_22 GP4_ARRAY(uint8_t, 0x007c31dc)
#define g_anRace_TimeAtLine GP4_ARRAY(int32_t, 0x007c3208)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)
#define DAT_0083595e GP4_ARRAY(uint32_t, 0x0083595e)
#define DAT_008361ee GP4_GLOBAL(const char*, 0x008361ee)
#define DAT_008361f2 GP4_GLOBAL(const char*, 0x008361f2)
#define DAT_008361f6 GP4_GLOBAL(const char*, 0x008361f6)
#define DAT_008361fa GP4_GLOBAL(const char*, 0x008361fa)
#define DAT_008361fe GP4_GLOBAL(const char*, 0x008361fe)
#define DAT_00836202 GP4_GLOBAL(const char*, 0x00836202)
#define DAT_0066a658 GP4_GLOBAL(char*, 0x0066a658)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_dwBridgeVar_894 GP4_GLOBAL(uint32_t, 0x00a69894)

// The buffers in the original's stack order: 0x004fdd40 may copy up to 0x100 characters into lapText, and the
// excess lands in the two buffers after it.
struct TextFrame {
    char lapText[0x40];     // +0x00
    char emptyText[0x40];   // +0x40
    char text[0x100];       // +0x80
};

// Fills the accelerated-time race positions screen: the "(Lap n of m)" style title, then ten rows of the
// result list with position, driver name and finishing time (the leader's in full, the others as gaps
// formatted through the register bridge). The final flags come from the tail-called 0x00500080.
// FUNCTION: GP4 0x004fee30
void __cdecl MenuBridge_FillAccelTimeRacePositions(gp4::Regs* r) {
    int32_t leaderTime = 0;
    int32_t menuActive = g_dwGP2001Menu_IsActive;
    if (menuActive == 0) {
        r->eax = 0;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32((uint32_t)menuActive, 0));
        return;
    }

    TextFrame frame;
    char* lapText = frame.lapText;
    char* text = frame.text;
    const char* prefix;
    const char* suffix;
    int32_t lap = (uint8_t)g_wRace_CurrentLap;
    if (lap != 0) {
        prefix = DAT_008361f2;
        int32_t total = (uint16_t)g_wRace_TotalLaps;
        if (lap <= total) total = lap;
        gp4::cdecl_<0x005db088, int>(lapText, GP4_ARRAY(const char, 0x00642998), total);
        if (g_wRace_CurrentLap > 1) {
            suffix = DAT_008361fe;
        } else {
            suffix = DAT_00836202;
        }
    } else {
        const char* src = DAT_008361f6;
        prefix = DAT_008361ee;
        char* dst = lapText;
        char c;
        do {
            c = *src;
            *dst = c;
            src++;
            dst++;
        } while (c != '\0');
        frame.emptyText[0] = '\0';
        suffix = frame.emptyText;
    }
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066a0d0), prefix, lapText, suffix,
                                 DAT_008361fa, (int32_t)(uint16_t)g_wRace_TotalLaps);
    gp4::cdecl_<0x005b4b50, void>(0x275, text);
    gp4::cdecl_<0x005b4da0, void>(0x829, 1);
    gp4::cdecl_<0x005b4da0, void>(0x15c9, 0);
    gp4::cdecl_<0x005b4650, void>(0x8c4);

    for (int32_t i = 0; i < 10; i++) {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066a0c8), i + 1, DAT_0083595e[i]);
        gp4::cdecl_<0x005b4620, void>(0x8c4, i, 0, text);
        int32_t car = ((int32_t)g_abRace_ResultOrder_22[i] & 0x3f) - 1;
        if (car < 0x16) {
            int32_t time = g_anRace_TimeAtLine[car];
            if (time != (int32_t)0x80000000) {
                gp4::cdecl_<0x005b4620, void>(0x8c4, i, 1, DAT_0066a658 + car * 0x18);
                lapText[0] = '\0';
                bool hasText = false;
                if (i < 1) {    // not `i == 0`: MSVC 19.44 folds that test to false here and drops the leader branch
                    leaderTime = time;
                    if (time != 0x3e7fc18) {
                        g_dwBridgeVar_878 = 0x0052ad37;
                        g_dwBridgeVar_884 = (uint32_t)time;
                        hasText = true;
                    }
                } else if (time != 0x3e7fc18 && time != 0 && time - leaderTime > 0) {
                    g_szMenuDraw_NumberTextBuf[0] = '+';
                    g_dwBridgeVar_878 = 0x0052ad57;
                    g_dwBridgeVar_880 = 0x00823101;
                    g_dwBridgeVar_884 = (uint32_t)(time - leaderTime);
                    g_dwBridgeVar_894 = 0;
                    hasText = true;
                }
                if (hasText) {
                    gp4::cdecl_<0x0053d2f5, void>();
                    gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, lapText, 0x100, 0);
                    gp4::cdecl_<0x005b4620, void>(0x8c4, i, 2, lapText);
                }
            }
        }
    }
    gp4::call_regs(0x00500080, *r);
}
GP4_IMPL(0x004fee30, MenuBridge_FillAccelTimeRacePositions, "regs() -> (eax, cf, pf, af, zf, sf, of); gfields={0x00abc07c:u32{=0,1,1,1}, 0x007c2e9c:u16{=0,1,2,5,0x100,0x101}, 0x007c2e96:u16{=0,1,3,70}, 0x007c31dc*10/1:u8{=1,2,3,0x16,0x17,0x41}, 0x007c3204*23/4:i32{=0x80000000,0x3e7fc18,0,1000,2000,90000}, 0x0083595e*10/4:u32{=0x00642998,0x0066a0c8}, 0x008361ee:ptr[0x10]:{0*8/1:u8[0x20..0x7e], 0x8:u8{=0}}, 0x008361f2:ptr[0x10]:{0*8/1:u8[0x20..0x7e], 0x8:u8{=0}}, 0x008361f6:ptr[0x10]:{0*8/1:u8[0x20..0x7e], 0x8:u8{=0}}, 0x008361fa:ptr[0x10]:{0*8/1:u8[0x20..0x7e], 0x8:u8{=0}}, 0x008361fe:ptr[0x10]:{0*8/1:u8[0x20..0x7e], 0x8:u8{=0}}, 0x00836202:ptr[0x10]:{0*8/1:u8[0x20..0x7e], 0x8:u8{=0}}, 0x0066a658:ptr[0x400]+0x40:{0x14*39/0x18:u32{=0}}, 0x0083593a:u32{=0x00642988}, 0x0083593e:u32{=0x00661900}, 0x00835942:u32{=0x00642998}, 0x00b2dd0c:u32{=0}}")
