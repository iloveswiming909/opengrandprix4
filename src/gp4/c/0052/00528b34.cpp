#include <gp4/gp4.h>
#include <gp4/flags.h>

#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define g_bCarSetup_OpenedFromMenuFlag GP4_GLOBAL(uint8_t, 0x0081d1e9)

static const uint32_t kAdvancedMenuDef = 0x0083f0aa;  // g_abCarSetupAdvancedMenu_Def
static const uint32_t kAdvancedExtraMenuDef = 0x0084763a;
static const uint32_t kMainMenuDef = 0x0084f066;  // g_abCarSetupMainMenu_Def

enum StartChoice {
    kStartMainScreen = 0,
    kStartLeave = 2,
};

enum MainChoice {
    kMainDone0 = 0,
    kMainDone1 = 1,
    kMainAdvanced = 2,
    kMainLoadSetup = 3,
    kMainSaveSetup = 4,
    kMainLoadAllTracks = 5,
    kMainSaveAllTracks = 6,  // and every higher item
};

static const uint32_t kLockExtraMenu = 4;  // bit n locks item n + 1

enum AdvancedChoice {
    kAdvancedDone0 = 0,
    kAdvancedDone1 = 1,
    kAdvancedExtraMenu = 2,
    kAdvancedDifferential = 3,  // and every higher item
};

static void SetBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

static __declspec(noinline) void LoadSetup(gp4::Regs* r)
{
    gp4::call_regs(0x00528e01, *r);  // CarSetup_LoadSingleSetupFile
}

static __declspec(noinline) void SaveSetup(gp4::Regs* r)
{
    gp4::call_regs(0x00528ea7, *r);  // CarSetup_SaveSingleSetupFile
}

static __declspec(noinline) void LoadAllTracks(gp4::Regs* r)
{
    gp4::call_regs(0x00528f34, *r);  // CarSetup_LoadAllTracksFile
}

static __declspec(noinline) void SaveAllTracks(gp4::Regs* r)
{
    gp4::call_regs(0x00528fc6, *r);  // CarSetup_SaveAllTracksFile
}

static __declspec(noinline) void RunQuicklapsStartScreen(gp4::Regs* r)
{
    gp4::call_regs(0x00528a0d, *r);  // CarSetup_RunBasicScreen_Quicklaps
}

static __declspec(noinline) void RunStartScreen(gp4::Regs* r)
{
    gp4::call_regs(0x00528971, *r);  // CarSetup_RunBasicScreen
}

// Runs the simple screen; true when the player asks for the main screen, false when the car setup ends.
static bool StartScreenOpensMainScreen(gp4::Regs* r)
{
    if (quickLapsMode == 0xff) {
        RunQuicklapsStartScreen(r);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, kStartLeave));
        return r->eax != kStartLeave;
    }
    RunStartScreen(r);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, kStartMainScreen));
    return r->eax == kStartMainScreen;
}

static void RunAdvancedScreen(gp4::Regs* r)
{
    for (;;) {
        SetBackground(r, 0x2da);
        gp4::call_regs(0x00529ad4, *r);  // CarSetupAdv_ApplyLevelLayout
        gp4::call_regs(0x00528dd4, *r);  // CarSetup_BuildTitle_AdvancedCarSetupForDriver
        r->esi = kAdvancedMenuDef;
        r->eax = g_bCarSetup_OpenedFromMenuFlag != 0 ? kLockExtraMenu : 0;
        gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
        gp4::cdecl_<0x00502f50, void>();
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t choice = r->eax;
        if (choice == kAdvancedDone0 || choice == kAdvancedDone1) {
            return;
        }
        if (choice == kAdvancedExtraMenu) {
            SetBackground(r, 0x2f8);
            r->esi = kAdvancedExtraMenuDef;
            gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        } else {
            gp4::call_regs(0x00528677, *r);  // CarSetup_RunDifferentialMenu
        }
    }
}

static void RunMainScreen(gp4::Regs* r)
{
    SetBackground(r, 0x2db);
    for (;;) {
        gp4::call_regs(0x00529408, *r);  // CarSetupMain_UpdateItemStates
        gp4::call_regs(0x00528c98, *r);  // CarSetup_BuildTitle_CarSetupForDriver
        r->esi = kMainMenuDef;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        switch (r->eax) {
        case kMainDone0:
        case kMainDone1:
            return;
        case kMainAdvanced:
            RunAdvancedScreen(r);
            SetBackground(r, 0x2db);
            break;
        case kMainLoadSetup:
            LoadSetup(r);
            break;
        case kMainSaveSetup:
            SaveSetup(r);
            break;
        case kMainLoadAllTracks:
            LoadAllTracks(r);
            break;
        case kMainSaveAllTracks:
        default:
            SaveAllTracks(r);
            break;
        }
    }
}

// Runs the whole car setup menu of the current driver: the simple screen and, while the player asks for it, the main
// screen with the advanced screen, the differential menu and the file dialogs (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00528b34
void __cdecl CarSetup_RunMenuForDriver(gp4::Regs* r)
{
    while (StartScreenOpensMainScreen(r)) {
        gp4::call_regs(0x0052ab04, *r);  // CarSetup_LoopAllRecordAddrs_NoEffect
        gp4::call_regs(0x00529ff9, *r);  // CarSetup_SetCarPictureIdsForTeam
        gp4::call_regs(0x0052a030, *r);  // CarSetup_LoadDriverHeaderToWork
        gp4::call_regs(0x0052a090, *r);  // CarSetup_LoadTrackHeaderToWork
        gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
        RunMainScreen(r);
        gp4::call_regs(0x0052a1a0, *r);  // MenuSync_CheckEntry
        gp4::call_regs(0x0052a0ec, *r);  // CarSetup_StoreTrackHeaderFromWork
        gp4::call_regs(0x0052a060, *r);  // CarSetup_StoreDriverHeaderFromWork
    }
}
GP4_IMPL(0x00528b34, CarSetup_RunMenuForDriver, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x53c8af+0x528971+0x528a0d+0x528e01+0x528ea7+0x528f34+0x528fc6+0x528677+0x529408+0x502f50; globals=layout=session_004fd1a0+texttable_00835846+surfcopy_00549d55+trk_007ad894+ramp_0081d1f2+menu_00529408+vals_00529148+menu_0083f0aa; gfields={0x00b3dc10:ptr[0x180]:{0x30:u32{=0xb}}, 0x00b42624:ptr[0x180]:{0x30:u32{=0xb}}, 0x00b42628:ptr[0x180]:{0x30:u32{=0xb}}, 0x007c2e75:u8{=0,1,0xff,0xff}, 0x007c2b24*22/1:u8[0..10], 0x007c2f28:u32{=0,1,2,3,21}, 0x007ad894:u32{=0,2,16}, 0x0081d1dc:u32{=0,2,16}, 0x0081d1fb:u8{=0,0x80,0x7f,0xff}, 0x007adb4c*4096/4:u32, 0x007c1894*970/4:u32, 0x007adb50*22/0xf28:u8{=0,1,2,3}, 0x007add18*22/0xf28:u8{=0,1,2,3}, 0x007ae990*22/0xf28:u8{=0,1,2,3}}; wall=3000")
