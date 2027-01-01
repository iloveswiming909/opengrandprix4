#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kChat = 0, kLeaveSession = 1, kRaceResults = 2, kBestLaps = 3, kRecords = 4, kGrid = 5, kLapChart = 6, kStart = 7 };

static __declspec(noinline) bool IsSessionRunning(gp4::Regs* r)
{
    gp4::call_regs(0x005419d7, *r);  // Net_IsSessionState1or2_ZF
    return (r->eflags & gp4::flags::ZF) != 0;
}

static __declspec(noinline) void SetActivity(gp4::Regs* r, uint32_t text)
{
    r->eax = text;
    gp4::call_regs(0x00540269, *r);  // Net_SetLocalActivity_EAXtextId
}

static __declspec(noinline) void RunItem(gp4::Regs* r, uint32_t item)
{
    switch (item) {
    case kChat:
        SetActivity(r, 0x894);
        gp4::call_regs(0x0053feae, *r);  // ChatMenu_Run
        break;
    case kLeaveSession:
        SetActivity(r, 0x893);
        gp4::call_regs(0x00540014, *r);  // Net_LeaveSessionConfirm_RetEAX
        break;
    case kRaceResults: gp4::call_regs(0x00546ae8, *r); break;  // ResultsScreen_RaceResults
    case kBestLaps: gp4::call_regs(0x00546eab, *r); break;  // ResultsScreen_DriverBestLaps
    case kRecords: gp4::call_regs(0x005471e2, *r); break;  // ResultsScreen_CircuitRecords
    case kGrid: gp4::call_regs(0x005476b2, *r); break;  // ResultsScreen_StartingGrid
    default:
        GP4_GLOBAL(uint8_t, 0x0081e4fe) = 0;
        gp4::call_regs(0x00548c57, *r);  // LapChartScreen_Run
        break;
    }
}

// Results menu of a network race. Returns 1 in eax when the next race starts, 0 when the session has ended; then stores
// the results in the lap records.
// FUNCTION: GP4 0x005410a7
void __cdecl ResultsMenu_Run_Op71(gp4::Regs* r)
{
    for (;;) {
        if (!IsSessionRunning(r)) {
            break;
        }
        r->eax = 0x306;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x00548e66, *r);  // Results_SetNumRowsForRace
        gp4::call_regs(0x00548e0b, *r);  // Session_StorePoleFromGridOrder
        gp4::call_regs(0x00548cec, *r);  // Results_CalcWinnerAndFastestLapSpeeds
        r->esi = 0x00848fd0;             // g_abNetResultsMenu_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (!IsSessionRunning(r)) {
            break;
        }
        if (r->eax >= kStart) {
            gp4::call_regs(0x0054036e, *r);  // Net_Host_BroadcastSessionState
            gp4::call_regs(0x0053fb83, *r);  // Net_StartSync_WaitAllPlayersState2
            r->eax = 1;
            goto storeResults;
        }
        RunItem(r, r->eax);
    }
    gp4::call_regs(0x0053f6d6, *r);  // Net_EndSession
    r->eax = 0;
    GP4_GLOBAL(uint8_t, 0x0081e4f8) = 0;  // g_bMenu_SelectedItemIndex
storeResults:
    gp4::Regs scratch = *r;            // the registers are kept (pushal/popal)
    gp4::call_regs(0x00548e0b, scratch);  // Session_StorePoleFromGridOrder
    gp4::call_regs(0x00548e2f, scratch);  // Session_StoreFastestRaceLapFromTiming
    gp4::call_regs(0x0054f8c2, scratch);  // Records_UpdateFromSessionResults
    r->eflags = scratch.eflags;
}
GP4_IMPL(0x005410a7, ResultsMenu_Run_Op71, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+drv_005117d3+tabs_0043ced2+trk_007ad894+order_00675958+time_0040ed93+circ_007c3ae8+neg22_00520023; model=0x53c8af+0x540269+0x540014+0x53feae+0x54036e+0x53fb83+0x53f6d6+0x546ae8+0x546eab+0x5471e2+0x5476b2+0x548c57; gfields={0x007ab020:u8{=0,1,1,2,2,2}}")
