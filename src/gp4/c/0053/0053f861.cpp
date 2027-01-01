#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSessionState = 0x007ab020;   // g_bNet_SessionState
static const uint32_t kRetries = 0x008305a7;        // g_bNet_JoinRetryCount
static const uint32_t kCountdown = 0x0083000c;      // g_nNet_PacketWaitCountdown
static const uint32_t kHostVersion = 0x008307a4;    // g_nNet_RemoteGameVersion
static const uint32_t kLocalPlayer = 0x00b1bb40;    // g_dwNet_LocalPlayerId
enum { kRequestSize = 0x23a, kOwnVersion = 0x66, kMaxTries = 6, kTicksPerTry = 16 };
enum Result { kLeft = 0, kMember = -1, kJoinAgain = 1 };

static __declspec(noinline) void OpenPopup(gp4::Regs* r, uint32_t window)
{
    r->esi = window;
    r->eax = (r->eax & 0xffffff00u) | 1;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
}

static __declspec(noinline) void ShowMessage(gp4::Regs* r, uint32_t message)
{
    r->esi = message;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
}

static __declspec(noinline) void ClosePopup(gp4::Regs* r)
{
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}

// Waits for the answer of the host to one request. Returns true when this machine has a slot; stopped is set when the
// player presses Esc.
static bool WaitForAnswer(gp4::Regs* r, bool* stopped)
{
    GP4_GLOBAL(uint32_t, kCountdown) = kTicksPerTry;
    do {
        gp4::call_regs(0x0052d76e, *r);  // Input_IsEscapeDown_ZF
        if (!(r->eflags & gp4::flags::ZF)) {
            *stopped = true;
            return false;
        }
        gp4::call_regs(0x00509b50, *r);  // Win_WaitWhileInactive_PumpMessages
        gp4::call_regs(0x0054032a, *r);  // Net_PollPerFrame
        r->eax = GP4_GLOBAL(uint32_t, kLocalPlayer);
        if (r->eax == 0) {
            gp4::Regs regs = *r;
            regs.esi = 0x0053f95c;  // "Computer has 0 ID"
            gp4::call_regs(0x0054e232, regs);  // DebugPrint_RemovedRetStub_ESI
        }
        gp4::call_regs(0x00541d06, *r);  // Net_FindPlayerSlotById_EAX_RetPtr
        if (r->eax != 0) return true;
    } while (GP4_GLOBAL(uint32_t, kCountdown) != 0);
    return false;
}

// Asks the host for a place, six times at most.
static bool RequestPlace(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kRetries) = 0;
    do {
        r->eax = (r->eax & 0xffffff00u) | 2;
        r->ebx = 0;
        r->edx = 0;
        gp4::call_regs(0x005403ca, *r);  // Net_SendMenuPacket_ALtype_EBXto_DLflag
        bool stopped = false;
        if (WaitForAnswer(r, &stopped)) return true;
        if (stopped) return false;
        GP4_GLOBAL(uint8_t, kRetries) += 1;
    } while (GP4_GLOBAL(uint8_t, kRetries) < kMaxTries);
    ClosePopup(r);
    ShowMessage(r, 0x008305d0);
    return false;
}

static Result Join(gp4::Regs* r)
{
    OpenPopup(r, 0x00830684);
    gp4::call_regs(0x00506f70, *r);  // DPlay_OpenJoinSessionAndPlayer
    const bool joined = r->eax != 0;
    ClosePopup(r);
    if (!joined) {
        ShowMessage(r, 0x008305d0);
        return kJoinAgain;
    }
    OpenPopup(r, 0x0083069c);
    GP4_GLOBAL(uint8_t, kSessionState) = 1;
    if (!RequestPlace(r)) {
        gp4::call_regs(0x0053f6d6, *r);  // Net_EndSession
        return kLeft;
    }
    ClosePopup(r);
    GP4_GLOBAL(uint8_t, 0x0082fffd) = 0xff;  // g_bNet_JoinedAsMember
    const uint32_t version = GP4_GLOBAL(uint32_t, kHostVersion);
    if (version == kOwnVersion) return kMember;
    r->eax = version >= 100 && version <= 300 ? version : 100;
    gp4::call_regs(0x00541974, *r);  // Net_ShowVersionMismatchBox_EAXother
    gp4::call_regs(0x00540035, *r);  // Net_LeaveSession_NotifyHost
    return kLeft;
}

static Result RunJoinMenu(gp4::Regs* r)
{
    for (;;) {
        r->edi = 0x00b1b8c8;  // g_abNet_SelectedSessionGuid
        for (int i = 0; i < 4; ++i)
            GP4_ARRAY(uint32_t, 0x00b1b8c8)[i] = 0;
        gp4::call_regs(0x00540be6, *r);  // JoinMenu_LockJoinIfNoSessionSelected
        r->eax = 0x307;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        // The original compares this and does nothing with it.
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kSessionState), 1));
        r->esi = 0x00848c6e;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (r->eax != 0) {
            GP4_GLOBAL(uint8_t, kSessionState) = 0;
            gp4::call_regs(0x00541dfe, *r);  // TrackVars_RestoreFromTemp
            gp4::call_regs(0x005ae990, *r);
            return kLeft;
        }
        const Result result = Join(r);
        if (result != kJoinAgain) return result;
    }
}

// The menu for joining a network session. Returns eax = -1 when this machine is a member of a session, else 0.
// FUNCTION: GP4 0x0053f861
void __cdecl Net_JoinSessionFromList_RetEAX(gp4::Regs* r)
{
    r->eax = kRequestSize;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) {
        r->eax = kLeft;
        return;
    }
    GP4_GLOBAL(uint32_t, 0x00830010) = r->eax;  // g_dwNet_JoinRequestBufPtr
    gp4::call_regs(0x005401a2, *r);  // Net_BuildJoinRequestBlock
    const Result result = RunJoinMenu(r);
    r->eax = kRequestSize;
    gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
    r->eax = result;
}
GP4_IMPL(0x0053f861, Net_JoinSessionFromList_RetEAX, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x538a77+0x538a24+0x5401a2+0x540be6+0x53c8af+0x54faff+0x506f70+0x54fb87+0x53c8c8+0x5403ca+0x52d76e+0x509b50+0x54032a+0x541d06+0x53f6d6+0x541974+0x540035+0x541dfe; gfields={0x007ab020:u8{=0,1}}")
