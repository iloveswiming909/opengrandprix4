#include <gp4/gp4.h>

#define g_wNetLink_LocalVersionWord GP4_GLOBAL(uint16_t, 0x007a93cc)
#define g_wNetLink_PartnerVersionWord GP4_GLOBAL(uint16_t, 0x007a93ce)
#define g_bQuickRace_GridPositionOtherLinkPC GP4_GLOBAL(uint8_t, 0x007a93b2)
#define g_bNetLink_PartnerCarId GP4_GLOBAL(uint8_t, 0x007a93b3)
#define DAT_007a97b2 GP4_GLOBAL(uint32_t, 0x007a97b2)
#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_wNetLink_SessionRandomId GP4_GLOBAL(uint16_t, 0x007aafd6)
#define g_bNetLink_LocalMachineRole GP4_GLOBAL(uint8_t, 0x007aafdb)
#define DAT_007ab173 GP4_GLOBAL(uint8_t, 0x007ab173)
#define g_dwOpt_PlayerFailureTypeMask GP4_GLOBAL(uint32_t, 0x007ab540)
#define g_bQuickRace_GridPosition GP4_GLOBAL(uint8_t, 0x007ab756)
#define DAT_007ab758 GP4_GLOBAL(uint8_t, 0x007ab758)
#define DAT_007ab75a GP4_GLOBAL(uint8_t, 0x007ab75a)  // this player's car id
#define g_bRaceOpt_QuickRaceDistancePercent GP4_GLOBAL(uint8_t, 0x007ab75c)
#define DAT_007ab75d GP4_GLOBAL(uint8_t, 0x007ab75d)
#define g_nGfxDetail_ActiveFrameRate GP4_GLOBAL(uint32_t, 0x007ad810)
#define g_nReplay_LengthSeconds GP4_GLOBAL(uint16_t, 0x007ad88c)
#define trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)
#define g_nGameMode GP4_GLOBAL(uint32_t, 0x007ad898)
#define g_nDifficultyLevel GP4_GLOBAL(uint16_t, 0x007ad89e)
#define g_wRaceOpt_CarPerformance GP4_GLOBAL(uint16_t, 0x007ad8a0)
#define g_wRaceDistancePercent GP4_GLOBAL(uint16_t, 0x007ad8a2)
#define g_wRaceOpt_QualiMinutes GP4_GLOBAL(uint16_t, 0x007ad8a4)
#define g_wRaceOpt_FriPractiseMinutes GP4_GLOBAL(uint16_t, 0x007ad8a6)
#define g_wRaceOpt_SatPractiseMinutes GP4_GLOBAL(uint16_t, 0x007ad8a8)
#define g_wRaceOpt_WarmupMinutes GP4_GLOBAL(uint16_t, 0x007ad8aa)
#define g_bRaceOpt_PlayerCarsOnly GP4_GLOBAL(uint8_t, 0x007ad8b2)
#define g_bRaceOpt_CustomWeather GP4_GLOBAL(uint8_t, 0x007ad8b4)
#define g_bRaceOpt_RainProbabilityPct GP4_GLOBAL(uint8_t, 0x007ad8b5)
#define g_nCfgTimeStep_fx16 GP4_GLOBAL(uint32_t, 0x007ad8b8)
#define g_abEntry_CarIdWithFlags GP4_ARRAY(const uint8_t, 0x007c2a48)
#define DAT_00822300 GP4_GLOBAL(uint32_t, 0x00822300)
#define g_anTransferProgress_DoneTotal GP4_GLOBAL(TransferProgress, 0x00828e7c)

