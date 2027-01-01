#include <gp4/gp4.h>

enum { kCmdMainMenu = 0x1a, kCmdLeaveMenu = 0x19, kQuickRace = 0, kMainMenuLoop = 1, kQuickLaps = 2, kFinished = 0x80 };
#define g_bMenuDone GP4_GLOBAL(uint8_t, 0x0088f639)
#define g_wGameFlow_StageId GP4_GLOBAL(uint16_t, 0x0088f633)

static __declspec(noinline) uint32_t RunCommand(uint16_t command)
{
    gp4::Regs r = {};
    r.eax = command;
    gp4::call_regs(0x00531f9c, r);  // DispatchCommand_ByOpcodeTable
    return r.eax;
}

static void Run(uint32_t function)
{
    gp4::Regs r = {};
    gp4::call_regs(function, r);
}

// Starts the game up and runs its main menu. It never returns.
// FUNCTION: GP4 0x00512240
void __cdecl GameFlow_MainMenuLoop(gp4::Regs*)
{
    GP4_GLOBAL(uint32_t, 0x0088f5f4) = gp4::current_esp();  // nothing reads it
    Run(0x00512c27);  // Savegame_CalcBufferSizes
    Run(0x005274de);  // Core_InitTablesAtGameStart
    RunCommand(0x80);
    Run(0x00510d90);  // Startup_InitCpuViewAndSoundState
    RunCommand(0x7e);
    RunCommand(0x7c);
    Run(0x00510fcb);  // Rand_SeedFromQpcStamp
    RunCommand(0x88);
    for (;;) {
        uint32_t item = RunCommand(kCmdMainMenu);
        if (item >= 3) item = kQuickLaps;
        if (item == kMainMenuLoop) {
            Run(0x00512311);  // GameFlow_RunMainMenuLoop
            return;
        }
        if (item == kQuickRace) {
            if (g_bMenuDone == 0) RunCommand(kCmdLeaveMenu);
            GP4_GLOBAL(uint8_t, 0x007c2eae) = 0;   // g_bSession_StartedFlag
            GP4_GLOBAL(uint16_t, 0x007c2e70) = 0;  // g_wGameFlow_ResumeStageFromSave
            g_wGameFlow_StageId = 6;
            Run(0x00511d87);  // GameFlow_RunQuickRace
        } else {
            g_wGameFlow_StageId = 8;
            if (g_bMenuDone == 0) RunCommand(kCmdLeaveMenu);
            Run(0x00511ed9);  // GameFlow_RunQuicklapsMode
        }
        g_bMenuDone = kFinished;
    }
}
GP4_IMPL(0x00512240, GameFlow_MainMenuLoop, "regs() -> (); gfields={0x0088f639:u8{=0,0x80}}; model=0x512c27+0x5274de+0x531f9c+0x510d90+0x510fcb+0x512311+0x511d87+0x511ed9; stop=24")
