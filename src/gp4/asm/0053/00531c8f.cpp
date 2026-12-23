#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nHotLapMenu_SelectedRow GP4_GLOBAL(uint32_t, 0x00827d6d)
#define g_nMenuMouse_CapturedItemNo GP4_GLOBAL(uint32_t, 0x0082fd88)
#define g_nGuiList_ClickedRowIndex GP4_GLOBAL(uint32_t, 0x00abc088)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00531c8f
void __cdecl HotLapMenu_LapRowItem_Handler(gp4::Regs* r) {
    const uint32_t message = r->edx;
    if (message == 2) {
        const uint32_t row = g_nGuiList_ClickedRowIndex;
        gp4::Regs c = *r;
        c.eax = row;
        const uint32_t args[1] = {row};
        gp4::call_regs_stdcall(0x004ff500, c, args);
        r->eflags = gp4::flags::merge(r->eflags, c.eflags);
        r->eax = row;
        g_nHotLapMenu_SelectedRow = row;
    } else if (message == 5 || message == 6) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(message, message));
        g_nMenuMouse_CapturedItemNo = 0;
    } else {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(message, 6));
    }
    r->edx = 0;
}
GP4_IMPL(0x00531c8f, HotLapMenu_LapRowItem_Handler, "regs(edx:u32{2,5,6}) -> (eax, edx, cf, pf, af, zf, sf, of)")
