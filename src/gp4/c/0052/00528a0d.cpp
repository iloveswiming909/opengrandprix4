#include <gp4/gp4.h>

#define g_bCarSetup_OpenedFromMenuFlag GP4_GLOBAL(uint8_t, 0x0081d1e9)

static const uint32_t kQuicklapsStartMenuDef = 0x0084eebe;
static const uint32_t kHideItem18 = 0x20000;
static const uint32_t kStartMenuBackground = 0x2e2;
static const uint32_t kChoiceLoadSetup = 1;

// The Quicklaps version of the simple car setup screen: runs its menu until the player chooses anything but loading a
// setup file, stores the working setup back and returns the chosen item in eax (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00528a0d
void __cdecl CarSetup_RunBasicScreen_Quicklaps(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    gp4::call_regs(0x0052ab04, regs);  // CarSetup_LoopAllRecordAddrs_NoEffect
    gp4::call_regs(0x0052a030, regs);  // CarSetup_LoadDriverHeaderToWork
    gp4::call_regs(0x0052a090, regs);  // CarSetup_LoadTrackHeaderToWork
    gp4::call_regs(0x0052a12d, regs);  // CarSetup_CopyStoredSetupToEditBuf
    gp4::call_regs(0x00528a89, regs);  // CarSetup_BuildTitle_QuicklapsDriverName

    uint32_t choice;
    for (;;) {
        // The mask of hidden items of the ordinary screen (0x00528971); this screen selects it but never uses it.
        r->eax = g_bCarSetup_OpenedFromMenuFlag != 0 ? 0 : kHideItem18;
        regs.eax = kStartMenuBackground;
        gp4::call_regs(0x00527f80, regs);  // MenuBg_RemovedLoadBitmapStub_EAX
        regs.esi = kQuicklapsStartMenuDef;
        gp4::call_regs(0x0053c8af, regs);  // Menu_RunMenuDef_ESI_RetEAX
        choice = regs.eax;
        if (choice != kChoiceLoadSetup) {
            break;
        }
        gp4::call_regs(0x00528e01, regs);  // CarSetup_LoadSingleSetupFile
    }

    gp4::call_regs(0x0052a1a0, regs);  // MenuSync_CheckEntry
    gp4::call_regs(0x0052a0ec, regs);  // CarSetup_StoreTrackHeaderFromWork
    gp4::call_regs(0x0052a060, regs);  // CarSetup_StoreDriverHeaderFromWork
    regs.eax = choice;
    *r = regs;
}
GP4_IMPL(0x00528a0d, CarSetup_RunBasicScreen_Quicklaps, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x53c8af+0x528e01; globals=layout=session_004fd1a0+surfcopy_00549d55+trk_007ad894+ramp_0081d1f2+menu_00529408; gfields={0x007c2e76:u8[0..21], 0x007c2f28:u32{=0,1,2,3,21}, 0x007ad894:u32{=0,2,16}, 0x0081d1dc:u32{=0,2,16}, 0x007adb4c*4096/4:u32, 0x007c1894*970/4:u32, 0x007adb50*22/0xf28:u8{=0,1,2,3}, 0x007add18*22/0xf28:u8{=0,1,2,3}, 0x007ae990*22/0xf28:u8{=0,1,2,3}}; wall=3000")
