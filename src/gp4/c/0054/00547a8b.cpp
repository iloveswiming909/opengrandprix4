#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPrintToTextFile = 0x007ab53c;  // g_bPrint_ToTextFile
enum { kLeave = 0, kToTextFile = 1, kPrint = 2, kPrinterSetup = 3 };

// Writes the race results to a text file.
static __declspec(noinline) void WriteRaceResultsToFile(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, kPrintToTextFile);
    const uint32_t savedFlag = r->eax;
    GP4_GLOBAL(uint8_t, kPrintToTextFile) = 0xff;
    gp4::call_regs(0x00544cdb, *r);  // ResultPrint_RaceResults
    r->eax = savedFlag;
    GP4_GLOBAL(uint8_t, kPrintToTextFile) = static_cast<uint8_t>(savedFlag);
}

// Results screen "season results", a scrolling list with one row per entry; keeps the scroll position inside the list.
// FUNCTION: GP4 0x00547a8b
void __cdecl ResultsScreen_SeasonResults(gp4::Regs* r)
{
    gp4::call_regs(0x0054857e, *r);  // Champ_CalcDriverPoints
    gp4::call_regs(0x00548bfd, *r);  // Results_BuildEntryOrder
    const uint32_t scrollList = 0x008222a4;  // g_anScrollList_SeasonResults
    const int32_t listHeight = GP4_GLOBAL(int32_t, 0x00831a7f) * 16;  // g_nResults_NumEntries, 16 pixels a row
    GP4_GLOBAL(int32_t, scrollList + 4) = listHeight;
    int32_t maxScroll = listHeight - 0xc0;
    if (maxScroll < 0) {
        maxScroll = 0;
    }
    if (GP4_GLOBAL(int32_t, scrollList) > maxScroll) {
        GP4_GLOBAL(int32_t, scrollList) = maxScroll;
    }
    r->eax = 0x320;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x0084a084;
    r->eax &= 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    for (;;) {
        gp4::call_regs(0x0053d350, *r);  // Menu_RunLoop
        const uint32_t result = r->eax & 0xffu;
        const uint32_t item = result < kPrinterSetup ? result : kPrinterSetup;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00547af0 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00547af0u));
        if (item == kLeave) {
            break;
        }
        if (item == kToTextFile) {
            WriteRaceResultsToFile(r);
        } else if (item == kPrint) {
            gp4::call_regs(0x005458f7, *r);  // ResultPrint_SeasonResultsTable
        } else {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        }
    }
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}
GP4_IMPL(0x00547a8b, ResultsScreen_SeasonResults, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+cnt_00548836+neg22_00520023; model=0x54faff+0x53d350+0x54fb87+0x544865+0x544cdb+0x5458f7; gfields={0x007ab53c:u8{=0,0xff}, 0x008222a4:i32[0..500]}")
