#include <gp4/gp4.h>

#define g_nResults_NumRows GP4_GLOBAL(int32_t, 0x00831a61)
#define g_abResults_EntryOrder_22 GP4_ARRAY(uint8_t, 0x00831a69)
#define DAT_0083595e GP4_ARRAY(const char*, 0x0083595e)
#define DAT_00835df2 GP4_GLOBAL(const char*, 0x00835df2)
#define DAT_00a4a214 GP4_GLOBAL(uint16_t, 0x00a4a214)
#define DAT_0066a658 GP4_GLOBAL(const char*, 0x0066a658)
#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define g_anTiming_QualiBestLapCopy GP4_ARRAY(int32_t, 0x007c3184)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_dwBridgeVar_894 GP4_GLOBAL(uint32_t, 0x00a69894)

// Formats a time (milliseconds) into the shared number buffer and copies the text to `text`.
static __forceinline void FormatTime(int32_t time, char* text) {
    g_dwBridgeVar_878 = 0x0052ad57;
    g_dwBridgeVar_880 = 0x00823100;
    g_dwBridgeVar_884 = time;
    g_dwBridgeVar_894 = 0;
    gp4::cdecl_<0x0053d2f5, void>();
    gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, text, 0x100, 0);
}

// Fills the qualifying / quicklaps results table: one row per entry with its position and team text, the driver
// name, the best lap time and, after the first row, the gap to the first row's time.
// FUNCTION: GP4 0x004ff220
void __cdecl FUN_004ff220() {
    char timeText[0x40] = "";  // the original copies the empty string at 0x00a4a214
    int32_t firstTime = 0;
    gp4::cdecl_<0x005b4650, void>(0x8c5);
    for (int32_t i = 0; i < g_nResults_NumRows; i++) {
        char rowText[0x100];
        gp4::cdecl_<0x005db088, int>(rowText, "%d%s", i + 1, DAT_0083595e[i]);
        gp4::cdecl_<0x005b4620, void>(0x8c5, i, 0, rowText);
        int32_t car = (g_abResults_EntryOrder_22[i] & 0x3f) - 1;
        if (car >= 0) {
            gp4::cdecl_<0x005b4620, void>(0x8c5, i, 1, DAT_0066a658 + car * 0x18);
        }
        int32_t time = g_anTiming_QualiBestLapCopy[car];
        if (quickLapsMode != 0 && time == 0x20000000) {
            const char* src = DAT_00835df2;
            char* dst = timeText;
            char c;
            do {
                c = *src++;
                *dst++ = c;
            } while (c != 0);
        } else {
            FormatTime(time, timeText);
        }
        gp4::cdecl_<0x005b4620, void>(0x8c5, i, 2, timeText);
        if (i < 1) {  // MSVC 19.44 folds `i == 0` to false here
            firstTime = time;
        } else {
            FormatTime(time - firstTime, timeText);
            gp4::cdecl_<0x005b4620, void>(0x8c5, i, 3, timeText);
        }
    }
}
GP4_IMPL(0x004ff220, FUN_004ff220, "cdecl() -> void; globals=fuzz:i32; gfields={0x00a4a214:u16{=0}, 0x0066a0c8:u32{=0x73256425}, 0x0066a658:u32{=0x007c2b3c}, 0x00831a61:i32{=0,1,2,3,0xffffffff}, 0x00831a69*22:u8{=0,1,2,0x41,0x16}, 0x0083595e*22/4:u32{=0x00642988,0x00661900}, 0x00835df2:u32{=0x00642988,0x00661900}, 0x007c2e75:u8{=0,1}, 0x007c3180*24/4:u32{=0x20000000,0x12345,0x20000,0x1d4c0}, 0x00b2dd0c:u32{=0}, 0x0083593a:u32{=0x00642988}, 0x0083593e:u32{=0x00661900}, 0x00835942:u32{=0x00642998}}; seed=3")
