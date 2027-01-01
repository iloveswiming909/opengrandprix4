#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws the replay bar (buttons, time bar) while paused; keeps every register.
// FUNCTION: GP4 0x005235d8
void __cdecl FUN_005235d8(gp4::Regs* r)
{
    {
        gp4::Regs saved = *r;  // pushal/popal: the registers survive
        gp4::call_regs(0x00523473, saved);  // Replay_MarkUnavailableControlButtons
        GP4_GLOBAL(uint8_t, 0x00852da1) = 0xff;  // g_bReplay_PauseHeld
        GP4_GLOBAL(uint8_t, 0x00852da2) = 0x0;  // g_bReplayKey_F3_Flag
        gp4::call_regs(0x005178bc, saved);  // ReplayBar_DrawControlButtons
        gp4::call_regs(0x00517ab9, saved);  // ReplayBar_DrawTimeBarAndJumpMarks
        gp4::call_regs(0x00480fb0, saved);
        r->eflags = saved.eflags;
    }
}
GP4_IMPL(0x005235d8, FUN_005235d8, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+rows_00520584+rows_00520c08+scan_00520c08; model=0x5178bc+0x517ab9+0x480fb0")
