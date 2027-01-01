#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPaused = 0x00679b4e;  // g_bSession_PausedFlag
enum { kCarFlags = 0x7b, kSessionRace = 0x80 };

static __declspec(noinline) bool IsInPitService(gp4::Regs* r)
{
    gp4::call_regs(0x004081e6, *r);  // Car_IsInPitServiceState3_CF
    return (r->eflags & gp4::flags::CF) != 0;
}

// The registers are kept (pushal/popal).
static __declspec(noinline) void ResetSceneScripts(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x004e5050, saved);
    r->eflags = saved.eflags;
}

// Goes on with a session after the escape menu. It stays paused, except in practice and qualifying without a linked
// machine while the car in view stands in its pit.
// FUNCTION: GP4 0x00523202
void __cdecl Session_ResumeAfterEscMenu(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kPaused) = 0xff;
    gp4::call_regs(0x0050ea5b, *r);  // TyreMarks_RebuildAllSegRecordsAndResetWindows
    if (GP4_GLOBAL(uint8_t, 0x007aafd4) == 0 && GP4_GLOBAL(uint8_t, 0x007c2ea9) != kSessionRace) {  // driverStatusEnabled, sessionType
        r->esi = GP4_GLOBAL(uint32_t, 0x00679d30);  // g_dwView_FocusCarPtr
        if ((GP4_GLOBAL(uint8_t, r->esi + kCarFlags) & 0x40) != 0 && IsInPitService(r)) {
            GP4_GLOBAL(uint8_t, kPaused) = 0;
        }
    }
    ResetSceneScripts(r);
    gp4::call_regs(0x00523247, *r);  // Session_RunAllViewsAndRenderFirstFrame
}
GP4_IMPL(0x00523202, Session_ResumeAfterEscMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50ea5b+0x4e5050+0x523247; gfields={0x007aafd4:u8{=0,0,0xff}, 0x007c2ea9:u8{=0,1,2,0x80}, 0x00679d30:ptr[0x41c]:{0x7b:u8{=0,0x40,0x40,0xff}, 0xe4:u8{=2,3,3}, 0x25f:u8{=0,0,8,0xf7}}}")
