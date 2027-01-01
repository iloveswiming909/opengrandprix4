#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kShowChanges = 0x008305a8;   // g_bWeatherMenu_ShowChangesScreen
static const uint32_t kDriverList = 0x0081d320;    // g_abCarSetup_DriverList
static const uint32_t kListCount = 0x0081d318;     // g_nCarSetup_DriverListCount
static const uint32_t kExitChoice = 0x00830029;    // g_bNetMenu_ExitChoice
enum { kNumEntries = 22, kActiveMask = 0xc0, kLocalHuman = 0x80, kCarIdMask = 0x3f };
enum Action { kHideChanges, kShowChangesScreen, kCarSetup, kChat, kLeave, kStart };

static __declspec(noinline) uint32_t RunMenu(gp4::Regs* r, uint32_t menu)
{
    r->esi = menu;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    return r->eax;
}

static __declspec(noinline) void SelectBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

// The players of this machine, for the car set-up menu.
static void ListLocalDrivers()
{
    uint32_t count = 0;
    for (int i = 0; i < kNumEntries; ++i) {
        const uint8_t entry = GP4_ARRAY(const uint8_t, 0x007c2a48)[i];  // g_abEntry_CarIdWithFlags
        if ((entry & kActiveMask) == kLocalHuman)
            GP4_ARRAY(uint8_t, kDriverList)[count++] = static_cast<uint8_t>((entry & kCarIdMask) - 1);
    }
    GP4_GLOBAL(uint32_t, 0x0081d314) = 0;  // g_nCarSetup_DriverListPos
    GP4_GLOBAL(uint32_t, kListCount) = count;
    if (count != 0)
        GP4_GLOBAL(uint32_t, 0x007c2f28) = GP4_GLOBAL(uint8_t, kDriverList);  // g_nCarSetup_DriverSlotIndex
}

// The last-minute changes of the first local driver.
static uint32_t RunChangesMenu(gp4::Regs* r)
{
    SelectBackground(r, 0x2e7);
    gp4::call_regs(0x0052a030, *r);  // CarSetup_LoadDriverHeaderToWork
    gp4::call_regs(0x0052a090, *r);  // CarSetup_LoadTrackHeaderToWork
    gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
    gp4::call_regs(0x0052a545, *r);  // LastMinuteChanges_UpdateItemStatesLocal
    gp4::call_regs(0x005413e9, *r);  // LastMinuteChanges_UpdateItemStates
    RunMenu(r, 0x0085158e);
    gp4::call_regs(0x0052a1a0, *r);  // MenuSync_CheckEntry
    gp4::call_regs(0x0052a0ec, *r);  // CarSetup_StoreTrackHeaderFromWork
    gp4::call_regs(0x0052a060, *r);  // CarSetup_StoreDriverHeaderFromWork
    return r->eax;
}

static Action ChooseAction(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint32_t, kListCount) == 0) {
        SelectBackground(r, 0x324);
        const uint32_t item = RunMenu(r, 0x00851fc9);
        return item == 0 ? kChat : item == 1 ? kLeave : kStart;
    }
    if (GP4_GLOBAL(uint8_t, kShowChanges) != 0) {
        const uint32_t item = RunChangesMenu(r);
        return item == 0 ? kHideChanges : item == 1 ? kCarSetup : item == 2 ? kChat : item == 3 ? kLeave : kStart;
    }
    SelectBackground(r, 0x324);
    const uint32_t item = RunMenu(r, 0x00851d97);
    return item == 0 ? kShowChangesScreen : item == 1 ? kChat : item == 2 ? kLeave : kStart;
}

// The weather menu of a network race, with the last-minute changes of the local players. Ends when the player starts the
// session or when the session is over; the choice goes to g_bMenu_SelectedItemIndex and al.
// FUNCTION: GP4 0x005411b3
void __cdecl WeatherMenu_Run_Op78(gp4::Regs* r)
{
    for (int i = 0; i < 2; ++i) {
        gp4::Regs regs = *r;
        gp4::call_regs(0x005030d0, regs);
    }
    ListLocalDrivers();
    GP4_GLOBAL(uint8_t, kShowChanges) = GP4_GLOBAL(uint8_t, 0x007adb48);  // g_bOpt_AlwaysShowLastMinuteChanges
    GP4_GLOBAL(uint8_t, kExitChoice) = 1;
    for (;;) {
        gp4::call_regs(0x005419d7, *r);  // Net_IsSessionState1or2_ZF
        if (!(r->eflags & gp4::flags::ZF)) {
            gp4::call_regs(0x0053f6d6, *r);  // Net_EndSession
            r->eax = 0;
            break;
        }
        const Action action = ChooseAction(r);
        if (action == kHideChanges) {
            GP4_GLOBAL(uint8_t, kShowChanges) = 0;
        } else if (action == kShowChangesScreen) {
            GP4_GLOBAL(uint8_t, kShowChanges) = 0xff;
        } else if (action == kCarSetup) {
            GP4_GLOBAL(uint8_t, 0x0081d1ea) = 0xff;  // g_bCarSetup_OpenedFromLastMinuteChanges
            gp4::call_regs(0x00528b34, *r);          // CarSetup_RunMenuForDriver
            GP4_GLOBAL(uint8_t, 0x0081d1ea) = 0;
            GP4_GLOBAL(uint8_t, kShowChanges) = 0xff;
        } else if (action == kChat) {
            gp4::call_regs(0x0053feae, *r);  // ChatMenu_Run
        } else if (action == kLeave) {
            gp4::call_regs(0x00540014, *r);  // Net_LeaveSessionConfirm_RetEAX
        } else {
            gp4::call_regs(0x0054036e, *r);  // Net_Host_BroadcastSessionState
            gp4::call_regs(0x0053fb83, *r);  // Net_StartSync_WaitAllPlayersState2
            r->eax = GP4_GLOBAL(uint8_t, kExitChoice);
            break;
        }
    }
    GP4_GLOBAL(uint8_t, 0x0081e4f8) = static_cast<uint8_t>(r->eax);  // g_bMenu_SelectedItemIndex
}
GP4_IMPL(0x005411b3, WeatherMenu_Run_Op78, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5030d0+0x53c8af+0x52a030+0x52a090+0x52a12d+0x52a545+0x5413e9+0x52a1a0+0x52a0ec+0x52a060+0x528b34+0x53feae+0x540014+0x54036e+0x53fb83+0x53f6d6; gfields={0x007ab020:u8{=0,1,1,2,2,2}, 0x007c2a48*22/1:u8{=0,1,0x41,0x42,0x43,0,2,3,4,5,0x44,0x45,0x46,0xc3,0xc4,0,1,2,3,0x81,0x85}, 0x007c2a4a:u8{=0,0x81,0x96}, 0x007adb48:u8{=0,0xff}}")
