#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwMenu_CurrentMenuDefPtr GP4_GLOBAL(uint32_t, 0x0082fd34)

// Common header hook of the three weather menus: rechecks the items, locks them by the current menu's
// net lock mask, then blinks the buttons and ends the menu when all are ready. popal restores every
// register, so only the flags of 0x00541059 survive (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00541381
void __cdecl WeatherMenus_HeaderHook_UpdateLocks(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    gp4::call_regs(0x0053cb41, c);
    if (g_dwMenu_CurrentMenuDefPtr == 0x00851fc9u) {
        gp4::call_regs(0x0054156b, c);
        c.eax = c.ebx;
        c.esi = 0x00851fc9u;
        gp4::call_regs(0x0053e4db, c);
    } else if (g_dwMenu_CurrentMenuDefPtr == 0x0085158eu) {
        gp4::call_regs(0x005413e9, c);
    } else if (g_dwMenu_CurrentMenuDefPtr == 0x00851d97u) {
        gp4::call_regs(0x005415a2, c);
        c.eax = c.ebx;
        c.esi = 0x00851d97u;
        gp4::call_regs(0x0053e4db, c);
    } else {
        c.ebx = 0u;
    }
    gp4::call_regs(0x00540f61, c);
    gp4::call_regs(0x00541059, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00541381, WeatherMenus_HeaderHook_UpdateLocks, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); gfields={0x007ab1a4:u32{=0}, 0x0082fd34:u32{=0x007ab1a4,0x00851fc9,0x0085158e,0x00851d97}}")
