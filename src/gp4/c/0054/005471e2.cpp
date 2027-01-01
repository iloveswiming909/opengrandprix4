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

// Whether a human player has just set a new lap record of this track, as flags. The original makes this test, but both
// results lead to the same place, so only its flags are left.
static uint32_t NewLapRecordFlags(uint32_t numHumans, uint32_t numOthers)
{
    if (numHumans > 1) {
        return gp4::flags::sub32(numHumans, 1u);
    }
    if (numOthers > 1) {
        return gp4::flags::sub32(numOthers, 1u);
    }
    const uint32_t distance = GP4_GLOBAL(uint16_t, 0x007ad8a2);  // g_wRaceDistancePercent
    if (distance < 100) {
        return gp4::flags::sub16(distance, 100u);
    }
    const uint32_t track = 0x007ab760 + GP4_GLOBAL(uint32_t, 0x007ad894) * 0xe8;  // trackIndex
    const uint32_t fastestLap = GP4_GLOBAL(uint32_t, 0x007c2f24);                 // g_dwSession_FastestRaceLapMs
    const uint32_t record = GP4_GLOBAL(uint32_t, track + 0x54);
    if (fastestLap >= record) {
        return gp4::flags::sub32(fastestLap, record);
    }
    return gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x008222ee), 0xffu);  // g_bResults_FastestLapIsPlayer
}

// Results screen "circuit records".
// FUNCTION: GP4 0x005471e2
void __cdecl ResultsScreen_CircuitRecords(gp4::Regs* r)
{
    gp4::call_regs(0x0052ceef, *r);  // Entry_CountPlayerCars_RetEAX_EDX
    r->eflags = gp4::flags::merge(r->eflags, NewLapRecordFlags(r->eax, r->edx));
    r->eax = 0x2f1;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x0084a950;
    r->eax &= 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    for (;;) {
        gp4::call_regs(0x0053d350, *r);  // Menu_RunLoop
        const uint32_t result = r->eax & 0xffu;
        const uint32_t item = result < kPrinterSetup ? result : kPrinterSetup;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00547254 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00547254u));
        if (item == kLeave) {
            break;
        }
        if (item == kToTextFile) {
            WriteRaceResultsToFile(r);
        } else if (item == kPrint) {
            gp4::call_regs(0x005451f4, *r);  // ResultPrint_CircuitRecords
        } else {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        }
    }
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}
GP4_IMPL(0x005471e2, ResultsScreen_CircuitRecords, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54faff+0x53d350+0x54fb87+0x544865+0x544cdb+0x5451f4; gfields={0x007ab53c:u8{=0,0xff}, 0x007ad8a2:u16{=0,0x63,0x64,0x64}, 0x007ad894:u32[0..16], 0x008222ee:u8{=0,0xff}, 0x007c2f24:u32{=0,1,0x7fffffff}, 0x007ab7b4*0xe8/17:u32{=0,1,0x11111,0xffffffff}, 0x007c2a48*1/22:u8{=1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,0x41,0x81,0xc1}}")
