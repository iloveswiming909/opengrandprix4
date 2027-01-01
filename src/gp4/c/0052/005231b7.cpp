#include <gp4/gp4.h>
#include <gp4/flags.h>

// Starts the animation scripts for the session type; the registers are kept (pushal/popal).
static __declspec(noinline) void RestartScripts(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    saved.eax = (saved.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x007c2ea9);  // sessionType
    gp4::call_regs(0x004e4ee0, saved);
    gp4::call_regs(0x004e50a0, saved);
    gp4::call_regs(0x004e5050, saved);
    r->eflags = saved.eflags;
}

// Goes on with a session from a saved game. It starts paused.
// FUNCTION: GP4 0x005231b7
void __cdecl Session_ResumeLoadedSavegame(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x00679b4e) = 0xff;  // g_bSession_PausedFlag
    gp4::call_regs(0x0050ea5b, *r);          // TyreMarks_RebuildAllSegRecordsAndResetWindows
    gp4::call_regs(0x005142b4, *r);          // HudText_SetDefaultColours
    gp4::call_regs(0x00441a5c, *r);          // SegMarks_RestoreFinishFlagAndFlagPosts_AfterStateLoad
    gp4::call_regs(0x00520190, *r);          // DrvAid_ApplyBestLineRenderFlag
    RestartScripts(r);
    GP4_GLOBAL(uint32_t, 0x00645950) = 1;  // currentView
    r->eax = 1;
    gp4::call_regs(0x00510309, *r);  // ViewCtx_StoreLiveToSlot
    gp4::call_regs(0x00523247, *r);  // Session_RunAllViewsAndRenderFirstFrame
}
GP4_IMPL(0x005231b7, Session_ResumeLoadedSavegame, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50ea5b+0x5142b4+0x441a5c+0x520190+0x4e4ee0+0x4e50a0+0x4e5050+0x523247; gfields={0x007c2ea9:u8}")
