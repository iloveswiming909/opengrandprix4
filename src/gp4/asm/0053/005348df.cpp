#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDevice = 0x0082816c;    // g_nJoyCal_CurrentDevice
static const uint32_t kPollMask = 0x007a93c8;  // g_dwJoyAxis_PollMask
static const uint32_t kMenu = 0x008522a9;
enum { kHeadItems = 3, kChooserItems = 22, kAxisItems = 6, kItemValue = 0xe, kItemIndex = 0x26 };

static __declspec(noinline) uint32_t NextItem(uint32_t item) { return GP4_GLOBAL(uint32_t, item); }

// Points the items of the menu at the assignments and the axes of the device.
static void ConnectItems()
{
    const bool first = GP4_GLOBAL(uint32_t, kDevice) == 0;
    const uint32_t assignments = first ? 0x00828237 : 0x0082824d;
    const uint32_t axes = first ? 0x008281d4 : 0x008281ec;  // g_anJoyCal_SmoothedAxis_12
    uint32_t item = kMenu;
    for (int i = 0; i < kHeadItems; ++i)
        item = NextItem(item);
    for (int i = 0; i < kChooserItems; ++i, item = NextItem(item))
        GP4_GLOBAL(uint32_t, item + kItemIndex) = GP4_ARRAY(uint8_t, assignments)[i];
    for (int i = 0; i < kAxisItems; ++i, item = NextItem(item))
        GP4_GLOBAL(uint32_t, item + kItemValue) = axes + 4 * i;
}

// The menu that assigns the axes and buttons of the game controller eax (0 or 1).
// FUNCTION: GP4 0x005348df
void __cdecl ControlsMenu_RunAxisOrButtonChooser_EAXdev(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, kDevice) = r->eax;
    GP4_GLOBAL(uint32_t, kPollMask) = r->eax == 0 ? 0x3f : 0xfc0;
    const uint32_t mask[1] = {GP4_GLOBAL(uint32_t, kPollMask)};
    gp4::call_regs_stdcall(0x00534056, *r, mask);  // JoyCal_ResetSmoothingAndMinMax_StdMask
    ConnectItems();
    gp4::call_regs(0x005349aa, *r);  // ControlsMenu_AxisChooser_PerFrameUpdate
    r->esi = 0x9fa + GP4_GLOBAL(uint32_t, kDevice);
    gp4::call_regs(0x0054d1ad, *r);  // Text_GetPtrById_ESI
    r->edi = 0x00823300;  // g_abTextScratchB
    gp4::call_regs(0x0054d7c0, *r);  // Text_AppendStringWithCtrlCodes_ESI_EDI
    gp4::stdcall_<0x004fde20, void>(GP4_GLOBAL(uint32_t, kDevice));
    gp4::stdcall_<0x00503630, void>(static_cast<uint32_t>(GP4_GLOBAL(uint8_t, 0x00828234)));
    r->esi = kMenu;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}
GP4_IMPL(0x005348df, ControlsMenu_RunAxisOrButtonChooser_EAXdev, "regs(eax:u32{=0,1}, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x534056+0x5349aa+0x54d1ad+0x54d7c0+0x4fde20+0x503630+0x53c8af")
