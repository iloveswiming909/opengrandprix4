#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;  // g_bNetLink_IsConnected
static const uint32_t kPopupDepth = 0x0082fd6c;    // g_bMenu_PopupNestDepth

// Icon bar handler of the "release control" button. Event edx = 1 (shown) clears the item's bit 7; event 5 (clicked)
// hands the control to the other machine, unless a popup, a busy section or a local dialog is open. Returns edx = 0.
// FUNCTION: GP4 0x0054ea22
void __cdecl IconBar_Handler1_ReleaseControl(gp4::Regs* r)
{
    const uint8_t connected = GP4_GLOBAL(uint8_t, kIsConnected);
    if (connected != 0xff) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(connected, 0xffu));
        r->edx = 0;
        return;
    }
    if (r->edx == 1) {
        const uint8_t itemFlags = GP4_GLOBAL(uint8_t, r->esi + 0x1f) & 0x7f;
        GP4_GLOBAL(uint8_t, r->esi + 0x1f) = itemFlags;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(itemFlags));
        r->edx = 0;
        return;
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->edx, 5u));
    if (r->edx != 5) {
        return;
    }
    const uint8_t depth = GP4_GLOBAL(uint8_t, kPopupDepth);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(depth, 0u));
    if (depth != 0) {
        return;
    }
    const uint8_t hasControl = GP4_GLOBAL(uint8_t, 0x007ab1a0);  // g_bNetLink_ThisMachineHasControl
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(hasControl, 0xffu));
    if (hasControl != 0xff) {
        return;
    }
    const uint8_t busyDepth = GP4_GLOBAL(uint8_t, 0x007aafda);  // g_bNetLink_BusySectionDepth
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(busyDepth, 0u));
    if (busyDepth != 0) {
        return;
    }
    const uint8_t dialogActive = GP4_GLOBAL(uint8_t, 0x007aafe0);  // g_bNetLink_LocalDialogActive
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(dialogActive, 0xffu));
    if (dialogActive == 0xff) {
        return;
    }
    const uint32_t event = r->edx;
    GP4_GLOBAL(uint8_t, kPopupDepth) += 1;
    gp4::call_regs(0x0054adb1, *r);  // NetLink_PassControlToOtherMachine_CF
    const uint8_t before = GP4_GLOBAL(uint8_t, kPopupDepth);
    GP4_GLOBAL(uint8_t, kPopupDepth) = before - 1;
    r->eflags = gp4::flags::merge(r->eflags, (gp4::flags::sub8(before, 1u) & ~gp4::flags::CF) | (r->eflags & gp4::flags::CF));
    r->edx = event;
}
GP4_IMPL(0x0054ea22, IconBar_Handler1_ReleaseControl, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{=1,5,5,5,0,2}, esi:ptr[0x40]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54adb1; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x0082fd6c:u8{=0,0,0,1}, 0x007ab1a0:u8{=0xff,0xff,0xff,0}, 0x007aafda:u8{=0,0,0,1}, 0x007aafe0:u8{=0,0,0,0xff}}")