namespace {

#pragma pack(push, 1)
struct TransferProgress {
    uint32_t Done;
    uint32_t Total;
};

// The settings block, in the transfer buffer 0x00822300. The host sends all of it; the joiner sends the first
// five bytes back.
struct SessionSettings {
    uint16_t VersionWord;
    uint8_t Unknown02;  // 0x007ab173: both machines end with the bits they have in common
    uint8_t GridPosition;
    uint8_t CarId;
    uint8_t Unknown05;  // 0x007ab758
    uint8_t QuickRaceDistancePercent;
    uint8_t Unknown07;  // 0x007ab75d
    uint32_t GameMode;
    uint16_t DifficultyLevel;
    uint16_t CarPerformance;
    uint16_t RaceDistancePercent;
    uint16_t QualiMinutes;
    uint16_t FriPractiseMinutes;
    uint16_t SatPractiseMinutes;
    uint16_t WarmupMinutes;
    uint16_t Zero1a;
    uint8_t PlayerCarsOnly;
    uint8_t CustomWeather;
    uint8_t RainProbabilityPct;
    uint32_t PlayerFailureTypeMask;
    uint32_t TrackIndex;
    uint16_t SessionRandomId;
};
#pragma pack(pop)
static_assert(sizeof(SessionSettings) == 0x29, "length the original sends");

enum : uint8_t { kHost = 0, kJoiner = 1 };
enum : uint8_t { kLinkUp = 0xff };
enum : uint8_t { kCmdReplayLength = 0x19, kCmdTransferBufBlock = 0x1a, kCmdGameDataBlock = 0x1b };
enum : uint32_t { kProgressWindow = 2, kNamesBytes = 0x32e, kOtherBytes = 0x7e };
enum : uint32_t { kJoinReplayBytes = 5, kLinkedReplaySeconds = 0x12 };
enum : int { kGridSize = 22, kEntryCount = 22, kLastCarId = 0x28, kCarIdMask = 0x3f };

#define g_Settings GP4_GLOBAL(SessionSettings, 0x00822300)

bool Failed(const gp4::Regs& r) { return (r.eflags & gp4::CF) != 0; }

// Sends length bytes from the machine with the given role to the other one, into the same address.
bool TransferBlock(gp4::Regs& r, uint8_t senderRole, uint32_t address, uint32_t length, uint8_t command) {
    r.eax = senderRole;
    r.ebx = address;
    r.ecx = length;
    r.edx = command;
    gp4::call_regs(0x0054b10c, r);  // NetLink_TransferBlock_ALdir_EBX_ECX_CF
    return !Failed(r);
}

// Sends this machine's replay length, waits for the partner's (command 0x19 stores it in the transfer buffer)
// and for the barrier.
bool ExchangeReplayLength(gp4::Regs& r) {
    DAT_007a97b2 = g_nReplay_LengthSeconds;
    r.eax = kCmdReplayLength;
    gp4::call_regs(0x0054ac8b, r);  // NetLink_SendCommand_AL
    if (Failed(r)) {
        return false;
    }
    gp4::call_regs(0x0054a2c3, r);  // NetLink_WaitReceiveAndDispatchPacket
    if (g_bNetLink_IsConnected != kLinkUp) {
        return false;
    }
    gp4::call_regs(0x0054aff0, r);  // NetLink_SyncBarrier_Cmd0D0E_CF
    return !Failed(r);
}

// Both machines take the lower of the two frame rates; the time step follows from it.
bool AgreeOnFrameRate(gp4::Regs& r) {
    DAT_00822300 = g_nGfxDetail_ActiveFrameRate;
    if (!TransferBlock(r, kHost, 0x00822300, 4, kCmdTransferBufBlock)) {
        return false;
    }
    if (g_bNetLink_LocalMachineRole == kJoiner) {
        const uint32_t hostRate = DAT_00822300;
        const uint32_t ownRate = g_nGfxDetail_ActiveFrameRate;
        g_nGfxDetail_ActiveFrameRate = hostRate < ownRate ? hostRate : ownRate;
    }
    if (!TransferBlock(r, kJoiner, 0x007ad810, 4, kCmdGameDataBlock)) {
        return false;
    }
    r.eax = g_nGfxDetail_ActiveFrameRate;
    gp4::call_regs(0x004126e2, r);  // Math_Reciprocal16_Rounded
    g_nCfgTimeStep_fx16 = r.eax;
    return true;
}

// The joiner sets 18 seconds and the host takes the joiner's value, then the replay buffer is rebuilt.
bool AgreeOnReplayLength(gp4::Regs& r) {
    if (!ExchangeReplayLength(r)) {
        return false;
    }
    if (g_bNetLink_LocalMachineRole == kJoiner) {
        g_nReplay_LengthSeconds = kLinkedReplaySeconds;
    }
    if (!ExchangeReplayLength(r)) {
        return false;
    }
    if (g_bNetLink_LocalMachineRole != kJoiner) {
        g_nReplay_LengthSeconds = static_cast<uint16_t>(DAT_00822300);
    }
    gp4::Regs scratch = r;
    gp4::call_regs(0x00537508, scratch);  // ReplaySnap_ReallocBufferAndInitLayout
    return true;
}

void PackSettings() {
    SessionSettings& s = g_Settings;
    s.VersionWord = g_wNetLink_LocalVersionWord;
    s.Unknown02 = DAT_007ab173;
    s.GridPosition = g_bQuickRace_GridPosition;
    s.CarId = DAT_007ab75a;
    s.Unknown05 = DAT_007ab758;
    s.QuickRaceDistancePercent = g_bRaceOpt_QuickRaceDistancePercent;
    s.Unknown07 = DAT_007ab75d;
    s.GameMode = g_nGameMode;
    s.DifficultyLevel = g_nDifficultyLevel;
    s.CarPerformance = g_wRaceOpt_CarPerformance;
    s.RaceDistancePercent = g_wRaceDistancePercent;
    s.QualiMinutes = g_wRaceOpt_QualiMinutes;
    s.FriPractiseMinutes = g_wRaceOpt_FriPractiseMinutes;
    s.SatPractiseMinutes = g_wRaceOpt_SatPractiseMinutes;
    s.WarmupMinutes = g_wRaceOpt_WarmupMinutes;
    s.Zero1a = 0;
    s.PlayerCarsOnly = g_bRaceOpt_PlayerCarsOnly;
    s.CustomWeather = g_bRaceOpt_CustomWeather;
    s.RainProbabilityPct = g_bRaceOpt_RainProbabilityPct;
    s.PlayerFailureTypeMask = g_dwOpt_PlayerFailureTypeMask;
    s.TrackIndex = trackIndex;
    s.SessionRandomId = g_wNetLink_SessionRandomId;
}

bool IsCarEntered(uint8_t carId) {
    for (int i = 0; i < kEntryCount; ++i) {
        if ((g_abEntry_CarIdWithFlags[i] & kCarIdMask) == carId) {
            return true;
        }
    }
    return false;
}

// The joiner's car when it is not the host's, else the next entered car that is not (upwards, then downwards).
uint8_t PickOtherCar(uint8_t hostCar, uint8_t ownCar) {
    uint8_t car = ownCar;
    uint8_t step = 1;
    while (car == hostCar) {
        do {
            car = static_cast<uint8_t>(car + step);
            if (car > kLastCarId || car < 1) {
                step = static_cast<uint8_t>(-step);
                car = static_cast<uint8_t>(car + 2 * step);
            }
        } while (!IsCarEntered(car));
    }
    return car;
}

// The joiner takes the host's settings, moves its grid position and car away from the host's, and leaves its
// own version word, mask, grid position and car in the block for the way back.
void TakeHostSettings() {
    SessionSettings& s = g_Settings;
    g_wNetLink_PartnerVersionWord = s.VersionWord;
    s.VersionWord = g_wNetLink_LocalVersionWord;

    DAT_007ab173 = static_cast<uint8_t>(DAT_007ab173 & s.Unknown02);
    s.Unknown02 = DAT_007ab173;

    const uint8_t hostGrid = s.GridPosition;
    uint8_t ownGrid = g_bQuickRace_GridPosition;
    if (ownGrid == hostGrid) {
        ++ownGrid;
        if (ownGrid > kGridSize) {
            ownGrid = static_cast<uint8_t>(ownGrid - 2);
        }
    }
    g_bQuickRace_GridPosition = ownGrid;
    g_bQuickRace_GridPositionOtherLinkPC = hostGrid;
    s.GridPosition = ownGrid;

    const uint8_t hostCar = s.CarId;
    const uint8_t ownCar = PickOtherCar(hostCar, DAT_007ab75a);
    g_bNetLink_PartnerCarId = hostCar;
    DAT_007ab75a = ownCar;
    s.CarId = ownCar;

    DAT_007ab758 = s.Unknown05;
    g_bRaceOpt_QuickRaceDistancePercent = s.QuickRaceDistancePercent;
    DAT_007ab75d = s.Unknown07;
    g_nGameMode = s.GameMode;
    g_nDifficultyLevel = s.DifficultyLevel;
    g_wRaceOpt_CarPerformance = s.CarPerformance;
    g_wRaceDistancePercent = s.RaceDistancePercent;
    g_wRaceOpt_QualiMinutes = s.QualiMinutes;
    g_wRaceOpt_FriPractiseMinutes = s.FriPractiseMinutes;
    g_wRaceOpt_SatPractiseMinutes = s.SatPractiseMinutes;
    g_wRaceOpt_WarmupMinutes = s.WarmupMinutes;
    g_bRaceOpt_PlayerCarsOnly = s.PlayerCarsOnly;
    g_bRaceOpt_CustomWeather = s.CustomWeather;
    g_bRaceOpt_RainProbabilityPct = s.RainProbabilityPct;
    g_dwOpt_PlayerFailureTypeMask = s.PlayerFailureTypeMask;
    trackIndex = s.TrackIndex;
    g_wNetLink_SessionRandomId = s.SessionRandomId;
}

void TakeJoinerReply() {
    const SessionSettings& s = g_Settings;
    g_wNetLink_PartnerVersionWord = s.VersionWord;
    DAT_007ab173 = s.Unknown02;
    g_bQuickRace_GridPositionOtherLinkPC = s.GridPosition;
    g_bNetLink_PartnerCarId = s.CarId;
}

bool ExchangeRaceSettings(gp4::Regs& r) {
    PackSettings();
    if (!TransferBlock(r, kHost, 0x00822300, sizeof(SessionSettings), kCmdTransferBufBlock)) {
        return false;
    }
    if (g_bNetLink_LocalMachineRole == kJoiner) {
        TakeHostSettings();
    }
    if (!TransferBlock(r, kJoiner, 0x00822300, kJoinReplayBytes, kCmdTransferBufBlock)) {
        return false;
    }
    if (g_bNetLink_LocalMachineRole == kHost) {
        TakeJoinerReply();
    }
    return true;
}

// Stops at the first step that loses the link.
void Negotiate(gp4::Regs& r) {
    gp4::call_regs(0x0054b686, r);  // NetLink_SendBlock66d8be_HostToJoiner_CF
    if (Failed(r)) {
        return;
    }
    gp4::call_regs(0x0054b6a0, r);  // NetLink_SendJoyAxisPollMask_Cmd16_CF
    if (Failed(r)) {
        return;
    }
    if (!AgreeOnFrameRate(r) || !AgreeOnReplayLength(r) || !ExchangeRaceSettings(r)) {
        return;
    }
    gp4::call_regs(0x0054ad7f, r);  // NetLink_SendHumanCarFlagsAndWait
    gp4::call_regs(0x0054b57c, r);  // NetLink_ExchangeDriverAndTeamNames_CF
    if (Failed(r)) {
        return;
    }
    gp4::call_regs(0x0052b8b8, r);  // ControlSet_NetExchangeActive_A
    gp4::call_regs(0x0052b8eb, r);  // ControlSet_NetExchangeActive_B
}

}  // namespace

