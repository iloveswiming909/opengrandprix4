#include <gp4/gp4.h>

#define g_abMenuVarTbl_G_Vars81d1xx_CarSetup GP4_GLOBAL(uint32_t, 0x0066b540)
#define g_bCarSetupTrk_SetupType GP4_GLOBAL(uint8_t, 0x0081d1d4)
#define g_nCarSetup_OtherSetupType GP4_GLOBAL(uint8_t, 0x0081d1e0)
#define g_bCarSetup_ViewingOtherTrack GP4_GLOBAL(uint8_t, 0x0081d1e8)
#define g_bCarSetup_Gear7Ratio GP4_GLOBAL(uint8_t, 0x0081d228)

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abMenuVarTbl_G_Vars81d1xx_CarSetup, g_bCarSetupTrk_SetupType, g_bCarSetup_Gear7Ratio, g_bCarSetup_ViewingOtherTrack, g_nCarSetup_OtherSetupType.
// FUNCTION: GP4 0x00503460
void __cdecl FUN_00503460() {
    uint8_t saved = g_bCarSetupTrk_SetupType;
    int flag = g_bCarSetup_Gear7Ratio != 0;
    if (g_bCarSetup_ViewingOtherTrack != 0) {
        g_bCarSetupTrk_SetupType = g_nCarSetup_OtherSetupType;
    }
    uint32_t* entry = &g_abMenuVarTbl_G_Vars81d1xx_CarSetup;
    if (*entry != 0) {
        do {
            uint32_t* cur = entry;
            entry += 3;
            gp4::stdcall_<0x00503f70, int>(cur);
        } while (*entry != 0);
    }
    if (g_bCarSetup_ViewingOtherTrack != 0) {
        g_bCarSetupTrk_SetupType = saved;
    }
    gp4::cdecl_<0x005b4af0, int>(0x276, flag);
    gp4::cdecl_<0x005b4da0, int>(0x15a6, flag);
    gp4::cdecl_<0x005b4da0, int>(0x15a7, flag);
    gp4::cdecl_<0x005b4da0, int>(0x15a8, flag);
}
GP4_IMPL(0x00503460, FUN_00503460, "cdecl() -> void; globals=fuzz:i32")
