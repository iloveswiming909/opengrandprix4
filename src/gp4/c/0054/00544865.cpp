#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kPrinterSetup = 2 };
static const uint32_t kWmSysCommand = 0x112;
static const uint32_t kScMinimize = 0xf020;
static const uint32_t kScRestore = 0xf120;

// Posts a system command to the game's window and pumps the messages; the registers are kept (pushal/popal).
static __declspec(noinline) void PostWindowCommand(gp4::Regs* r, uint32_t command)
{
    gp4::Regs saved = *r;
    const uint32_t args[4] = {GP4_GLOBAL(uint32_t, 0x00b1c7f0), kWmSysCommand, command, 0};
    gp4::call_regs_stdcall(0x0046ae90, saved, args);  // Win_PostMessageAndPump_RetResult
    r->eflags = saved.eflags;
}

// Printer menu, inside a busy section. The printer set-up item minimises the game and opens the system's dialog, then
// the menu goes on; any other result leaves it.
// FUNCTION: GP4 0x00544865
void __cdecl PrinterMenu_RunPrintSetup(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    r->esi = 0x0084c711;  // g_abPrinterMenu_Def
    r->eax &= 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    for (;;) {
        gp4::call_regs(0x0053d350, *r);  // Menu_RunLoop
        const uint32_t result = r->eax;
        gp4::call_regs(0x00507ad0, *r);
        r->eax = result;
        if (result != kPrinterSetup) {
            break;
        }
        gp4::call_regs(0x0054ff2b, *r);  // WinStack_SuspendTop
        PostWindowCommand(r, kScMinimize);
        gp4::call_regs(0x0050a1a0, *r);  // Win_ShowSystemCursorForDialog
        gp4::call_regs(0x00508370, *r);  // printer set-up dialog
        gp4::call_regs(0x0050a230, *r);  // Win_HideSystemCursorAfterDialog
        PostWindowCommand(r, kScRestore);
        gp4::call_regs(0x0054ff55, *r);  // WinStack_ResumeTopAndRedrawAll
        r->eax = kPrinterSetup;
    }
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x00544865, PrinterMenu_RunPrintSetup, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+lang_005448eb+d3ddev_00a6c0fc; model=0x54acd3+0x54faff+0x53d350+0x54ff2b+0x46ae90+0x508370+0x54ff55+0x54fb87+0x54ad3c; gfields={0x00a6c0fc:nptr[16]:com=IDirect3DDevice8, 0x00abc148:u32{=0,1}, 0x00a6fe68:u32{=0,1}, 0x00b1c888:u32{=0,0x400000}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x0083157c:u32{=0,1}, 0x007ab538:u32{=0,1,2,3}, 0x00838766*4/4:ptr[0x20]:{0:u32{=0x20345047}, 4:u32{=0x6e697250}, 8:u32{=0x20726574}, 0xc:u8{=0x30,0x31}}, 0x00b1bf8c:nptr[0x20]:{0:u32{=0x20345047}, 4:u32{=0x6e697250}, 8:u32{=0x20726574}, 0xc:u8{=0x30,0x31}}, 0x00b1bfac:nptr[0x10]:bytes}")
