#include <gp4/gp4.h>

#define DAT_0066b540 GP4_GLOBAL(uint32_t, 0x0066b540)
#define DAT_0081d1d4 GP4_GLOBAL(uint8_t, 0x0081d1d4)
#define DAT_0081d1e0 GP4_GLOBAL(uint8_t, 0x0081d1e0)
#define DAT_0081d1e8 GP4_GLOBAL(uint8_t, 0x0081d1e8)
#define DAT_0081d228 GP4_GLOBAL(uint8_t, 0x0081d228)

// FUNCTION: GP4 0x00503460
void __cdecl FUN_00503460() {
    uint8_t saved = DAT_0081d1d4;
    int flag = DAT_0081d228 != 0;
    if (DAT_0081d1e8 != 0) {
        DAT_0081d1d4 = DAT_0081d1e0;
    }
    uint32_t* entry = &DAT_0066b540;
    if (*entry != 0) {
        do {
            uint32_t* cur = entry;
            entry += 3;
            gp4::stdcall_<0x00503f70, int>(cur);
        } while (*entry != 0);
    }
    if (DAT_0081d1e8 != 0) {
        DAT_0081d1d4 = saved;
    }
    gp4::cdecl_<0x005b4af0, int>(0x276, flag);
    gp4::cdecl_<0x005b4da0, int>(0x15a6, flag);
    gp4::cdecl_<0x005b4da0, int>(0x15a7, flag);
    gp4::cdecl_<0x005b4da0, int>(0x15a8, flag);
}
GP4_IMPL(0x00503460, FUN_00503460, "cdecl() -> void; globals=fuzz:i32")
