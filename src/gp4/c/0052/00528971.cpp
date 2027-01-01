#include <gp4/gp4.h>

#define g_bCarSetup_OpenedFromMenuFlag GP4_GLOBAL(uint8_t, 0x0081d1e9)

static const uint32_t kStartMenuDef = 0x0084e9bb;  // g_abCarSetupStartMenu_Def
static const uint32_t kHideItem18 = 0x20000;       // bit n hides item n + 1
static const uint32_t kStartMenuBackground = 0x2e2;

enum StartMenuChoice {
    kChoiceMainScreen = 0,
    kChoiceLoadSetup = 1,
    kChoiceLeave = 2,
    kChoiceLoadAllTracks = 3,  // and every higher item
};

static __declspec(noinline) void LoadSetup(gp4::Regs* r)
{
    gp4::call_regs(0x00528e01, *r);  // CarSetup_LoadSingleSetupFile
}

static __declspec(noinline) void LoadAllTracks(gp4::Regs* r)
{
    gp4::call_regs(0x00528f34, *r);  // CarSetup_LoadAllTracksFile
}

// Runs the simple car setup screen of the current driver until the player leaves it or asks for the other screen;
// loading a file shows it again. Returns the chosen item in eax (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00528971
void __cdecl CarSetup_RunBasicScreen(gp4::Regs* r)
{
    gp4::call_regs(0x0052ab04, *r);  // CarSetup_LoopAllRecordAddrs_NoEffect
    gp4::call_regs(0x0052a030, *r);  // CarSetup_LoadDriverHeaderToWork
    gp4::call_regs(0x0052a090, *r);  // CarSetup_LoadTrackHeaderToWork
    gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
    gp4::call_regs(0x00528cc5, *r);  // CarSetup_BuildTitle_SelectCarSetupForDriver
    gp4::call_regs(0x00529408, *r);  // CarSetupMain_UpdateItemStates

    uint32_t choice;
    for (;;) {
        r->eax = g_bCarSetup_OpenedFromMenuFlag != 0 ? 0 : kHideItem18;
        r->esi = kStartMenuDef;
        gp4::call_regs(0x0053e56a, *r);  // Menu_SetItemsHiddenByMask32_ESI_EAX
        r->eax = kStartMenuBackground;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x00528927, *r);  // CarSetupStart_UpdateItemLocks
        r->esi = kStartMenuDef;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        choice = r->eax;
        if (choice == kChoiceLeave || choice == kChoiceMainScreen) {
            break;
        }
        if (choice == kChoiceLoadSetup) {
            LoadSetup(r);
        } else {
            LoadAllTracks(r);
        }
    }

    gp4::call_regs(0x0052a1a0, *r);  // MenuSync_CheckEntry
    gp4::call_regs(0x0052a0ec, *r);  // CarSetup_StoreTrackHeaderFromWork
    gp4::call_regs(0x0052a060, *r);  // CarSetup_StoreDriverHeaderFromWork
    r->eax = choice;
}
GP4_IMPL(0x00528971, CarSetup_RunBasicScreen, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x53c8af+0x528e01+0x528f34+0x529408; globals=layout=session_004fd1a0+cobj_0084e9bb+texttable_00835846+surfcopy_00549d55+trk_007ad894+ramp_0081d1f2+menu_00529408+mask_0081d1d7; gfields={0x007c2f28:u32{=0,1,2,3,21}, 0x007ad894:u32{=0,2,16}, 0x0081d1dc:u32{=0,2,16}, 0x007adb4c*4096/4:u32, 0x007c1894*970/4:u32, 0x007adb50*22/0xf28:u8{=0,1,2,3}, 0x007add18*22/0xf28:u8{=0,1,2,3}, 0x007ae990*22/0xf28:u8{=0,1,2,3}}; wall=3000")
