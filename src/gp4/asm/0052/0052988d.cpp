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

static const uint32_t kLevelAndFlags = 0x0081d1fb;  // g_bCarSetupEdit_LevelAndFlags

static __declspec(noinline) void Redraw(gp4::Regs* r)
{
    gp4::call_regs(0x00529ad4, *r);  // CarSetupAdv_ApplyLevelLayout
    gp4::call_regs(0x00527f81, *r);  // MenuScreen_DrawBackground
    gp4::call_regs(0x0053cd0f, *r);  // Menu_DrawWholeMenu
    gp4::call_regs(0x00549d12, *r);  // MenuScreen_PumpMsg404AndInvalidateCursorBg
}

// Button of the advanced car set-up menu: while it is held down, the menu shows the set-up of the other track.
// FUNCTION: GP4 0x0052988d
void __cdecl CarSetupAdv_ViewOtherTrack_HoldHandler(gp4::Regs* r)
{
    const uint32_t event = r->edx;
    if (event == kEventPressed) {
        const uint32_t eax = r->eax;
        const uint8_t level = GP4_GLOBAL(uint8_t, kLevelAndFlags);
        r->eax = level;
        gp4::call_regs(0x0052a1a0, *r);  // MenuSync_CheckEntry
        GP4_GLOBAL(uint8_t, kOtherTrack) = 0xff;
        gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
        GP4_GLOBAL(uint8_t, kLevelAndFlags) |= level;
        r->eax = eax;
        GP4_GLOBAL(uint32_t, FindItem(r, 5) + kItemVariable) = 0x0081d1dc;  // g_nCarSetup_OtherTrackIndex
        Redraw(r);
    } else if (event == kEventReleased || event == kEventLost) {
        GP4_GLOBAL(uint8_t, kOtherTrack) = 0;
        gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
        GP4_GLOBAL(uint32_t, FindItem(r, 5) + kItemVariable) = 0x007ad894;  // trackIndex
        Redraw(r);
        GP4_GLOBAL(uint32_t, kCaptured) = 0;
    } else {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(event, kEventLost));
    }
    r->edx = event;
}
GP4_IMPL(0x0052988d, CarSetupAdv_ViewOtherTrack_HoldHandler, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{=0,1,2,2,2,5,5,6,7}, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+trk_007ad894+ramp_0081d1f2+ent_0052a0ec; model=0x503460+0x52a1a0+0x529ad4+0x527f81+0x53cd0f+0x549d12; gfields={0x007c2f28:u32{=0,1,2,21}, 0x007ad894:u32{=0,1,16}, 0x0081d1dc:u32{=0,2,16}, 0x0081d1e0:u32{=0,1,2}, 0x0081d1d4:u8{=0,1,2}, 0x0081d1e8:u8{=0,1,0xff}, 0x0081d1ea:u8{=0,1}, 0x0082fd34:u32{=0x0084f066}}")
