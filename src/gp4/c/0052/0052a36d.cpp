#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_nGameMode GP4_GLOBAL(uint32_t, 0x007ad898)
#define g_bOpt_AlwaysShowLastMinuteChanges GP4_GLOBAL(uint8_t, 0x007adb48)
#define g_abEntry_CarIdWithFlags GP4_ARRAY(const uint8_t, 0x007c2a48)
#define g_nCarSetup_DriverSlotIndex GP4_GLOBAL(uint32_t, 0x007c2f28)
#define g_bCarSetup_OpenedFromLastMinuteChanges GP4_GLOBAL(uint8_t, 0x0081d1ea)
#define g_nCarSetup_DriverListPos GP4_GLOBAL(uint32_t, 0x0081d314)
#define g_nCarSetup_DriverListCount GP4_GLOBAL(uint32_t, 0x0081d318)
#define g_abCarSetup_DriverList GP4_ARRAY(uint8_t, 0x0081d320)

static const uint32_t kNumEntries = 22;
static const uint8_t kEntryKindMask = 0xc0;
static const uint8_t kEntryHumanHere = 0x80;
static const uint8_t kEntryCarIdMask = 0x3f;

static const uint32_t kLastMinuteChangesMenuDef = 0x0085008f;  // g_abLastMinuteChangesMenu_Def
static const uint32_t kWeatherMenuDef = 0x008507b6;            // g_abWeatherMenu_Def, no car to set up
static const uint32_t kWeatherChangesMenuDef = 0x008508e0;     // g_abWeatherChangesMenu_Def

// The jump tables of the three menus: the returned flags are those of the last table address sum.
static const uint32_t kWeatherChangesSwitch = 0x0052a444;
static const uint32_t kWeatherSwitch = 0x0052a4a8;
static const uint32_t kLastMinuteChangesSwitch = 0x0052a510;

static const uint32_t kLockBack = 2;  // bit n locks item n + 1

enum MenuChoice {
    kChoiceOk = 0,
    kChoiceBack = 1,
    kChoiceOtherScreen = 2,  // last minute changes from the weather screen and the other way round
    kChoiceCarSetup = 3,
};

enum Screen {
    kScreenWeather,
    kScreenLastMinuteChanges,
};

// Lists the cars driven by people on this PC; the first becomes the current driver.
static void BuildDriverList(void)
{
    uint8_t* out = g_abCarSetup_DriverList;
    uint32_t count = 0;
    for (uint32_t i = 0; i < kNumEntries; ++i) {
        const uint8_t entry = g_abEntry_CarIdWithFlags[i];
        if ((entry & kEntryKindMask) == kEntryHumanHere) {
            *out++ = static_cast<uint8_t>((entry & kEntryCarIdMask) - 1);
            ++count;
        }
    }
    g_nCarSetup_DriverListPos = 0;
    g_nCarSetup_DriverListCount = count;
    gp4::stdcall_<0x004fe2f0, void>(count, g_abCarSetup_DriverList);  // Options_RegisterEntries
    if (count != 0) {
        g_nCarSetup_DriverSlotIndex = g_abCarSetup_DriverList[0];
    }
}

static void RunMenu(gp4::Regs* r, uint32_t menuDef)
{
    r->esi = menuDef;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}

// The choices from `last` on are one; sets the flags of the jump through the table.
static uint32_t TakeChoice(gp4::Regs* r, uint32_t last, uint32_t jumpTable)
{
    const uint32_t choice = r->eax < last ? r->eax : last;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(choice * 4, jumpTable));
    return choice;
}

static uint32_t RunWeatherScreen(gp4::Regs* r)
{
    r->eax = 0x324;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX

    const bool haveCar = g_nCarSetup_DriverListCount != 0;
    const uint32_t menuDef = haveCar ? kWeatherChangesMenuDef : kWeatherMenuDef;
    uint32_t locked = 0;
    if (g_nGameMode == 2 || g_nGameMode == 3 || (g_nGameMode == 0 && g_bNetLink_IsConnected == 0xff)) {
        locked = kLockBack;
    }
    r->esi = menuDef;
    r->eax = locked;
    gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
    RunMenu(r, menuDef);
    return haveCar ? TakeChoice(r, kChoiceOtherScreen, kWeatherChangesSwitch)
                   : TakeChoice(r, kChoiceBack, kWeatherSwitch);
}

