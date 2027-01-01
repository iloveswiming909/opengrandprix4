#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kLocalPlayer = 0x00b1bb40;  // g_dwNet_LocalPlayerId
static const uint32_t kHostPlayer = 0x00ae6b64;   // g_dwNet_HostPlayerId
enum { kSlotPlayer = 0, kSlotCpuTime = 0x18, kTextHasCreatedSession = 0x926 };

static __declspec(noinline) void ClosePopup(gp4::Regs* r)
{
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}

// Creates a network session with this machine as the host and takes the first player slot. Returns -1 in eax, or 0 after a
// message when the session could not be created.
// FUNCTION: GP4 0x0053f7df
void __cdecl Net_CreateSessionAsHost_RetEAX(gp4::Regs* r)
{
    r->esi = 0x00828e8c;  // g_anNetStartingLink_PopupDef
    r->eax = (r->eax & 0xffffff00u) | 1;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    gp4::call_regs(0x00506ee0, *r);  // DPlay_OpenCreateSessionAndPlayer
    if (r->eax == 0) {
        ClosePopup(r);
        r->esi = 0x00828ef8;             // g_anNetLinkAbandoned_MsgBoxDef
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        r->eax = 0;
        return;
    }
    GP4_GLOBAL(uint8_t, 0x007ab020) = 1;  // g_bNet_SessionState
    gp4::call_regs(0x00541a18, *r);       // Net_FindFreePlayerSlot_RetEAX
    const uint32_t slot = r->eax;
    r->ebx = GP4_GLOBAL(uint32_t, kLocalPlayer);
    GP4_GLOBAL(uint32_t, slot + kSlotPlayer) = r->ebx;
    GP4_GLOBAL(uint32_t, kHostPlayer) = r->ebx;
    r->ebx = GP4_GLOBAL(uint32_t, 0x00833c98);  // g_dwSpeedTest_CpuBenchTime
    GP4_GLOBAL(uint32_t, slot + kSlotCpuTime) = r->ebx;
    r->esi = 0x007ab4bc;             // g_szNet_LocalPlayerName
    gp4::call_regs(0x00541a94, *r);  // Net_SetUniquePlayerName_EAXslot_ESIname
    gp4::call_regs(0x0054020d, *r);  // Entry_KeepOnlyFirstHumanCar
    gp4::call_regs(0x00540235, *r);  // Entry_AssignHumanCarsToLocalNode
    gp4::call_regs(0x00541b03, *r);  // Net_RankPlayersByCpuSpeed
    r->eax = GP4_GLOBAL(uint32_t, kHostPlayer);
    r->ebx = kTextHasCreatedSession;
    gp4::call_regs(0x0053efad, *r);  // Chat_PostPlayerEvent_EAXplayer_EBXtextId
    ClosePopup(r);
    r->eax = 0xffffffff;
}
GP4_IMPL(0x0053f7df, Net_CreateSessionAsHost_RetEAX, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+neg22_00520023+slots_005401a2+slots_00541d5a+kind_00541cdb+slotsel_00540884; model=0x54faff+0x506ee0+0x541a18+0x541b03+0x53efad+0x54fb87+0x53c8c8; gfields={0x00833c98:u32, 0x007ab4bc*20/1:u8{=0x41,0x42,0x20,0}, 0x007ab4d0:u8{=0}}")
