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

// Results screen "points of this race, constructors".
// FUNCTION: GP4 0x0054830d
void __cdecl ResultsScreen_ConstructorRacePoints(gp4::Regs* r)
{
    r->eax = 0x2e0;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x005488ca, *r);  // Results_CalcTeamRacePoints
    r->esi = 0x0084a7e0;
    r->eax &= 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    for (;;) {
        gp4::call_regs(0x0053d350, *r);  // Menu_RunLoop
        const uint32_t result = r->eax & 0xffu;
        const uint32_t item = result < kPrinterSetup ? result : kPrinterSetup;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00548344 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00548344u));
        if (item == kLeave) {
            break;
        }
        if (item == kToTextFile) {
            WriteRaceResultsToFile(r);
        } else if (item == kPrint) {
            gp4::call_regs(0x00545571, *r);  // ResultPrint_ConstructorRacePoints
        } else {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        }
    }
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}
GP4_IMPL(0x0054830d, ResultsScreen_ConstructorRacePoints, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+order_00532396+pairs_005487cb; model=0x54faff+0x53d350+0x54fb87+0x544865+0x544cdb+0x545571; gfields={0x007ab53c:u8{=0,0xff}}")
