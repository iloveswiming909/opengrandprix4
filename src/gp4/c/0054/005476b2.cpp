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

// Passes the starting order to the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void ShowStartingOrder(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {0x007c31f2};  // g_abGrid_StartOrder_22
    gp4::call_regs_stdcall(0x004ff710, saved, args);
    r->eflags = saved.eflags;
}

// Results screen "starting grid", scrolled to the first human driver when only their names are shown.
// FUNCTION: GP4 0x005476b2
void __cdecl ResultsScreen_StartingGrid(gp4::Regs* r)
{
    gp4::call_regs(0x005484a8, *r);  // Results_SetNamesOnlyForHumans
    gp4::call_regs(0x00547786, *r);  // Grid_ChooseQualiDoneLayout
    r->eax = 0x2f7;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x00548e66, *r);  // Results_SetNumRowsForRace
    const uint32_t kNumCars = 22;
    const uint32_t kHumanMask = 0xc0;
    int32_t scrollX = 0;
    if (GP4_GLOBAL(uint8_t, 0x00831a97) != 0) {  // g_bResults_NamesOnlyForHumans
        uint32_t slot = 0;
        while (!(GP4_GLOBAL(uint8_t, 0x007c31f2 + slot) & kHumanMask)) {  // g_abGrid_StartOrder_22
            if (++slot == kNumCars) {
                slot = 0;
                break;
            }
        }
        scrollX = GP4_GLOBAL(int32_t, 0x00831ad9 + slot * 4);  // g_anGrid_SlotXOffset_22
        r->eax = scrollX;
    }
    GP4_GLOBAL(int32_t, 0x00822298) = scrollX;  // g_nGrid_ScrollX
    GP4_GLOBAL(int32_t, 0x0082229c) = 0xd7a;    // g_nGrid_ScrollMax
    ShowStartingOrder(r);
    r->esi = 0x00849e60;
    r->eax &= 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    for (;;) {
        gp4::call_regs(0x0053d350, *r);  // Menu_RunLoop
        const uint32_t result = r->eax & 0xffu;
        const uint32_t item = result < kPrinterSetup ? result : kPrinterSetup;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00547748 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00547748u));
        if (item == kLeave) {
            break;
        }
        if (item == kToTextFile) {
            WriteRaceResultsToFile(r);
        } else if (item == kPrint) {
            gp4::call_regs(0x00544a3f, *r);  // ResultPrint_StartingGrid
        } else {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        }
    }
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}
GP4_IMPL(0x005476b2, ResultsScreen_StartingGrid, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+drv_005117d3+drv2_00547786+tabs_0043ced2; model=0x54faff+0x53d350+0x54fb87+0x544865+0x544cdb+0x544a3f; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x007ab53c:u8{=0,0xff}, 0x007c31f2*1/22:u8{=1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0x41}, 0x00831ad9*4/22:i32[0..3450]}")
