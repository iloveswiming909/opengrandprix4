#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kLeave = 0, kPrint = 1, kPrinterSetup = 2 };
static const uint32_t kNumCars = 22;

// Size of the chart's table: one row of car positions per lap, and the start.
static uint32_t ChartTableBytes()
{
    return (GP4_GLOBAL(uint16_t, 0x007c2e96) + 1u) * kNumCars;  // g_wRace_TotalLaps
}

static __declspec(noinline) void PrintChart(gp4::Regs* r)
{
    gp4::call_regs(0x0054999c, *r);  // LapChartPrint_PrintChart
}

static __declspec(noinline) void RefuseTextFile(gp4::Regs* r)
{
    gp4::call_regs(0x005449f2, *r);  // PrintFile_ShowCannotPrintGraphicsMsg
}

// Lap chart screen: builds the chart in a temporary buffer and shows it until the player leaves; the chart can be
// printed, but not to a text file.
// FUNCTION: GP4 0x00548c57
void __cdecl LapChartScreen_Run(gp4::Regs* r)
{
    r->eax = 0x2e2;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->eax = ChartTableBytes();
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) {
        return;
    }
    GP4_GLOBAL(uint32_t, 0x00831b61) = r->eax;  // g_dwLapChart_RowLapPosBufPtr
    gp4::call_regs(0x00549106, *r);             // LapChart_BuildChartData
    for (;;) {
        r->esi = 0x0084b262;             // g_abLapChartMenu_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax < kPrinterSetup ? r->eax : kPrinterSetup;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00548c9c + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00548c9cu));
        if (item == kLeave) {
            break;
        }
        if (item == kPrinterSetup) {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        } else if (GP4_GLOBAL(uint8_t, 0x007ab53c) != 0) {  // g_bPrint_ToTextFile
            RefuseTextFile(r);
        } else {
            PrintChart(r);
        }
    }
    r->eax = ChartTableBytes();
    gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
}
GP4_IMPL(0x00548c57, LapChartScreen_Run, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=drv_005117d3+texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x53c8af+0x53c8c8+0x549d26+0x544865+0x5449f2+0x54999c; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8, 0x007c2e96:u16{=0,1,2,3,5,12}, 0x007ab53c:u8{=0,0xff}, 0x007ad8b2:u8{=0,1,1}}")
