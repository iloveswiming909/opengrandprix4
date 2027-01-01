#include <gp4/gp4.h>
#include <gp4/flags.h>

// Input of one frame: the controls of the player's car, the driving aid keys and the recording for replays.
// FUNCTION: GP4 0x00523573
void __cdecl Session_FrameInputAndControls(gp4::Regs* r)
{
    gp4::call_regs(0x0051d7e2, *r);  // Input_ReapplyControlSetsAtSessionStartTime
    gp4::call_regs(0x00520505, *r);  // ReplaySnap_StorePendingSessionStartSnapshot
    gp4::call_regs(0x005209e6, *r);  // ReplaySnap_UpdateSaveTriggers
    gp4::call_regs(0x0051d509, *r);  // Input_BuildControlBits_KeysAndJoy
    gp4::call_regs(0x0051d856, *r);  // Input_UpdatePlayerCarControls
    gp4::call_regs(0x0052244b, *r);  // RaceKeys_HandleDrivingAidToggles
    const uint32_t flags = r->eflags;
    gp4::call_regs(0x005207a9, *r);  // ReplayInput_RecordPlayerCarToRing
    r->eflags = flags;
    if (!(flags & gp4::flags::CF)) {
        gp4::call_regs(0x00520948, *r);  // HotLapInput_RecordPlayerCar_CF
    }
}
GP4_IMPL(0x00523573, Session_FrameInputAndControls, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51d7e2+0x520505+0x5209e6+0x51d509+0x51d856+0x52244b+0x5207a9+0x520948")
