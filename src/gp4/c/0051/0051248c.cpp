#include <gp4/gp4.h>
#include <gp4/flags.h>

static __declspec(noinline) void RunMainMenu(gp4::Regs* r)
{
    gp4::call_regs(0x00512311, *r);  // GameFlow_RunMainMenuLoop
}

// Runs the race of a network session; then the link menu again while the session goes on, else the main menu. The original
// jumps to both.
// FUNCTION: GP4 0x0051248c
void __cdecl FUN_0051248c(gp4::Regs* r)
{
    enum { kStageRace = 6, kStateRunning = 2 };
    GP4_GLOBAL(uint8_t, 0x007c2eae) = 0;            // g_bSession_StartedFlag
    GP4_GLOBAL(uint16_t, 0x007c2e70) = 0;           // g_wGameFlow_ResumeStageFromSave
    GP4_GLOBAL(uint16_t, 0x0088f633) = kStageRace;  // g_wGameFlow_StageId
    gp4::call_regs(0x00512064, *r);                 // GameFlow_RunNetworkSessionRace
    const uint8_t state = GP4_GLOBAL(uint8_t, 0x007ab020);  // g_bNet_SessionState
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(state, kStateRunning));
    if (state == kStateRunning) {
        gp4::call_regs(0x0051245c, *r);
    } else {
        RunMainMenu(r);
    }
}
GP4_IMPL(0x0051248c, FUN_0051248c, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x512064+0x51245c+0x512311")
