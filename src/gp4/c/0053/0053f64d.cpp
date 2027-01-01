#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kHasControl = 0x007ab1a0;    // g_bNetLink_ThisMachineHasControl
static const uint32_t kSessionState = 0x007ab020;  // g_bNet_SessionState
enum { kStateEnding = 4 };

// Opens DirectPlay; ebx, ecx and edx are kept.
static __declspec(noinline) bool OpenDirectPlay(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x00506d10, saved);
    r->eax = saved.eax;
    r->esi = saved.esi;
    r->edi = saved.edi;
    r->ebp = saved.ebp;
    r->eflags = saved.eflags;
    return r->eax != 0;
}

static __declspec(noinline) void CreateSession(gp4::Regs* r)
{
    gp4::call_regs(0x0053f7df, *r);  // Net_CreateSessionAsHost_RetEAX
}

static __declspec(noinline) void JoinSession(gp4::Regs* r)
{
    gp4::call_regs(0x0053f861, *r);  // Net_JoinSessionFromList_RetEAX
}

// Creates or joins a session, as the player chose, and ends it again when that did not work.
static void OpenSession(gp4::Regs* r)
{
    // 0xff becomes 0, the host; anything else is a machine that joins.
    const uint32_t role = (GP4_GLOBAL(uint8_t, kHasControl) + 1u) & 0xffu;
    r->eax = (r->eax & 0xffffff00u) | role;
    GP4_GLOBAL(uint8_t, 0x007aafdb) = static_cast<uint8_t>(role);  // g_bNetLink_LocalMachineRole_0Host_1Join
    GP4_GLOBAL(uint8_t, 0x007c2ea7) = static_cast<uint8_t>(role);  // g_bSave_NetLinkLocalRole
    if (GP4_GLOBAL(uint8_t, kHasControl) == 0xff) {
        CreateSession(r);
    } else {
        JoinSession(r);
    }
    if (r->eax == 0xffffffff) {
        r->eax = 7;
        gp4::call_regs(0x0054eb33, *r);  // IconBar_SetItemsHiddenByMask_EAX
    } else if (GP4_GLOBAL(uint8_t, kSessionState) != 0) {
        GP4_GLOBAL(uint8_t, kSessionState) = kStateEnding;
        gp4::call_regs(0x0053f6d6, *r);  // Net_EndSession
    }
}

// Network game from the menu: opens DirectPlay, then creates or joins a session, and stores the slot of this player.
// FUNCTION: GP4 0x0053f64d
void __cdecl Net_RunSessionFromMenu(gp4::Regs* r)
{
    gp4::call_regs(0x005ae990, *r);
    gp4::call_regs(0x0053f740, *r);  // Net_InitSessionVars
    if (OpenDirectPlay(r)) {
        OpenSession(r);
    } else {
        r->esi = 0x008305bc;             // g_anNetDPlayInitFailed_MsgBoxDef
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    }
    r->eax = GP4_GLOBAL(uint32_t, 0x00b1bb40);  // g_dwNet_LocalPlayerId
    gp4::call_regs(0x00541d8d, *r);             // Net_FindPlayerSlotIndexById_EAX
    GP4_GLOBAL(uint8_t, 0x007ab022) = static_cast<uint8_t>(r->eax);  // g_bNet_OwnNodeId
}
GP4_IMPL(0x0053f64d, Net_RunSessionFromMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+qpc_0054e733+list_0054eaf7+links_0054eaf7+tail_0054eb10; model=0x506d10+0x53f7df+0x53f861+0x53f6d6+0x53c8c8; gfields={0x007ab1a0:u8{=0xff,0,0xff,1}}")
