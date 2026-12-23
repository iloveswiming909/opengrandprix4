#include <gp4/gp4.h>

#define g_nHotLap_StoredLapCount GP4_GLOBAL(int32_t, 0x007a9124)
#define g_anHotLap_LapTimeList GP4_ARRAY(uint32_t, 0x007a9154)
#define g_abHotLap_CarLapsCompletedList GP4_ARRAY(uint8_t, 0x007a9343)
#define g_apText_PtrByTextId GP4_ARRAY(const char*, 0x00835846)
#define DAT_00836152 GP4_GLOBAL(const char*, 0x00836152)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_dwBridgeVar_894 GP4_GLOBAL(uint32_t, 0x00a69894)

// Fills the hot lap "save lap" choice menu: the stored lap count, the laps-completed heading and one row per
// stored lap (its lap number and formatted time).
// FUNCTION: GP4 0x004ff3c0
void __cdecl FUN_004ff3c0() {
    char text[0x100];
    char heading[0x100];
    gp4::cdecl_<0x005db088, int>(text, "%d %s", g_nHotLap_StoredLapCount,
                                 g_apText_PtrByTextId[0x244 + (g_nHotLap_StoredLapCount != 1)]);
    gp4::cdecl_<0x005b4b50, void>(0x27a, text);
    gp4::cdecl_<0x005db088, int>(heading, "%s %d", DAT_00836152, g_abHotLap_CarLapsCompletedList[0]);
    gp4::cdecl_<0x005b4b50, void>(0x27b, heading);
    gp4::cdecl_<0x005b4650, void>(0x15e1);
    if (g_nHotLap_StoredLapCount != 0) {
        for (int32_t i = 0; i < g_nHotLap_StoredLapCount; i++) {
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x00642998), g_abHotLap_CarLapsCompletedList[i]);
            gp4::cdecl_<0x005b4620, void>(0x15e1, i, 0, text);
            g_dwBridgeVar_878 = 0x0052ad57;
            g_dwBridgeVar_880 = 0x00823100;
            g_dwBridgeVar_884 = g_anHotLap_LapTimeList[i];
            g_dwBridgeVar_894 = 0;
            gp4::cdecl_<0x0053d2f5, void>();
            gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, text, 0x100, 0);
            gp4::cdecl_<0x005b4620, void>(0x15e1, i, 1, text);
        }
    }
}
GP4_IMPL(0x004ff3c0, FUN_004ff3c0, "cdecl() -> void; globals=fuzz:i32; gfields={0x007a9124:i32{=0,1,2,3,0xffffffff}, 0x007a9343*8:u8[0..99], 0x007a9154*8/4:u32[0..600000], 0x00836152:u32{=0x00642988,0x00661900}, 0x00836156:u32{=0x00642988,0x00661900}, 0x0083615a:u32{=0x00642998,0x00661900}, 0x00b2dd0c:u32{=0}, 0x0083593a:u32{=0x00642988}, 0x0083593e:u32{=0x00661900}, 0x00835942:u32{=0x00642998}}; seed=3")
