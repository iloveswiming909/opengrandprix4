#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kLapsTrack = 0x00830bb0;  // g_nDatalogging_LapsTrackIndex
static const uint32_t kLapList = 0x00830b00;    // g_anDatalogMenu_LapList
enum { kLeave = 0, kLoad = 1, kSave = 2, kRemove = 3, kRemoveAll = 4, kGraph = 5 };

// Gives the lap list to the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void ShowLapList(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    const uint32_t args[2] = {GP4_GLOBAL(uint32_t, kLapList + 4), kLapList + 12};
    gp4::call_regs_stdcall(0x004fe110, saved, args);
    r->eflags = saved.eflags;
}

static __declspec(noinline) void ShowMenuBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

// Menu of the recorded laps (data logging): load, save, remove, show the graphs. Laps of another track are removed first.
// FUNCTION: GP4 0x00541fc0
void __cdecl DatalogMenu_RunLapListMenu(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint32_t, 0x007ad894);  // trackIndex
    if (r->eax != GP4_GLOBAL(uint32_t, kLapsTrack)) {
        GP4_GLOBAL(uint32_t, kLapsTrack) = r->eax;
        gp4::call_regs(0x00541f89, *r);  // Datalogging_RemoveAllLaps
    }
    GP4_GLOBAL(uint8_t, 0x008310b4) = 0;   // g_bDatalogMenu_SortMode
    gp4::call_regs(0x005420a8, *r);        // DatalogMenu_RebuildLapList
    GP4_GLOBAL(uint32_t, 0x008310c4) = 0;  // g_nDatalogGraph_ViewWidthX
    for (;;) {
        ShowLapList(r);
        ShowMenuBackground(r, 0x30a);
        r->esi = 0x00845c70;                                         // g_abDatalogMenu_LapListMenu_Def
        r->eax = GP4_GLOBAL(uint8_t, 0x00829ba3) == 0 ? 0x3ffe : 0;  // g_bDatalogging_StorageMode
        gp4::call_regs(0x0053e4db, *r);                              // Menu_SetItemsLockedByMask32_ESI_EAX
        gp4::call_regs(0x0053c8af, *r);                              // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax < kGraph ? r->eax : kGraph;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x0054204c + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x0054204cu));
        if (item == kLeave) {
            return;
        }
        if (item == kLoad) {
            gp4::call_regs(0x0054232c, *r);  // DatalogMenu_LoadLapFromFile
        } else if (item == kSave) {
            gp4::call_regs(0x00542412, *r);  // DatalogMenu_SaveSelectedLapToFile
        } else if (item == kRemove) {
            ShowMenuBackground(r, 0x309);
            gp4::call_regs(0x005422a0, *r);  // DatalogMenu_RemoveSelectedLap
        } else if (item == kRemoveAll) {
            ShowMenuBackground(r, 0x309);
            gp4::call_regs(0x005422fe, *r);  // DatalogMenu_RemoveAllLapsAsk
        } else {
            gp4::call_regs(0x005424e8, *r);  // DatalogGraph_RunGraphScreen
        }
    }
}
GP4_IMPL(0x00541fc0, DatalogMenu_RunLapListMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+dlog_00537f02+sort_00542224+sortkeys_005421e5+recs_005438a0+cur_00543942+dl_005420a8; model=0x4fe110+0x53c8af+0x54232c+0x542412+0x5422a0+0x5422fe+0x5424e8; gfields={0x00830bb0:u32[0..3], 0x007ad894:u32[0..3], 0x00829ba3:u8{=0,1}}")
