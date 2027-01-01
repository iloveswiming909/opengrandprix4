#include <gp4/gp4.h>
#include <gp4/flags.h>

// Plays the loaded hot lap in a session of its own. Returns CF set when the 3D game could not be entered; the registers
// are kept (pushal/popal).
// FUNCTION: GP4 0x00512187
void __cdecl HotLapReview_PlayInSession_CF(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint8_t, 0x007c2eab) = 0;  // g_bSession_LeftViaPauseMenu
    gp4::call_regs(0x00512b26, regs);     // GameFlow_EnterRaceFromMenus_CF
    if (regs.eflags & gp4::flags::CF) {
        r->eflags = regs.eflags;
        return;
    }
    gp4::call_regs(0x005238b3, regs);  // Session_MainLoop
    gp4::call_regs(0x00512bee, regs);  // GameFlow_LeaveRaceToMenus
    r->eflags = regs.eflags & ~gp4::flags::CF;
}
GP4_IMPL(0x00512187, HotLapReview_PlayInSession_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x512b26+0x5238b3+0x512bee")
