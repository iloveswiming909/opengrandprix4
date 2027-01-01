#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kControl = 0x0081d611;       // the control for the second axis pair member
static const uint32_t kOtherControl = 0x0081d610;  // the control for the first one
static const uint32_t kOldControl = 0x00828234;
enum { kModeChoose = 2, kModeRedraw = 5 };

static uint32_t WithLowByte(uint32_t value, uint32_t low)
{
    return (value & 0xffffff00u) | low;
}

// Lets the player choose in the 3D menu; the registers are kept (pushal/popal). Returns false when the choice was cancelled.
static __declspec(noinline) bool ChooseDevice(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x0052d617, saved);  // MenuChoice_BeginForItem_ESI
    gp4::call_regs(0x0052d66f, saved);  // MenuChoice_RemovedLoopStub
    gp4::call_regs(0x0052d670, saved);  // MenuChoice_TakeGuiValueAndSetVar
    gp4::call_regs(0x0052d6d0, saved);  // MenuChoice_End_RedrawAllWindows
    r->eflags = saved.eflags;
    return GP4_GLOBAL(uint8_t, 0x0081e4e7) == 0;  // g_bMenuChoice_Cancelled
}

// Reads the chosen device: 0 is the keyboard, anything else a game controller, whose axis or button is chosen next.
static void TakeDevice(gp4::Regs* r)
{
    gp4::call_regs(0x00539944, *r);  // MenuItem_GetVarUnsigned_EBX_RetEAX
    if (r->eax == 0) {
        GP4_GLOBAL(uint8_t, kControl) = 1;
        return;
    }
    GP4_GLOBAL(uint8_t, kOldControl) = GP4_GLOBAL(uint8_t, kControl);
    const uint32_t device = r->eax - 1;
    const uint32_t control = GP4_GLOBAL(uint8_t, kControl);
    const uint32_t other = GP4_GLOBAL(uint8_t, kOtherControl);
    r->edx = WithLowByte(r->edx, control);
    r->eax = WithLowByte(device, other);
    gp4::call_regs(0x0052bd00, *r);  // ControlCode_IsAnalogAxis_AL_CF
    // An axis of the other control may be used twice, a button may not.
    const uint32_t inUse = (r->eflags & gp4::flags::CF) ? other : control;
    r->edx = (r->edx & 0xffff00ffu) | inUse << 8;
    r->eax = device;
    r->ebx = 0;
    gp4::call_regs(0x0052bf0f, *r);  // ControlsMenu_LockChoicesInUse_EAX_EBX_DX
    gp4::call_regs(0x005348df, *r);  // ControlsMenu_RunAxisOrButtonChooser_EAXdev
    if (r->eax == 0) {
        r->edx = WithLowByte(r->edx, GP4_GLOBAL(uint8_t, kOldControl));
        GP4_GLOBAL(uint8_t, kControl) = static_cast<uint8_t>(r->edx);
    }
}

// Handler of the menu item "the second axis pair member" in the advanced controls menu (edx = what the menu asks for).
// FUNCTION: GP4 0x0052c065
void __cdecl FUN_0052c065(gp4::Regs* r)
{
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->edx, static_cast<uint32_t>(kModeChoose)));
    if (r->edx != kModeChoose) {
        return;
    }
    if (ChooseDevice(r)) {
        TakeDevice(r);
    }
    gp4::call_regs(0x0052bae5, *r);  // ControlsMenu_RefreshAdvancedItems
    r->edx = kModeRedraw;
}
GP4_IMPL(0x0052c065, FUN_0052c065, "regs(eax:u32, ebx:ptr[8]:{0:u32{=0,1,2,3,4}, 4:u32}, ecx:u32, edx:u32{=2,2,2,2,2,2,2,0,1,3,5}, esi:ptr[0x40]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+set_0081d60f+keys_0052bf0f; model=0x52d617+0x52d670+0x52d6d0+0x5348df+0x52bae5; gfields={0x0081d610:u8{=1,2,0x10,0x20,0x3f}, 0x0081d611:u8{=1,2,0x10,0x20,0x3f}}")
