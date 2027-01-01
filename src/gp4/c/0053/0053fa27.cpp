#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSessionState = 0x007ab020;  // g_bNet_SessionState
enum { kStateOpen = 1, kStateStarting = 2, kStart = 8 };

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

static __declspec(noinline) void UpdateJoinAllowed(gp4::Regs* r)
{
    gp4::call_regs(0x00541c1f, *r);  // Net_Host_UpdateJoinAllowed
}

// Opens another menu and tells the players about it.
static void RunMenuCommand(gp4::Regs* r, uint32_t activity, uint32_t opcode)
{
    SetActivity(r, activity);
    r->eax = opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// The registers are kept (pushal/popal).
static __declspec(noinline) void NotifyScene(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x005030d0, saved);
    r->eflags = saved.eflags;
}

static __declspec(noinline) void RunItem(gp4::Regs* r, uint32_t item)
{
    switch (item) {
    case 0: RunMenuCommand(r, 0x889, 0xa); break;  // drivers
    case 1: RunMenuCommand(r, 0x888, 0x59); break;  // track
    case 2: RunMenuCommand(r, 0x887, 0x58); break;  // race type
    case 3: RunMenuCommand(r, 0x88a, 0x5a); break;  // difficulty
    case 4:
        SetActivity(r, 0x894);
        gp4::call_regs(0x0053feae, *r);  // ChatMenu_Run
        break;
    case 5:
        gp4::call_regs(0x0053fecf, *r);  // NetOptionsMenu_Run
        break;
    case 6:
        SetActivity(r, 0x893);
        gp4::call_regs(0x00540014, *r);  // Net_LeaveSessionConfirm_RetEAX
        break;
    default:
        SetActivity(r, 0x893);
        gp4::call_regs(0x005400c4, *r);  // Net_CloseSessionConfirm_RetEAX
        break;
    }
}

static void StartRace(gp4::Regs* r)
{
    gp4::call_regs(0x0054036e, *r);  // Net_Host_BroadcastSessionState
    GP4_GLOBAL(uint8_t, kSessionState) = kStateStarting;
    UpdateJoinAllowed(r);
    gp4::call_regs(0x00541730, *r);  // Net_CopyPlayerSpeedRankToCars
    gp4::call_regs(0x0053fb83, *r);  // Net_StartSync_WaitAllPlayersState2
}

// Menu of an open network session. Returns 1 in eax when the race starts, 0 when the session has ended.
// FUNCTION: GP4 0x0053fa27
void __cdecl LinkMenu_RunUntilRaceStart_RetEAX(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kSessionState) = kStateOpen;
    UpdateJoinAllowed(r);
    while (IsSessionRunning(r)) {
        r->eax = 0x305;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x00540131, *r);  // LinkMenu_RefreshState
        SetActivity(r, 0x886);
        NotifyScene(r);
        r->esi = 0x0084869c;             // g_abLinkMenu_MenuDef
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (!IsSessionRunning(r)) {
            break;
        }
        if (r->eax >= kStart) {
            StartRace(r);
            r->eax = 1;
            return;
        }
        RunItem(r, r->eax);
    }
    gp4::call_regs(0x0053f6d6, *r);  // Net_EndSession
    r->eax = 0;
}
GP4_IMPL(0x0053fa27, LinkMenu_RunUntilRaceStart_RetEAX, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+blocks_0054045b; model=0x540131+0x540269+0x5030d0+0x53c8af+0x5331ce+0x5331fb+0x532354+0x533201+0x53fecf+0x53feae+0x540014+0x5400c4+0x54036e+0x53fb83+0x53f6d6; gfields={0x007ab020:u8{=0,1,2}, 0x00830001:u8{=0,0xff}}")
