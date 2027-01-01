#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kBuffer = 0x006975c8;        // g_dwReplaySnap_ExtBufferPtr
static const uint32_t kBufferSize = 0x006b35ec;    // g_dwReplaySnap_ExtBufferSize
static const uint32_t kStoredLaps = 0x007a9124;    // g_nHotLap_StoredLapCount
static const uint32_t kStoredBackup = 0x007a9150;  // g_nHotLap_StoredLapCountBackup
static const uint32_t kLastLap = 0x007a9140;       // g_nHotLap_LastDoneLapNumber
static const uint32_t kPlayerCar = 0x0066d820;     // playerDynamicData
enum { kOpChooseLap = 0x32, kOpAlloc = 0x74, kOpFree = 0x75, kSizeExtra = 0x2c, kSizeHeader = 0x20 };

static __declspec(noinline) void Command(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

static __declspec(noinline) void RestoreStoredLaps()
{
    GP4_GLOBAL(uint32_t, kStoredLaps) = GP4_GLOBAL(uint32_t, kStoredBackup);
}

static __declspec(noinline) void SaveLap(gp4::Regs* r)
{
    gp4::call_regs(0x00512fd1, *r);  // HotLap_PackAndRunSaveDialog
}

static __declspec(noinline) void LoadLiveState(gp4::Regs* r)
{
    gp4::call_regs(0x00520dd8, *r);  // ReplaySnap_LoadAllSlotsFromExtBuffer
}

// The menu of the laps; true when the player wants to save one.
static bool ChooseLap(gp4::Regs* r)
{
    RestoreStoredLaps();
    Command(r, kOpChooseLap);
    return r->eax == 0;
}

// Brings the replay to the selected lap. Returns false when that is not possible.
static bool GoToSelectedLap(gp4::Regs* r)
{
    const int32_t last = GP4_GLOBAL(int32_t, kLastLap);
    const int32_t selected = GP4_GLOBAL(int32_t, 0x007a93ac);  // g_nHotLap_SelectedLapNumber
    if (last == selected) return true;
    if (last > selected) {
        GP4_GLOBAL(uint32_t, 0x00679b44) = 0;  // g_nReplaySnap_SelectedCategory
        gp4::call_regs(0x005241f6, *r);  // Replay_StartFromSelectedCategory_NoLiveBackup
        gp4::call_regs(0x0052068a, *r);  // HotLap_ResetLapMarkersAndCategory1
    }
    gp4::call_regs(0x00513022, *r);  // HotLap_ResimulateToSelectedLap_CF
    return !(r->eflags & gp4::flags::CF);
}

// Lets the player save laps of the session as hot laps. The state of the session is kept in a buffer meanwhile; without
// memory for it nothing happens.
// FUNCTION: GP4 0x00513112
void __cdecl HotLap_RunSaveFromSession(gp4::Regs* r)
{
    const uint32_t slots = GP4_GLOBAL(uint32_t, 0x007a8e20) + 1;  // g_nReplaySnap_TotalSlotCount
    r->ecx = slots;
    r->ebx = kSizeHeader;
    // g_dwReplaySnap_SlotSizeBytes
    GP4_GLOBAL(uint32_t, kBufferSize) = GP4_GLOBAL(uint32_t, 0x007a8e24) * slots + kSizeExtra + kSizeHeader;
    r->edx = GP4_GLOBAL(uint32_t, kBufferSize);
    r->eax = r->edx;
    Command(r, kOpAlloc);
    GP4_GLOBAL(uint32_t, kBuffer) = r->eax;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
    if (r->eax == 0) return;
    GP4_GLOBAL(uint32_t, kStoredBackup) = GP4_GLOBAL(uint32_t, kStoredLaps);
    if (GP4_GLOBAL(uint32_t, kPlayerCar) != 0) {
        GP4_GLOBAL(uint8_t, 0x007c2e72) = 0xff;  // g_bSave_IsHotLapFile
        if (ChooseLap(r) && GP4_GLOBAL(int32_t, kLastLap) >= 2 && GP4_GLOBAL(int32_t, kStoredLaps) >= 1 &&
            GP4_GLOBAL(uint32_t, kPlayerCar) != 0) {
            gp4::call_regs(0x00520d54, *r);  // ReplaySnap_SaveAllSlotsToExtBuffer
            do {
                if (GoToSelectedLap(r)) SaveLap(r);
                else LoadLiveState(r);
            } while (ChooseLap(r));
            LoadLiveState(r);
            gp4::call_regs(0x00520d28, *r);  // ReplaySnap_RestoreSessionResultsBackup
        }
    }
    RestoreStoredLaps();
    GP4_GLOBAL(uint8_t, 0x007c2e72) = 0;  // g_bSave_IsHotLapFile
    r->edx = GP4_GLOBAL(uint32_t, kBuffer);
    Command(r, kOpFree);
    GP4_GLOBAL(uint32_t, kBuffer) = 0;
}
GP4_IMPL(0x00513112, HotLap_RunSaveFromSession, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x533653+0x53367c+0x532a1f+0x520d54+0x5241f6+0x52068a+0x513022+0x520dd8+0x512fd1+0x520d28; gfields={0x007a8e20:u32[0..40], 0x007a8e24:u32[0..0x8000], 0x007a9124:u32{=0,1,2,5}, 0x007a9140:u32{=1,2,3,4}, 0x0066d820:u32{=0x0066fef0,0x0066fef0,0x0066fef0,0}}")
