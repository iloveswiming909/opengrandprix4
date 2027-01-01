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

// Receives the track file from the host, with a progress window. Only the first drawing shows how much has arrived; after
// that the original uses the counter of the sending side.
// FUNCTION: GP4 0x005417c5
void __cdecl MemBlockXfer_ReceiveWithProgress_Unreferenced(gp4::Regs* r)
{
    Open(r, kWindow, 1);
    // g_nMemXfer_RecvChunksDone, g_nMemXfer_RecvChunkCountExpected
    SetBar(r, GP4_GLOBAL(uint32_t, 0x00830828), GP4_GLOBAL(uint32_t, 0x00830824));
    Open(r, kBar, 2);
    do {
        SetBar(r, 0, GP4_GLOBAL(uint32_t, kChunkCount));
        gp4::call_regs(0x0054fdde, *r);  // ProgressWin_RefreshGuiAndBar
        gp4::call_regs(0x005418dd, *r);  // MemBlockXfer_PollReceive_CFmore
    } while (r->eflags & gp4::flags::CF);
    CloseWindows(r);
}
GP4_IMPL(0x005417c5, MemBlockXfer_ReceiveWithProgress_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54faff+0x54fdde+0x5418dd+0x54fb87; gfields={0x00830828:u32[0..100], 0x00830824:u32[0..100]}")
