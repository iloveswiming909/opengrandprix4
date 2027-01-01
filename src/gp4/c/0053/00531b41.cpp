#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nHotLap_StoredLapCount GP4_GLOBAL(uint32_t, 0x007a9124)
#define g_nHotLap_Menu_LapCount GP4_GLOBAL(uint32_t, 0x00827d75)
#define g_nHotLapMenu_ScrollPos GP4_GLOBAL(uint32_t, 0x00827d71)
#define g_nHotLapMenu_SelectedRow GP4_GLOBAL(uint32_t, 0x00827d6d)
#define g_nHotLap_SelectedLapNumber GP4_GLOBAL(uint32_t, 0x007a93ac)
#define g_abHotLap_LapNumberList GP4_ARRAY(uint8_t, 0x007a92e0)

// FUNCTION: GP4 0x00531b41
// provisional (gp4-decomp by deoka31, attempt 2): "Save Hot Lap Replay" - no stored laps ->
// "No hot lap data to save." and EAX = 1. Otherwise the lap menu 0x84ae00 runs;
// OK -> the lap number of the chosen row goes to g_nHotLap_SelectedLapNumber.
void __cdecl HotLap_RunSaveLapChoiceMenu_RetEAX(gp4::Regs* r) {
    gp4::Regs c = *r;
    uint32_t count = g_nHotLap_StoredLapCount;
    g_nHotLap_Menu_LapCount = count;
    uint32_t or_val = count;
    uint32_t out;
    if (count == 0) {
        gp4::Regs cr = {};
        cr.esi = 0x00827d7d;
        gp4::call_regs(0x0053c8c8, cr);
        out = 1;
    } else {
        g_nHotLapMenu_ScrollPos = 0;
        g_nHotLapMenu_SelectedRow = 0;
        gp4::cdecl_<0x004ff3c0, void>();
        gp4::Regs cr = {};
        cr.esi = 0x0084ae00;
        gp4::call_regs(0x0053c8af, cr);
        uint32_t menu = cr.eax;
        or_val = menu;
        if (menu == 0) {
            uint32_t row = g_nHotLapMenu_SelectedRow;
            g_nHotLap_SelectedLapNumber = g_abHotLap_LapNumberList[row];
            out = 0;
        } else {
            out = menu;
        }
    }
    c.eax = out;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(or_val));
    *r = c;
}
GP4_IMPL(0x00531b41, HotLap_RunSaveLapChoiceMenu_RetEAX, "regs() -> (eax, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; gfields={0x007a9124:u32{=0,1}}; model=0x53c8af+0x53c8c8")
