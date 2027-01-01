#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kForeground = 0x008312cc;  // g_nDatalogging_ForegroundLap, -1 = none
static const uint32_t kBackground = 0x008312d0;  // g_nDatalogging_BackgroundLap, -1 = none
static const uint32_t kCopy = 0x00831383;        // g_dwDatalogGraph_BgLapCopyPtr
static const uint32_t kCopySize = 0x00831387;    // g_dwDatalogGraph_BgLapCopySize
static const uint32_t kViewX = 0x008310c0;       // g_nDatalogGraph_ViewStartX: start, width, whole width
static const uint32_t kViewY = 0x008310cc;       // g_nDatalogGraph_ViewStartY: start, height, whole height
enum { kSampleBytes = 0x1b, kHeaderBytes = 0x20, kMinSamples = 0x100, kGraphHeight = 0x67b23a, kNoZoom = 0x4000 };
enum { kMenuPrinterSetup = 1, kMenuPrint = 2 };

struct LapEntry {  // g_abDatalogging_LapDir_40x0x20
    uint32_t samples;
    uint16_t length;
    uint8_t rest[0x1a];
};

static __declspec(noinline) const LapEntry& Lap(int32_t number)
{
    return GP4_ARRAY(LapEntry, 0x00830bb4)[number];
}

static __declspec(noinline) void FillWorkspace(gp4::Regs* r)
{
    gp4::call_regs(0x00541fad, *r);  // Datalogging_FillWorkspaceWith01
}

static __declspec(noinline) void SetBackground(gp4::Regs* r, uint32_t bitmap)
{
    r->eax = bitmap;
    gp4::call_regs(0x0053e626, *r);  // MenuBg_SetBitmapNo_EAX
}

// Loads a lap into the work memory; nothing to do without one. Returns false when that failed.
static __declspec(noinline) bool LoadLap(gp4::Regs* r, int32_t number)
{
    r->eax = number;
    if (number < 0) return true;
    gp4::call_regs(0x00537fb6, *r);  // Datalogging_LoadLapToWorkspace_EAX_CF
    return !(r->eflags & gp4::flags::CF);
}

// Loads the lap of the background and moves it to memory of its own.
static bool LoadBackgroundLap(gp4::Regs* r)
{
    if (GP4_GLOBAL(int32_t, kBackground) < 0) return true;
    if (!LoadLap(r, GP4_GLOBAL(int32_t, kBackground))) return false;
    r->eax = Lap(GP4_GLOBAL(int32_t, kBackground)).samples * kSampleBytes + kHeaderBytes;
    GP4_GLOBAL(uint32_t, kCopySize) = r->eax;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) return false;
    GP4_GLOBAL(uint32_t, kCopy) = r->eax;
    const uint8_t* from = &GP4_GLOBAL(uint8_t, GP4_GLOBAL(uint32_t, 0x006975cc));  // g_dwDatalog_WorkspPtr
    uint8_t* to = &GP4_GLOBAL(uint8_t, GP4_GLOBAL(uint32_t, kCopy));
    const uint32_t size = GP4_GLOBAL(uint32_t, kCopySize);
    for (uint32_t i = 0; i < size; ++i)
        to[i] = from[i];
    return true;
}

static __declspec(noinline) uint32_t LongerLap(uint32_t length, int32_t number)
{
    if (number < 0) return length;
    const uint32_t other = Lap(number).length;
    return other > length ? other : length;
}

// The view shows the longer of both laps; a view for the same length stays as the player left it.
static void ResetView(gp4::Regs* r)
{
    uint32_t width = LongerLap(0, GP4_GLOBAL(int32_t, kForeground));
    width = LongerLap(width, GP4_GLOBAL(int32_t, kBackground));
    if (width < kMinSamples) width = kMinSamples;
    r->eax = width;
    r->edi = kViewX;
    if (GP4_GLOBAL(uint32_t, kViewX + 4) == width) return;
    GP4_GLOBAL(uint32_t, kViewX) = 0;
    GP4_GLOBAL(uint32_t, kViewX + 4) = width;
    GP4_GLOBAL(uint32_t, kViewX + 8) = width;
    r->edi = kViewY;
    GP4_GLOBAL(uint32_t, kViewY) = 0;
    GP4_GLOBAL(uint32_t, kViewY + 4) = kGraphHeight;
    GP4_GLOBAL(uint32_t, kViewY + 8) = kGraphHeight;
    GP4_GLOBAL(uint32_t, 0x0083137b) = kNoZoom;  // g_nDatalogGraph_ZoomFactorX
    GP4_GLOBAL(uint32_t, 0x0083137f) = kNoZoom;  // g_nDatalogGraph_ZoomFactorY
    gp4::call_regs(0x005426d3, *r);  // DatalogGraph_SetZoomRectToPlotArea
}

