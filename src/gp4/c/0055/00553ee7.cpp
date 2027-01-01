#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kAbsCoordMode = 0x00852c38;  // g_bTrackBuild_AbsCoordMode
static const uint32_t kSessionType = 0x007c2ea9;   // sessionType
enum { kSessionDuringBuild = 0x44 };

// Builds the track and the race state for a session, with a fixed seed for the random numbers; the session type is a
// practice type meanwhile.
// FUNCTION: GP4 0x00553ee7
void __cdecl PrepareRaceSession(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kAbsCoordMode) = 0;
    r->eax = static_cast<uint32_t>(static_cast<int32_t>(GP4_GLOBAL(int8_t, kAbsCoordMode)));
    gp4::call_regs(0x00408095, *r);  // CarWall_SetUseSegLineAnglesFlag_AL
    gp4::call_regs(0x0051fcc6, *r);  // Sim_ApplyTimeStepAndAnimSteps
    gp4::call_regs(0x00553ec4, *r);  // TrackBuild_ClearSessionWorkAreas
    gp4::call_regs(0x00401586, *r);  // Rand_SaveStateToBackup
    gp4::call_regs(0x00401530, *r);  // Rand2_SeedFromFixedSeed
    const uint32_t savedType = (r->eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, kSessionType);
    r->eax = savedType;
    GP4_GLOBAL(uint8_t, kSessionType) = kSessionDuringBuild;
    gp4::call_regs(0x00553db1, *r);  // TrackData_UnpackFromRawFileBuffer
    gp4::call_regs(0x00553f72, *r);  // InitialiseRaceSession
    r->eax = savedType;
    GP4_GLOBAL(uint8_t, kSessionType) = static_cast<uint8_t>(savedType);
    gp4::call_regs(0x004015b1, *r);  // Rand_RestoreStateFromBackup
}
GP4_IMPL(0x00553ee7, PrepareRaceSession, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x408095+0x51fcc6+0x553ec4+0x401586+0x401530+0x553db1+0x553f72+0x4015b1; gfields={0x007c2ea9:u8}")
