#include <gp4/gp4.h>

#define g_bMenuBridge_PopupOpen GP4_GLOBAL(uint8_t, 0x00aa3570)
#define DAT_00abbf58 GP4_GLOBAL(int32_t, 0x00abbf58)
#define g_nMenuBridge_QueueWriteIdx GP4_GLOBAL(int32_t, 0x00abc068)
#define g_nMenuBridge_QueueReadIdx GP4_GLOBAL(int32_t, 0x00abc06c)

// Handles a window message code: records it in 0x00abbf58; the key/menu codes 0x104, 0x102, 0x103,
// 0xbe, 0x10d, 0x10b are consumed (returns 1); the codes 0x12f, 0xf4, 0x131, 0xf3, 0x14a, 0x14b, 0xf7,
// 0x14e go to 0x005b4a90 and set the flag byte 0x00aa3570; every other code clears 0x00abc068/6c
// and returns the low byte of the 0x005b4ac0 result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bMenuBridge_PopupOpen, g_nMenuBridge_QueueReadIdx, g_nMenuBridge_QueueWriteIdx.
// FUNCTION: GP4 0x004fff80
int __stdcall MenuBridge_ShowScreenOrPopup(int code) {
    DAT_00abbf58 = code;
    if (code == 0x104 || code == 0x102 || code == 0x103 || code == 0xbe || code == 0x10d || code == 0x10b) {
        return 1;
    }
    if (code == 0x12f || code == 0xf4 || code == 0x131 || code == 0xf3 || code == 0x14a || code == 0x14b ||
        code == 0xf7 || code == 0x14e) {
        gp4::cdecl_<0x005b4a90, void>(code);
        g_bMenuBridge_PopupOpen = 1;
        return 1;
    }
    g_nMenuBridge_QueueReadIdx = 0;
    g_nMenuBridge_QueueWriteIdx = 0;
    gp4::Regs r = {};
    r.eax = static_cast<uint32_t>(code);
    const uint32_t args[2] = {static_cast<uint32_t>(code), 0};
    gp4::call_regs_cdecl(0x005b4ac0, r, args);
    return static_cast<int>(r.eax & 0xff);
}
GP4_IMPL(0x004fff80, MenuBridge_ShowScreenOrPopup, "stdcall(i32{0x104,0x102,0x103,0xbe,0x10d,0x10b,0x12f,0xf4,0x131,0xf3,0x14a,0x14b,0xf7,0x14e,0,1,2,3}) -> i32")