static __declspec(noinline) void ShowCannotPrint(gp4::Regs* r)
{
    gp4::call_regs(0x005449f2, *r);  // PrintFile_ShowCannotPrintGraphicsMsg
}

static __declspec(noinline) void PrintGraph(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) != 0) {  // g_bPrint_ToTextFile
        ShowCannotPrint(r);
        return;
    }
    gp4::call_regs(0x00543c1f, *r);  // PerfPrint_PrintGraphPage
}

static void RunMenu(gp4::Regs* r)
{
    do {
        r->esi = 0x00846640;  // g_abDatalogGraph_Menu_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (r->eax == kMenuPrinterSetup) {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
            r->eax = kMenuPrinterSetup;
        } else if (r->eax == kMenuPrint) {
            PrintGraph(r);
            r->eax = kMenuPrint;
        }
    } while (r->eax != 0);
}

static void ShowGraph(gp4::Regs* r)
{
    ResetView(r);
    GP4_GLOBAL(uint8_t, 0x008312d4) = GP4_GLOBAL(int32_t, kForeground) != -1 ? 0xff : 0;  // g_bDatalogGraph_ShowForeground
    GP4_GLOBAL(uint8_t, 0x008312d5) = GP4_GLOBAL(int32_t, kBackground) != -1 ? 0xff : 0;  // g_bDatalogGraph_ShowBackground
    gp4::cdecl_<0x004fe490, void>();
    RunMenu(r);
    gp4::cdecl_<0x004fe2e0, void>();
    GP4_GLOBAL(uint8_t, 0x008310b7) = 0;  // g_bDatalogGraph_MapDrawnOnce
}

// Shows the recorded data of one or two laps as graphs.
// FUNCTION: GP4 0x005424e8
void __cdecl DatalogGraph_RunGraphScreen(gp4::Regs* r)
{
    if (GP4_GLOBAL(int32_t, kForeground) == -1 && GP4_GLOBAL(int32_t, kBackground) == -1) {
        r->esi = 0x00831417;  // g_anDatalogMsg_NoLapsToGraph_MsgBoxDef
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        return;
    }
    gp4::call_regs(0x0054a224, *r);  // Gfx2D_RemovedRetStub_54a224
    SetBackground(r, 0xffffffff);
    r->eax = 0x2108;
    gp4::call_regs(0x00549d26, *r);  // MenuScreen_FillWithColor_EAX
    gp4::call_regs(0x0054a223, *r);  // Gfx2D_RemovedRetStub_54a223
    FillWorkspace(r);
    if (LoadBackgroundLap(r)) {
        FillWorkspace(r);
        if (LoadLap(r, GP4_GLOBAL(int32_t, kForeground))) ShowGraph(r);
    }
    if (GP4_GLOBAL(uint32_t, kCopy) != 0) {
        r->eax = GP4_GLOBAL(uint32_t, kCopySize);
        gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
        GP4_GLOBAL(uint32_t, kCopy) = 0;
    }
    r->ecx = 1;
    gp4::call_regs(0x00549d12, *r);  // MenuScreen_PumpMsg404AndInvalidateCursorBg
    SetBackground(r, 0xffffffff);
}
GP4_IMPL(0x005424e8, DatalogGraph_RunGraphScreen, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8c8+0x53e626+0x549d26+0x541fad+0x537fb6+0x538a77+0x5426d3+0x4fe490+0x53c8af+0x544865+0x5449f2+0x543c1f+0x4fe2e0+0x538a24+0x549d12; gfields={0x008312cc:u32{=0,1,1,0xffffffff}, 0x008312d0:u32{=0,1,0,0xffffffff}, 0x00830bb4:u32{=0,1,20}, 0x00830bd4:u32{=2,40}, 0x00830bb8:u16{=0x50,0x300}, 0x00830bd8:u16{=0x100,0x200,0x400}, 0x008310c4:u32{=0x100,0x300,0x400}, 0x006975cc:u32{=0x00a20000}, 0x00831383:u32{=0}}")