static uint32_t RunLastMinuteChangesScreen(gp4::Regs* r)
{
    r->eax = 0x2e7;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x0052a030, *r);  // CarSetup_LoadDriverHeaderToWork
    gp4::call_regs(0x0052a090, *r);  // CarSetup_LoadTrackHeaderToWork
    gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
    gp4::call_regs(0x0052a545, *r);  // LastMinuteChanges_UpdateItemStatesLocal
    gp4::call_regs(0x005413e9, *r);  // LastMinuteChanges_UpdateItemStates
    RunMenu(r, kLastMinuteChangesMenuDef);
    gp4::call_regs(0x0052a1a0, *r);  // MenuSync_CheckEntry
    gp4::call_regs(0x0052a0ec, *r);  // CarSetup_StoreTrackHeaderFromWork
    gp4::call_regs(0x0052a060, *r);  // CarSetup_StoreDriverHeaderFromWork
    return TakeChoice(r, kChoiceCarSetup, kLastMinuteChangesSwitch);
}

// Runs the weather screen and, when somebody on this PC drives a car, the last minute changes screen with its car
// setup, until the player confirms (eax = 0) or goes back (eax = 1) (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052a36d
void __cdecl WeatherChanges_RunMenus_RetEAX(gp4::Regs* r)
{
    BuildDriverList();
    gp4::call_regs(0x00529408, *r);  // CarSetupMain_UpdateItemStates

    Screen screen = g_bOpt_AlwaysShowLastMinuteChanges != 0 ? kScreenLastMinuteChanges : kScreenWeather;
    for (;;) {
        uint32_t choice;
        if (screen == kScreenLastMinuteChanges && g_nCarSetup_DriverListCount != 0) {
            choice = RunLastMinuteChangesScreen(r);
            if (choice == kChoiceCarSetup) {
                g_bCarSetup_OpenedFromLastMinuteChanges = 0xff;
                gp4::call_regs(0x00528b34, *r);  // CarSetup_RunMenuForDriver
                g_bCarSetup_OpenedFromLastMinuteChanges = 0;
                continue;
            }
            screen = kScreenWeather;
        } else {
            choice = RunWeatherScreen(r);
            screen = kScreenLastMinuteChanges;
        }
        if (choice == kChoiceOk) {
            gp4::call_regs(0x0052a538, *r);  // returns 0
            return;
        }
        if (choice == kChoiceBack) {
            r->eax = 1;
            return;
        }
    }
}
GP4_IMPL(0x0052a36d, WeatherChanges_RunMenus_RetEAX, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x53c8af+0x528b34+0x529408+0x4fe2f0; globals=layout=session_004fd1a0+surfcopy_00549d55+trk_007ad894+ramp_0081d1f2+menu_00529408; gfields={0x00b3e4a4:ptr[0x180]:{0x30:u32{=0xb}}, 0x00b3fd00:ptr[0x180]:{0x30:u32{=0xb}}, 0x00b3d954:ptr[0x180]:{0x30:u32{=0xb}}, 0x007adb48:u8{=0,1,0xff}, 0x007ad898:u32{=0,0,0,1,2,3,5}, 0x007aafd3:u8{=0,1,0xff,0xff}, 0x007c2a48*22/1:u8{=0,1,2,0x15,0x41,0x56,0xc1,0xd6}, 0x007c2a48:u8{=1,0x41,0xc2,0x81,0x96}, 0x007c2a4f:u8{=2,0x42,0xc3,0x82,0x84}, 0x007c2a5d:u8{=3,0x43,0xc4,0x83,0x81}, 0x007c2f28:u32{=0,1,2,3,21}, 0x007ad894:u32{=0,2,16}, 0x0081d1dc:u32{=0,2,16}, 0x007adb4c*4096/4:u32, 0x007c1894*970/4:u32, 0x007adb50*22/0xf28:u8{=0,1,2,3}, 0x007add18*22/0xf28:u8{=0,1,2,3}, 0x007ae990*22/0xf28:u8{=0,1,2,3}}; wall=3000")
