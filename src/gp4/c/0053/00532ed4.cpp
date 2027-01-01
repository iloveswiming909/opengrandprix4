#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kAccept = 0, kLeave = 1, kDifficulty = 2 };
static const uint32_t kNumAids = 9;
static const uint32_t kAidItemBits = 0x00827fb0;  // g_dwDrvAid_MenuItemBits, one mask per menu line
static const uint32_t kAllowedMask = 0x00827fd4;  // g_dwDrvAidsMenu_AllowedMask
static const uint32_t kEditBits = 0x00827fd8;     // g_dwDrvAidsMenu_EditBits
static const uint32_t kOldBits = 0x00827fdc;      // the choice before the menu; 0x00532f96 takes only the changes
static const uint32_t kSelectedAids = 0x007ad892;  // g_wDrvAid_UserSelectedMask

// The menu lines to lock: the aids that the difficulty level does not allow, and the difficulty item while it is switched
// off or a link is up.
static uint32_t LockedItems(uint32_t allowed)
{
    uint32_t locked = 0xff8;
    uint32_t item = 8;
    for (uint32_t i = 0; i < kNumAids; ++i, item <<= 1) {
        if (GP4_GLOBAL(uint32_t, kAidItemBits + i * 4) & allowed) {
            locked &= ~item;
        }
    }
    if (!(GP4_GLOBAL(uint32_t, 0x007a9100) & 4)) {  // g_dwOptionsMenu_EnabledItemMask
        locked |= 4;
    }
    if (GP4_GLOBAL(uint8_t, 0x007aafd3) != 0) {  // g_bNetLink_IsConnected
        locked |= 4;
    }
    return locked;
}

// Tells the 3D menu scene about the new menu; the registers are kept (pushal/popal).
static __declspec(noinline) void NotifyScene(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x00502ec0, saved);
    r->eflags = saved.eflags;
}

// Driving aids menu: the player switches the aids that the difficulty level allows.
// FUNCTION: GP4 0x00532ed4
void __cdecl Menu_Op54_RunDrivingAidsMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    for (;;) {
        r->eax = 0x302;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        const uint32_t level = GP4_GLOBAL(uint16_t, 0x007ad89e);                  // g_nDifficultyLevel
        const uint32_t allowed = GP4_GLOBAL(uint16_t, 0x007a8dc0 + level * 2);  // g_awDrvAid_AllowedMaskByDifficulty
        GP4_GLOBAL(uint32_t, kAllowedMask) = allowed;
        const uint32_t selected = GP4_GLOBAL(uint16_t, kSelectedAids) & allowed;
        GP4_GLOBAL(uint32_t, kEditBits) = selected;
        GP4_GLOBAL(uint32_t, kOldBits) = selected;
        r->eax = LockedItems(allowed);
        r->esi = 0x008449d1;
        gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
        NotifyScene(r);
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (r->eax < kDifficulty) {
            break;
        }
        gp4::call_regs(0x00533201, *r);  // Menu_Op5A_RunDifficultyMenu
    }
    if (r->eax == kAccept) {
        gp4::call_regs(0x00532f96, *r);  // takes the changed bits over and leaves the busy section
        return;
    }
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x00532ed4, Menu_Op54_RunDrivingAidsMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54acd3+0x53c8af+0x54ad3c+0x533201; gfields={0x0066b110:u32{=0,1}, 0x0066b194:u32{=0,1}, 0x0066b1a0:u32{=0}, 0x007ad89e:u16[0..4], 0x007ad892:u16, 0x007a9100:u32{=0,4,0xffffffff}, 0x007aafd3:u8{=0,0xff}}")