// The handshake right after two machines connect, behind a progress window: frame rate, replay length, race
// settings, human car marks, names and control sets. The caller compares the version words afterwards. The
// registers are what closing the window leaves.
// Checked with the window and link routines as callee models (model=), the link up on entry. Not covered: a send
// that finds the link already down (0x0054b2c5, 0x0054b30f) and a car search that goes below car 1 (0x0054b479).
// Name: provisional (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054b212
void __cdecl NetLink_NegotiateSessionSettings(gp4::Regs* r) {
    g_anTransferProgress_DoneTotal.Done = 0;
    g_anTransferProgress_DoneTotal.Total = 2 * kNamesBytes + kOtherBytes;
    r->esi = 0x00828e7c;
    r->eax = kProgressWindow;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    Negotiate(*r);
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}
GP4_IMPL(0x0054b212, NetLink_NegotiateSessionSettings, "regs() -> (eax, ecx, edx); model=0x54faff+0x54fb87+0x54a2c3+0x54aff0+0x54b10c; globals=fuzz:i32+layout=state_0054b978+mode_007aafd3+ptr_0054b5f0+pool_005389b9; gfields={0x007aafd3:u8{=0xff}, 0x007aafdb:u8{=0,1}, 0x007ab1a0:u8{=0,0xff}, 0x007aafd9:u8{=0,0xff}, 0x00b1c8c8:u32{=1}, 0x007ab4b8:u32{=1}, 0x007aafd0:u8[0..7], 0x007a93c8:u32, 0x007a93cc:u16, 0x007ab173:u8, 0x007ab548*36:u8, 0x007ab756:u8{=1,0xa,0x16}, 0x007ab758:u8, 0x007ab75a:u8{=1,5,0x28}, 0x007ab75c:u8, 0x007ab75d:u8, 0x007ad810:u32{=0,0x19,0x3c,0x0a000010,0x16000000}, 0x007ad88c:u16{=0x12,0x1e,0x3c}, 0x007ad89e:u16, 0x007ad8a0*6/2:u16, 0x007ad8b2:u8, 0x007ad8b4:u8, 0x007ad8b5:u8, 0x007aafd6:u16, 0x007c2a48*22:u8{=0,3,0x83,0xc3,5,0x85}, 0x007c2a5d:u8{=3,0xc3}, 0x00822260:ptr[0x400]:bytes, 0x0082fcb0:u32{=0xa06100,0xa06500,0xa06600}, 0x007c2b3c*203/4:u32}; maxinsn=300000")
