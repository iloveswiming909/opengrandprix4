#include <gp4/gp4.h>

#define DAT_00abc064 GP4_GLOBAL(uint8_t, 0x00abc064)
#define g_dwGP2001Menu_IsActive GP4_GLOBAL(uint32_t, 0x00abc07c)

// FUNCTION: GP4 0x00500060
int __cdecl GP2001Menu_ShowAccelTimePositionsScreen() {
    gp4::Regs r = {};
    r.eax = g_dwGP2001Menu_IsActive;
    if (r.eax != 0) {
        const uint32_t args[2] = {0x39, 0};
        gp4::call_regs_cdecl(0x005b4ac0, r, args);
        DAT_00abc064 = 1;
    }
    return static_cast<int>(r.eax);
}
GP4_IMPL(0x00500060, GP2001Menu_ShowAccelTimePositionsScreen, "cdecl() -> i32; gfields={0x00abc07c:u32{=0,1,2}}")
