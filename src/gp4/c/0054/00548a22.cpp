#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kLeave = 0, kToTextFile = 1, kPrint = 2, kPrinterSetup = 3, kDriveAgain = 4 };
static const uint32_t kPrintToTextFile = 0x007ab53c;  // g_bPrint_ToTextFile
static const uint32_t kScrollList = 0x008222c8;       // g_anScrollList_QualiQuicklaps

static __declspec(noinline) void PrintResult(gp4::Regs* r)
{
    gp4::call_regs(0x00544bc6, *r);  // ResultPrint_QuicklapsResult
}

static void WriteResultToFile(gp4::Regs* r)
{
    const uint8_t savedFlag = GP4_GLOBAL(uint8_t, kPrintToTextFile);
    r->eax = (r->eax & 0xffffff00u) | savedFlag;
    GP4_GLOBAL(uint8_t, kPrintToTextFile) = 0xff;
    PrintResult(r);
    GP4_GLOBAL(uint8_t, kPrintToTextFile) = savedFlag;
}

// Gives the results to the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void ShowResults(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x004ff220, saved);
    r->eflags = saved.eflags;
}

// Results screen of the quick laps mode, a scrolling list with one row per player. Returns 1 in eax to drive again, 0 to
// leave.
// FUNCTION: GP4 0x00548a22
void __cdecl ResultsMenu_Op30_QuicklapsResults_RetEAX(gp4::Regs* r)
{
    for (;;) {
        r->eax = 0x2fa;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x00548b68, *r);  // Results_SortEntriesByQualiBestLap
        gp4::call_regs(0x00548eba, *r);  // Results_SetNumRowsToPlayerCount
        r->eax <<= 4;                    // 16 pixels a row
        GP4_GLOBAL(uint32_t, kScrollList + 4) = r->eax;
        GP4_GLOBAL(uint32_t, kScrollList) = 0;
        ShowResults(r);
        r->esi = 0x0084c0c8;             // g_abQuicklapsResultsScreen_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t result = r->eax & 0xffu;
        const uint32_t item = result < kDriveAgain ? result : kDriveAgain;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00548a70 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00548a70u));
        if (item == kLeave) {
            r->eax = 0;
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
            return;
        }
        if (item == kDriveAgain) {
            r->eax = 1;
            return;
        }
        if (item == kToTextFile) {
            WriteResultToFile(r);
        } else if (item == kPrint) {
            PrintResult(r);
        } else {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        }
    }
}
GP4_IMPL(0x00548a22, ResultsMenu_Op30_QuicklapsResults_RetEAX, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+neg22_00520023+sort_00548b68+drv_005117d3; model=0x4ff220+0x53c8af+0x544bc6+0x544865; gfields={0x007ab53c:u8{=0,0xff}}")
