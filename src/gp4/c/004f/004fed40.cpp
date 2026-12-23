#include <gp4/gp4.h>

#define g_nResults_NumRows GP4_GLOBAL(int32_t, 0x00831a61)
#define g_abRace_ResultOrder_22 GP4_ARRAY(uint8_t, 0x007c31dc)
#define DAT_0083595e GP4_ARRAY(uint32_t, 0x0083595e)
#define DAT_0066a658 GP4_GLOBAL(char*, 0x0066a658)
#define DAT_0066a65c GP4_GLOBAL(char*, 0x0066a65c)
#define g_nMenuBridge_TargetControlId GP4_GLOBAL(uint32_t, 0x00aa357c)

// Fills up to `count` rows (limited to the number of result rows) of the list `context` from the race
// result order: column 0 "<position><suffix>", column 1 the driver's name, and for control 0x10dc column 2
// the team name (two drivers per team).
// FUNCTION: GP4 0x004fed40
void __stdcall FUN_004fed40(int32_t context, int32_t count) {
    char text[0x100];
    if (count >= g_nResults_NumRows) count = g_nResults_NumRows;
    gp4::cdecl_<0x005b4650, void>(context);
    if (count != 0) {
        for (int32_t i = 0; i < count; i++) {
            int32_t car = (g_abRace_ResultOrder_22[i] & 0x3f) - 1;
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066a0c8), i + 1, DAT_0083595e[i]);
            gp4::cdecl_<0x005b4620, void>(context, i, 0, text);
            gp4::cdecl_<0x005b4620, void>(context, i, 1, DAT_0066a658 + car * 0x18);
            if (g_nMenuBridge_TargetControlId == 0x10dc) {
                gp4::cdecl_<0x005b4620, void>(context, i, 2, DAT_0066a65c + (car / 2) * 0xd);
            }
        }
    }
}
GP4_IMPL(0x004fed40, FUN_004fed40, "stdcall(i32{=0,1,2,3}, i32[0..6]) -> void; gfields={0x00831a61:i32[0..6], 0x007c31dc*8/1:u8{=1,2,3,0x16,0x41}, 0x0083595e*8/4:u32{=0x0066a0c8,0x0066a0ec,0x0066a0f4}, 0x00aa357c:u32{=0,0x10dc}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}}")
