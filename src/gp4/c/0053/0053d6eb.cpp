#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kMusicVolume = 0x007ab184;  // g_bSound_MusicVolumePct
static const uint32_t kNestDelta = 0x0082fd6d;    // g_bMenu_PopupNestDelta
enum { kTextMusicOn = 0x43c, kTextMusicOff = 0x43d, kTextNoMusic = 0x43e, kDefaultVolume = 0x50 };

// Switches the music and returns the text that says so. No music without a sound device or while a link is up.
static uint32_t ToggleMusic()
{
    if (GP4_GLOBAL(uint32_t, 0x00b1d3e8) == 0 || GP4_GLOBAL(uint8_t, 0x007aafd3) == 0xff) {  // g_bNetLink_IsConnected
        return kTextNoMusic;
    }
    if (GP4_GLOBAL(uint8_t, kMusicVolume) == 0) {
        GP4_GLOBAL(uint8_t, kMusicVolume) = kDefaultVolume;
        return kTextMusicOn;
    }
    GP4_GLOBAL(uint8_t, kMusicVolume) = 0;
    return kTextMusicOff;
}

// Ctrl+S in a menu: switches the background music on or off and shows a message, unless a popup is open.
// FUNCTION: GP4 0x0053d6eb
void __cdecl MenuHotkey_CtrlS_ToggleBackgroundMusic(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x0082fd6c) == 0) {  // g_bMenu_PopupNestDepth
        GP4_GLOBAL(uint8_t, kNestDelta) = 1;
        gp4::call_regs(0x0054a78b, *r);  // NetLink_ApplyPopupNestDelta_CF
        gp4::call_regs(0x0053c374, *r);  // MenuInput_ResetEvents
        r->eax = ToggleMusic();
        GP4_GLOBAL(uint32_t, 0x0082fea8) = r->eax;
        r->esi = 0x0082fe98;             // g_abMsgBox_BackgroundMusic_Def
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        gp4::call_regs(0x0053c374, *r);  // MenuInput_ResetEvents
        GP4_GLOBAL(uint8_t, kNestDelta) = 0xff;
        gp4::call_regs(0x0054a78b, *r);  // NetLink_ApplyPopupNestDelta_CF
    }
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x0053d6eb, MenuHotkey_CtrlS_ToggleBackgroundMusic, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+keyq_008245c0; model=0x54acd3+0x54a78b+0x53c8c8+0x54ad3c; gfields={0x0082fd6c:u8{=0,0,0,0,1}, 0x00b1d3e8:u32{=0,1,1,1}, 0x007aafd3:u8{=0,0,0,0xff}, 0x007ab184:u8{=0,0,0x50,0x64}}")
