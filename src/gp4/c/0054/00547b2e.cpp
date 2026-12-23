#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectY2 GP4_GLOBAL(uint32_t, 0x00831a8f)

// Draws the 17 country column headings (texts 0xad1..0xae1, one every 0x18 pixels) and "Points" (0xbf),
// each twice one pixel apart. The pushal/popal frame restores every register, leaving only the flags of
// the last callee. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00547b2e
void __cdecl SeasonScreen_DrawColumnHeadings(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.eax = 0;
    gp4::call_regs(0x0054cb71, c);
    const uint16_t* rect = reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(c.esi));
    c.ebx = rect[2];
    c.eax = rect[3];
    c.ebp = rect[4];
    c.ecx = rect[5];
    g_nResultsDraw_RectX1 = c.ebx;
    g_nResultsDraw_RectY1 = c.eax;
    g_nResultsDraw_RectY2 = c.ecx;
    c.ebx -= c.ecx - c.eax;
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);
    c.ebx = g_nResultsDraw_RectX1;
    c.ecx = 0x11;
    do {
        const uint32_t x = c.ebx;
        const uint32_t count = c.ecx;
        c.esi = 0x11 - c.ecx + 0xad1;
        gp4::call_regs(0x0054d1ad, c);
        gp4::call_regs(0x0054d6f2, c);
        c.ebx -= c.eax;
        c.eax = g_nResultsDraw_RectY2 - c.eax;
        {
            const gp4::Regs saved = c;
            gp4::call_regs(0x0054cb7e, c);
            gp4::call_regs(0x0054d3b6, c);
            c = saved;
        }
        c.ebx++;
        gp4::call_regs(0x0054cb7e, c);
        gp4::call_regs(0x0054d3b6, c);
        c.ecx = count - 1;
        c.ebx = x + 0x18;
    } while (c.ecx != 0);
    c.eax = 0x1f1f;
    gp4::call_regs(0x0054cc96, c);
    c.ebx += 0x10;
    c.esi = 0xbf;
    gp4::call_regs(0x0054d1ad, c);
    gp4::call_regs(0x0054d6f2, c);
    c.ebx -= c.eax;
    c.eax = g_nResultsDraw_RectY2 - c.eax;
    {
        const gp4::Regs saved = c;
        gp4::call_regs(0x0054cb7e, c);
        gp4::call_regs(0x0054d3b6, c);
        c = saved;
    }
    c.ebx++;
    gp4::call_regs(0x0054cb7e, c);
    gp4::call_regs(0x0054d3b6, c);
    c.eax = 1;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00547b2e, SeasonScreen_DrawColumnHeadings, "regs(esi:ptr[0x10]:bytes, edx:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846+list_00549db9")
