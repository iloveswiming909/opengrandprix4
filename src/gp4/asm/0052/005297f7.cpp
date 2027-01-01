#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kOtherTrack = 0x0081d1e8;   // g_bCarSetup_ViewingOtherTrack
static const uint32_t kCaptured = 0x0082fd88;     // g_nMenuMouse_CapturedItemNo
enum { kEventPressed = 2, kEventReleased = 5, kEventLost = 6, kItemVariable = 0xe };

static __declspec(noinline) uint32_t FindItem(gp4::Regs* r, uint32_t number)
{
    r->ecx = number;
    gp4::call_regs(0x0053d999, *r);  // Menu_GetItemByNo_ECX_RetEDI
    return r->edi;
}

// Button of the car set-up menu: while it is held down, the menu shows the set-up of the other track.
// FUNCTION: GP4 0x005297f7
void __cdecl CarSetupMain_ViewOtherTrack_HoldHandler(gp4::Regs* r)
{
    const uint32_t event = r->edx;
    if (event == kEventPressed) {
        gp4::call_regs(0x0052a1a0, *r);  // MenuSync_CheckEntry
        gp4::call_regs(0x0052a29c, *r);
        GP4_GLOBAL(uint8_t, kOtherTrack) = 0xff;
        gp4::call_regs(0x0052a090, *r);  // CarSetup_LoadTrackHeaderToWork
        gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
        const uint32_t item = FindItem(r, 10);
        GP4_GLOBAL(uint32_t, item + kItemVariable) = 0x0081d1dc;  // g_nCarSetup_OtherTrackIndex
        r->edi = GP4_GLOBAL(uint32_t, item);
        GP4_GLOBAL(uint32_t, r->edi + kItemVariable) = 0x0081d1e0;  // g_nCarSetup_OtherSetupType
        gp4::call_regs(0x00529408, *r);  // CarSetupMain_UpdateItemStates
        GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;  // g_bMenu_RedrawAllItems
    } else if (event == kEventReleased || event == kEventLost) {
        GP4_GLOBAL(uint8_t, kOtherTrack) = 0;
        gp4::call_regs(0x0052a2b0, *r);
        gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
        const uint32_t item = FindItem(r, 10);
        GP4_GLOBAL(uint32_t, item + kItemVariable) = 0x007ad894;  // trackIndex
        r->edi = GP4_GLOBAL(uint32_t, item);
        GP4_GLOBAL(uint32_t, r->edi + kItemVariable) = 0x0081d1d4;  // g_bCarSetupTrk_SetupType
        gp4::call_regs(0x00529408, *r);  // CarSetupMain_UpdateItemStates
        GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;  // g_bMenu_RedrawAllItems
        GP4_GLOBAL(uint32_t, kCaptured) = 0;
    } else {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(event, kEventLost));
    }
    r->edx = event;
}
GP4_IMPL(0x005297f7, CarSetupMain_ViewOtherTrack_HoldHandler, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{=0,1,2,2,2,5,5,6,7}, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52a1a0+0x52a29c+0x52a090+0x52a12d+0x529408+0x52a2b0; gfields={0x0082fd34:u32{=0x0084f066}}")
