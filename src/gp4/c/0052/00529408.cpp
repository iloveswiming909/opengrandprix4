#include <gp4/gp4.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_nGameMode GP4_GLOBAL(uint32_t, 0x007ad898)
#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define g_nCarSetup_DriverSlotIndex GP4_GLOBAL(uint32_t, 0x007c2f28)
#define g_bCarSetupTrk_SetupType GP4_GLOBAL(uint8_t, 0x0081d1d4)
#define g_bCarSetupTrk_AutoStrategy GP4_GLOBAL(uint8_t, 0x0081d1d5)
#define g_bCarSetupTrk_UseQualSetupForRace GP4_GLOBAL(uint8_t, 0x0081d1d6)
#define g_nCarSetup_OtherTrackIndex GP4_GLOBAL(uint32_t, 0x0081d1dc)
#define g_bCarSetup_OpenedFromMenuFlag GP4_GLOBAL(uint8_t, 0x0081d1e9)
#define g_bCarSetup_OpenedFromLastMinuteChanges GP4_GLOBAL(uint8_t, 0x0081d1ea)
#define g_bCarSetupEdit_NumStops GP4_GLOBAL(uint8_t, 0x0081d1fa)
#define g_bCarSetupEdit_Stop1Percent GP4_GLOBAL(uint8_t, 0x0081d1fc)
#define g_bCarSetupAuto_NumStops GP4_GLOBAL(uint8_t, 0x0081d223)
#define g_bCarSetupAuto_Stop1Percent GP4_GLOBAL(uint8_t, 0x0081d224)
#define g_bMenu_RedrawAllItems GP4_GLOBAL(uint8_t, 0x0081e4fb)

#pragma pack(push, 1)
struct MenuItem {
    MenuItem* Next;            // +0x00
    uint8_t Unknown04[0x0a];
    uint8_t* Variable;         // +0x0e
    uint8_t Unknown12[0x0d];
    uint8_t Flags;             // +0x1f
    uint8_t Unknown20[0x06];
    uint32_t RadioValue;       // +0x26
    uint32_t LastChoice;       // +0x2a
    uint8_t Unknown2e[0x02];
    uint16_t DisabledChoices;  // +0x30
};
#pragma pack(pop)

static const uint32_t kMainMenuDef = 0x0084f066;  // g_abCarSetupMainMenu_Def

enum MainMenuItem {
    kItemSetupType = 11,
    kItemOtherSetupType = 13,
    kItemNumStops0 = 18,  // 18..21: the four numbers of stops, then three items for each stop's lap
};

static const uint8_t kFlagRedraw = 0x40;
static const uint8_t kFlagSelected = 0x80;

static const uint32_t kNumStopChoices = 4;
static const uint32_t kMaxStops = 3;
static const uint32_t kGameModeQuicklaps = 5;

// Lock mask: bit n locks item n + 1.
static const uint32_t kLockTrack = 0x200;
static const uint32_t kLockAllTracksFiles = 0x60;    // load and save all tracks
static const uint32_t kLockSetupTypes = 0x1400;      // items 11 and 13
static const uint32_t kLockStrategy = 0x3ffe0000;    // items 18..30
static const uint32_t kLockLastStopLap = 0x38000000;  // items 28..30, the third stop

static inline MenuItem* MainMenuItemAt(uint32_t number)
{
    MenuItem* item = reinterpret_cast<MenuItem*>(kMainMenuDef);
    do {
        item = item->Next;
    } while (--number != 0);
    return item;
}

// Points the three items of one stop to the stop's lap; returns the item behind them.
static __declspec(noinline) MenuItem* ShowStopLap(MenuItem* item, uint8_t* percent)
{
    for (uint32_t part = 0; part < 3; ++part) {
        item->Variable = percent;
        item->Flags |= kFlagRedraw;
        item = item->Next;
    }
    return item;
}

