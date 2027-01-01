#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kTextBuffer = 0x00823300;  // g_abTextScratchB
enum { kCredits = 0, kUtilities = 1, kRecords = 2, kPerformance = 3, kLeave = 4, kVersion = 0x66 };

static __declspec(noinline) void SelectBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

static __declspec(noinline) void RunMenu(gp4::Regs* r, uint32_t menu)
{
    r->esi = menu;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}

static __declspec(noinline) void AppendText(gp4::Regs* r, uint32_t text)
{
    r->esi = text;
    gp4::call_regs(0x0054d798, *r);  // Text_AppendTextById_ESI_EDI
}

// Gives the text to the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void ShowText(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {kTextBuffer};
    gp4::call_regs_stdcall(0x004fd5f0, saved, args);
    r->eflags = saved.eflags;
}

static void RunCreditsPage(gp4::Regs* r)
{
    SelectBackground(r, 0x2d3);
    r->edi = kTextBuffer;
    AppendText(r, 0x446);
    r->eax = kVersion;
    r->ebx &= 0xffff00ffu;  // bh: no padding
    r->edx = 2;             // decimals: version 1.02
    gp4::call_regs(0x0054db64, *r);  // NumText_FormatIntWithDecimals_EAX_EDI_EDX
    GP4_GLOBAL(uint8_t, r->edi) = ' ';
    ++r->edi;
    AppendText(r, 5);
    ShowText(r);
    SelectBackground(r, 0x31f);
    RunMenu(r, 0x0081e2c5);
}

// Information menu: credits, utilities, records and the performance review.
// FUNCTION: GP4 0x00532fe3
void __cdecl Menu_Op57_RunInfoMenu(gp4::Regs* r)
{
    for (;;) {
        SelectBackground(r, 0x326);
        RunMenu(r, 0x00844ce3);
        const uint32_t item = r->eax < kLeave ? r->eax : kLeave;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x0053300c + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x0053300cu));
        if (item == kLeave) {
            return;
        }
        if (item == kCredits) {
            RunCreditsPage(r);
        } else if (item == kUtilities) {
            gp4::call_regs(0x0053310d, *r);  // Menu_Utilities_RunMenu
        } else if (item == kRecords) {
            gp4::call_regs(0x0054f784, *r);  // RecordsMenu_Run
        } else {
            gp4::call_regs(0x0053309c, *r);  // Menu_ReviewPerformance_RunInBusySection
        }
    }
}
GP4_IMPL(0x00532fe3, Menu_Op57_RunInfoMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+script_0054d798; model=0x53c8af+0x4fd5f0+0x53310d+0x54f784+0x53309c")
