#include <gp4/gp4.h>

#define DAT_00a5b458 GP4_GLOBAL(uint32_t, 0x00a5b458)
#define DAT_00a5b45c GP4_GLOBAL(uint32_t, 0x00a5b45c)
#define DAT_00b1bfa8 GP4_GLOBAL(void*, 0x00b1bfa8)
#define DAT_00b1c7f0 GP4_GLOBAL(void*, 0x00b1c7f0)

// Opens the selected printer and shows its properties dialog; returns 0.
// FUNCTION: GP4 0x00508370
int __cdecl FUN_00508370() {
    const int name = gp4::cdecl_<0x005448eb, int>();
    if (gp4::stdcall_<0x005a4996, int>(name, &DAT_00b1bfa8, 0) != 0) {
        gp4::cdecl_<0x0050a1a0, uint8_t>();
        gp4::stdcall_<0x005a49a2, int>(DAT_00b1c7f0, DAT_00b1bfa8);
        gp4::cdecl_<0x0050a230, void>();
        gp4::stdcall_<0x005a498a, int>(DAT_00b1bfa8);
        DAT_00a5b458 = 1;
        DAT_00a5b45c = 1;
    }
    return 0;
}
GP4_IMPL(0x00508370, FUN_00508370, "cdecl() -> i32; model=0x5448eb+0x5a4996+0x50a1a0+0x5a49a2+0x50a230+0x5a498a")