// Brings the items of the main car setup screen up to date: the setup types that can be chosen, the automatic or
// own strategy behind the stop items, the locked items and the values of the GUI controls (after gp4-decomp's note,
// deoka31).
// FUNCTION: GP4 0x00529408
void __cdecl CarSetupMain_UpdateItemStates(gp4::Regs* /*r: every register survives*/)
{
    gp4::Regs regs = {};

    MenuItem* item = MainMenuItemAt(kItemSetupType);
    if (g_bCarSetupTrk_UseQualSetupForRace != 0) {
        item->LastChoice = 1;  // only the two qualifying types
        if (g_bCarSetupTrk_SetupType >= 2) {
            gp4::call_regs(0x0052a1a0, regs);  // MenuSync_CheckEntry
            g_bCarSetupTrk_SetupType &= 1;
            gp4::call_regs(0x0052a12d, regs);  // CarSetup_CopyStoredSetupToEditBuf
            g_bMenu_RedrawAllItems = 0xff;
        }
    } else {
        item->LastChoice = 3;
    }
    gp4::stdcall_<0x004fd1a0, void>(item->LastChoice);  // fills the setup type list

    regs.eax = g_nCarSetup_DriverSlotIndex;
    regs.ebx = g_nCarSetup_OtherTrackIndex;
    gp4::call_regs(0x0052a260, regs);  // SlotTrackTable_GetRecordAddr
    const uint8_t* otherTrackHeader = reinterpret_cast<const uint8_t*>(regs.eax);
    item = MainMenuItemAt(kItemOtherSetupType);
    if (otherTrackHeader[2] != 0) {  // that track uses the qualifying setup for the race
        item->DisabledChoices = 0x0c;
        *item->Variable &= 1;
        item->Flags |= kFlagRedraw;
    } else {
        item->DisabledChoices = 0;
    }
    gp4::stdcall_<0x004fd200, void>(item->LastChoice);  // fills the other track's setup type list

    uint8_t* numStops = &g_bCarSetupEdit_NumStops;
    uint8_t* stopPercent = &g_bCarSetupEdit_Stop1Percent;
    if (g_bCarSetupTrk_AutoStrategy != 0) {
        numStops = &g_bCarSetupAuto_NumStops;
        stopPercent = &g_bCarSetupAuto_Stop1Percent;
    }
    item = MainMenuItemAt(kItemNumStops0);
    for (uint32_t choice = 0; choice < kNumStopChoices; ++choice) {
        item->Variable = numStops;
        item->Flags &= static_cast<uint8_t>(~kFlagSelected);
        if (*numStops == item->RadioValue) {
            item->Flags |= kFlagSelected;
        }
        item->Flags |= kFlagRedraw;
        item = item->Next;
    }
    for (uint32_t stop = 0; stop < kMaxStops; ++stop) {
        item = ShowStopLap(item, stopPercent);
        ++stopPercent;
    }
    gp4::call_regs(0x005295e0, regs);  // CarSetup_FixStopLapOrder_CustomAndAuto

    uint32_t locked = 0;
    if (g_bCarSetup_OpenedFromMenuFlag == 0 || g_bNetLink_IsConnected != 0) {
        locked |= kLockTrack;
    }
    if (g_bCarSetup_OpenedFromLastMinuteChanges != 0) {
        locked |= kLockAllTracksFiles;
    }
    uint32_t openStops;
    if (g_bCarSetupTrk_AutoStrategy != 0) {
        locked |= kLockStrategy;
        openStops = g_bCarSetup_OpenedFromMenuFlag != 0 ? kMaxStops : g_bCarSetupAuto_NumStops;
    } else {
        openStops = g_bCarSetupEdit_NumStops;
    }
    uint32_t lockStopLap = kLockLastStopLap;
    for (; openStops < kMaxStops; ++openStops) {
        locked |= lockStopLap;
        lockStopLap >>= 3;
    }
    if (g_nGameMode == kGameModeQuicklaps) {
        locked |= kLockSetupTypes;
    }

    const uint8_t quicklaps = quickLapsMode;
    regs.eax = locked;
    regs.esi = kMainMenuDef;
    gp4::call_regs(0x0053e4db, regs);  // Menu_SetItemsLockedByMask32_ESI_EAX
    if (quicklaps == 0) {
        regs.eax = 0;
        regs.esi = kMainMenuDef;
        gp4::call_regs(0x0053e5d8, regs);  // Menu_SetItemsMouseSkipByMask32_ESI_EAX
    }
    gp4::cdecl_<0x00503460, void>();
}
GP4_IMPL(0x00529408, CarSetupMain_UpdateItemStates, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); model=0x503460; globals=layout=session_004fd1a0+trk_007ad894+ramp_0081d1f2+lists_005295e0+flags_0084f066+menu_00529408; gfields={0x007c2f28:u32{=0,1,2,3,21}, 0x0081d1dc:u32{=0,2,16}, 0x007adb4c*4096/4:u32, 0x007c1894*970/4:u32, 0x007adb52*22/0xf28:u8{=0,0,1,0xff}, 0x007add1a*22/0xf28:u8{=0,0,1,0xff}, 0x007ae992*22/0xf28:u8{=0,0,1,0xff}, 0x0081d1fc*4/1:u8{=0,1,2,3,5,9,0xfe,0xff}, 0x0081d224*4/1:u8{=0,1,2,3,5,9,0xfe,0xff}}")
