#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kConnected = 0x007aafd3;   // g_bNetLink_IsConnected
static const uint32_t kHasControl = 0x007ab1a0;  // g_bNetLink_ThisMachineHasControl
static const uint32_t kRole = 0x007aafdb;          // g_bNetLink_LocalMachineRole_0Host_1Join
static const uint32_t kControlBefore = 0x0082fd6f;  // g_bNetLink_XferSavedControl
static const uint32_t kMenu = 0x0084582e;           // g_abLinkDriverSelectWhoMenu_Def
enum { kTextThisMachine = 0xe0, kTextOtherMachine = 0xe1, kItemTextOffset = 0x12 };

// Leaves the flags of its comparison, which the caller returns with.
static bool IsConnected(gp4::Regs* r)
{
    const uint32_t connected = GP4_GLOBAL(uint8_t, kConnected);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(connected, 0xffu));
    return connected == 0xff;
}

// Puts "this machine" and "other machine" on the two lines, the host always first.
static void SetMenuTexts(gp4::Regs* r)
{
    r->eax = kTextThisMachine;
    r->edx = kTextOtherMachine;
    if (GP4_GLOBAL(uint8_t, kRole) != 0) {
        r->eax = kTextOtherMachine;
        r->edx = kTextThisMachine;
    }
    const uint32_t firstItem = GP4_GLOBAL(uint32_t, GP4_GLOBAL(uint32_t, kMenu));
    GP4_GLOBAL(uint32_t, firstItem + kItemTextOffset) = r->eax;
    const uint32_t secondItem = GP4_GLOBAL(uint32_t, firstItem);
    GP4_GLOBAL(uint32_t, secondItem + kItemTextOffset) = r->edx;
}

static __declspec(noinline) void PassControl(gp4::Regs* r)
{
    gp4::call_regs(0x0054adb1, *r);  // NetLink_PassControlToOtherMachine_CF
}

// Driver selection over a link: asks whose drivers to choose, gives that machine the control for the selection and takes
// it back, until the player leaves or the link is lost.
// FUNCTION: GP4 0x0052cbef
void __cdecl DriverSelect_RunLinked_ChooseMachineLoop(gp4::Regs* r)
{
    while (IsConnected(r)) {
        gp4::call_regs(0x0054aff0, *r);  // NetLink_SyncBarrier_Cmd0D0E_CF
        gp4::call_regs(0x0054ad7f, *r);  // NetLink_SendHumanCarFlagsAndWait
        if (!IsConnected(r)) {
            return;
        }
        SetMenuTexts(r);
        r->eax = 0x2fd;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        r->esi = kMenu;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (!IsConnected(r)) {
            return;
        }
        if ((r->eax & 0xffu) == 0) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(0u, 0u));
            return;
        }
        const uint32_t machine = (r->eax - 1) & 0xffu;
        r->eax = (r->eax & 0xffffff00u) | machine;
        const uint8_t control = GP4_GLOBAL(uint8_t, kHasControl);
        GP4_GLOBAL(uint8_t, kControlBefore) = control;
        const bool chooseHere = machine == GP4_GLOBAL(uint8_t, kRole);
        if (chooseHere != (GP4_GLOBAL(uint8_t, kHasControl) == 0xff)) {
            PassControl(r);
            if (r->eflags & gp4::flags::CF) {
                return;
            }
        }
        gp4::call_regs(0x0052ccae, *r);  // Menu_RunDriverSelect
        const uint32_t controlBefore = GP4_GLOBAL(uint8_t, kControlBefore);
        r->eax = (r->eax & 0xffffff00u) | controlBefore;
        if (controlBefore != GP4_GLOBAL(uint8_t, kHasControl)) {
            PassControl(r);
        }
    }
}
GP4_IMPL(0x0052cbef, DriverSelect_RunLinked_ChooseMachineLoop, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54aff0+0x54ad7f+0x53c8af+0x54adb1+0x52ccae; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007ab1a0:u8{=0,0xff}, 0x007aafdb:u8{=0,1}}")
