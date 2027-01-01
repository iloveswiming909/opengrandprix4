#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kWindow = 0x00830854;       // g_anMemXfer_ProgressWindowDef
static const uint32_t kBar = 0x00830844;          // g_anMemXfer_ProgressBarDef: done, total
static const uint32_t kChunkCount = 0x00830838;   // g_nMemXfer_ChunkCount

static __declspec(noinline) void Open(gp4::Regs* r, uint32_t window, uint8_t type)
{
    r->esi = window;
    r->eax = (r->eax & 0xffffff00u) | type;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
}

static __declspec(noinline) void SetBar(gp4::Regs* r, uint32_t done, uint32_t total)
{
    r->esi = kBar;
    GP4_GLOBAL(uint32_t, kBar) = done;
    r->eax = total;
    GP4_GLOBAL(uint32_t, kBar + 4) = total;
}

static __declspec(noinline) void CloseWindows(gp4::Regs* r)
{
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}

// Sends the track file to the other players, with a progress window. The bar is always drawn with nothing done.
// FUNCTION: GP4 0x00541760
void __cdecl MemBlockXfer_SendTrackBufWithProgress_Unreferenced(gp4::Regs* r)
{
    r->eax = 0;
    r->ecx = GP4_GLOBAL(uint32_t, 0x00829290);  // g_dwTrackFile_SizeBytes
    gp4::call_regs(0x00541830, *r);  // MemBlockXfer_Init_EAXblock_ECXsize
    Open(r, kWindow, 1);
    SetBar(r, 0, GP4_GLOBAL(uint32_t, kChunkCount));
    Open(r, kBar, 2);
    do {
        gp4::call_regs(0x00541864, *r);  // MemBlockXfer_SendNextChunk
        SetBar(r, 0, GP4_GLOBAL(uint32_t, kChunkCount));
        gp4::call_regs(0x0054fdde, *r);  // ProgressWin_RefreshGuiAndBar
        gp4::call_regs(0x005418b0, *r);  // MemBlockXfer_PollSend_CFmore
    } while (r->eflags & gp4::flags::CF);
    CloseWindows(r);
}
GP4_IMPL(0x00541760, MemBlockXfer_SendTrackBufWithProgress_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54faff+0x541864+0x54fdde+0x5418b0+0x54fb87; gfields={0x00829290:u32[0..0x80000]}")
