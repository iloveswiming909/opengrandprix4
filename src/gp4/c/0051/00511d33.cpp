#include <gp4/gp4.h>
#include <gp4/flags.h>

// After a session of the race weekend: ends the weekend, leaves it, or goes back to the weekend menu. Returns CF clear when
// the weekend goes on with the next session.
// FUNCTION: GP4 0x00511d33
void __cdecl GameFlow_AfterWeekendSession_CF(gp4::Regs* r)
{
    // Both ways out of here return with the flags of a comparison of equal values.
    const uint32_t equalFlags = gp4::flags::merge(r->eflags, gp4::flags::sub8(0u, 0u));
    if (GP4_GLOBAL(uint8_t, 0x007a93b6) == 0xff) {  // g_bSession_AbortToMainMenu
        r->eflags = equalFlags;
        gp4::call_regs(0x00511d75, *r);
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x007c2eae) == 0) {  // g_bSession_StartedFlag
        r->eflags = equalFlags;
        gp4::call_regs(0x005118b5, *r);          // the weekend menu
        return;
    }
    GP4_GLOBAL(uint8_t, 0x007c2ea4) = 0xe0;       // g_bWeekend_SessionsAllowedMask
    if (GP4_GLOBAL(uint8_t, 0x007c2eab) & 0x80) {  // g_bSession_LeftViaPauseMenu
        gp4::call_regs(0x00511d5c, *r);           // marks the event as left, then as below
        return;
    }
    GP4_GLOBAL(uint8_t, 0x007c2ea5) = 0;   // g_bWeekend_InWeekendMenu
    GP4_GLOBAL(uint16_t, 0x007c2e70) = 0;  // g_wGameFlow_ResumeStageFromSave
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(0u));
}
GP4_IMPL(0x00511d33, GameFlow_AfterWeekendSession_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5118b5; gfields={0x007a93b6:u8{=0,0,0,0xff}, 0x007c2eae:u8{=0,0xff,0xff}, 0x007c2eab:u8{=0,0x80,0x7f}}")
