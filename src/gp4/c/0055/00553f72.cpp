#include <gp4/gp4.h>
#include <gp4/flags.h>

extern "C" void __cdecl __debugbreak(void);

// Fixed header of the track data (the list of ListCount12 entries and the segment command stream follow).
#pragma pack(push, 1)
struct TrackDataHeader_00553f72 {
    uint16_t Heading00;
    uint16_t Gradient02;
    int16_t StartX04;
    int16_t StartHeight06;
    int16_t StartZ08;
    uint16_t Width0a;
    uint16_t PoleSide0c;
    uint16_t Flags0e;       // bit 1: the pit lane is on the other side
    uint16_t Word10;
    uint16_t ListCount12;
};
#pragma pack(pop)
static_assert(sizeof(TrackDataHeader_00553f72) == 0x14, "layout");

#define G8(address) GP4_GLOBAL(uint8_t, address)
#define G16(address) GP4_GLOBAL(uint16_t, address)
#define G32(address) GP4_GLOBAL(uint32_t, address)

// Segment array and its bounds
#define g_dwTrackSeg_MainFirstSegPtr G32(0x00891504)
#define g_dwTrackSeg_MainLastSegPtr G32(0x00866ecc)
#define g_dwTrackSeg_MainLastSegOffsetFromBase G32(0x00866ec4)
#define g_dwTrackSeg_PitFirstSegPtr G32(0x00891500)
#define g_dwTrackSeg_PitLastSegPtr G32(0x00866ef8)
#define g_pTrackSeg_PitExitJoin G32(0x00866f04)
#define g_wTrack_MainSegLastIndex G16(0x00868558)
#define g_wTrack_PitSegLastIndex G16(0x0086855a)
#define g_wTrack_MainSegLastBlock32Index G16(0x00868556)
#define g_dwPitSeg_FirstPlus4SegPtr G32(0x00868500)
#define g_dwPitSeg_LastMinus4SegPtr G32(0x00868504)

// Joining the end of the segment run just built to its target segment
#define g_dwTrackJoin_FirstSegPtr G32(0x00874b10)
#define g_dwTrackJoin_LastSegPtr G32(0x00874b14)
#define g_dwTrackJoin_BeforeLastSegPtr G32(0x00874b18)
#define g_dwTrackJoin_TargetSegPtr G32(0x00874b1c)
#define g_dwTrackJoin_EndSegPtr G32(0x00874b20)

// Build state
#define g_wTrackSec_Flags G16(0x008705ec)
#define g_wTrackBuild_SegmentCounter G16(0x008705e8)
#define g_wTrackBuild_MainSegCount G16(0x00868570)
#define g_dwTrackBuild_CurSegFlags G32(0x008705f0)
#define g_dwTrackBuild_PendingFeatBits G32(0x008705f4)
#define g_dwTrackBuild_CurFlagsB G32(0x00870630)
#define g_dwTrackBuild_FlagsBChangedBits G32(0x00870634)
#define g_nTrackBuild_PrevHeadingAngle G32(0x00870628)
#define g_nTrackBuild_HeadingAngle G32(0x00870638)
#define g_nTrackBuild_GradientAngle G32(0x0087063c)
#define g_anTrackSeg_TempCentreXYZ_3 GP4_ARRAY(uint32_t, 0x00870640)
#define g_wTrackBuild_CurWidth_Seg60 G16(0x00870608)
#define g_wTrackBuild_CurWidth_Seg62 G16(0x00870604)
#define g_wTrackBuild_CurWidthPlus50 G16(0x0087060a)
#define g_nTrackBuild_RefreshMarkInterval G32(0x00874b0c)
#define g_nTrackBuild_RefreshMarkCountdown G32(0x00874b08)
#define g_bTrackBuild_AbsCoordMode G8(0x00852c38)
#define g_bTrackSpeed_ProcessPitLane G8(0x0086857a)
#define g_bTrack_PitSideSignFlag G8(0x00868582)
#define g_wTrackHdr_FlagsWord0E G16(0x0086855c)
#define g_dwTrackData_AfterMainCmdStreamPtr G32(0x00866edc)
#define g_dwTrackData_AfterCamSectionPtr G32(0x006975e4)
#define g_dwTrackData_PitLaneCmdStreamPtr G32(0x00868510)

// Profile keys
#define g_nTrackProfile_FirstKeyOfPitArray G32(0x00871c7c)
#define g_nTrackProfile_LastKeyIndex G32(0x00871c80)
#define g_apTrackProfileKey_Seg_128 GP4_ARRAY(uint32_t, 0x00875940)

static inline void SetAx(gp4::Regs& c, uint32_t value) {
    c.eax = (c.eax & 0xffff0000u) | (value & 0xffffu);
}

// Runs command 0x41 of the opcode table 0x00531f9c; eax is saved around it.
static inline void RunCommand41(gp4::Regs& c) {
    const uint32_t savedEax = c.eax;
    c.eax = 0x41u;
    gp4::call_regs(0x00531f9c, c);
    c.eax = savedEax;
}

// Every value of the build state gets its start value.
static inline void ResetBuildState(gp4::Regs& c) {
    g_wTrackSec_Flags = 0;
    G32(0x00932440) = 0;
    G8(0x0086856e) = 0x5a;
    G8(0x00852df0) = G8(0x007ad814);
    G16(0x0088f07a) = 1;
    G16(0x0088f07e) = 0xc;
    G16(0x0088f04e) = 1;
    G16(0x0088f052) = 0xc;
    G16(0x008705fa) = 0x10;
    G16(0x008705fc) = 0x10;
    G16(0x0088f396) = 0x10;
    G16(0x0088f39e) = 0x10;
    G16(0x0088f36a) = 0x10;
    G16(0x0088f372) = 0x10;
    G16(0x00870610) = 0;                        // bank angle, step, steps left
    G16(0x00870612) = 0;
    G16(0x00870614) = 0;
    G16(0x008705bc) = 0;

    uint32_t flagsB = 0x73u;
    if ((G32(0x007ad7f8) & 0x400u) == 0u) {
        flagsB |= 0x80u;
    }
    g_dwTrackBuild_CurFlagsB = flagsB | 0x700u;
    g_dwTrackBuild_FlagsBChangedBits = 0;
    g_dwTrackBuild_PendingFeatBits = 0;
    G8(0x0087062f) = 0;
    for (uint32_t i = 0; i < 10u; ++i) {
        GP4_ARRAY(uint16_t, 0x00874a98)[i] = 0;
    }
    c.ebx = 10u;

    G32(0x00871ca4) = 0x00894240u;
    G8(0x00871c78) = 0;
    g_nTrackProfile_LastKeyIndex = 0xffffffffu;
    g_nTrackProfile_FirstKeyOfPitArray = 0;
    G32(0x00871c84) = 0xffffffffu;
    G32(0x00871c88) = 0xffffffffu;
    G32(0x00871c8c) = 0xffffffffu;
    for (uint32_t i = 0; i != 0x80u; ++i) {
        g_apTrackProfileKey_Seg_128[i] = 0x008943a0u;
    }
    G32(0x00874d28) = 0xffffffffu;
    G32(0x00874d2c) = 0xffffffffu;
    G8(0x00868584) = 0;
    G8(0x00868585) = 0;

    for (int i = 7; i >= 0; --i) {
        GP4_ARRAY(uint16_t, 0x006f3da4)[i] = GP4_ARRAY(uint16_t, 0x00875640)[i];
        GP4_ARRAY(uint16_t, 0x006f3d94)[i] = GP4_ARRAY(uint16_t, 0x00875640)[i];
    }
    c.ebx = 0xfffffffeu;

    // Boundary lines: distance, angle, height and a fourth value, start and end, negative then positive side.
    G32(0x00852cac) = 0x14000;
    G32(0x00852cb4) = 0xc0000000u;
    G32(0x00852cbc) = 0x1000;
    G32(0x00852cc4) = 0xc000;
    G32(0x00852c8c) = 0x30000;
    G32(0x00852c94) = 0xa0000000u;
    G32(0x00852c9c) = 0xffffc000u;
    G32(0x00852ca4) = 0x8000;
    G32(0x00852cb0) = 0x14000;
    G32(0x00852cb8) = 0x40000000;
    G32(0x00852cc0) = 0x1000;
    G32(0x00852cc8) = 0xc000;
    G32(0x00852c90) = 0x18000;
    G32(0x00852c98) = 0x20000000;
    G32(0x00852ca0) = 0x4000;
    G32(0x00852ca8) = 0x10000;
    G8(0x0086857e) = 0;
    G8(0x00868580) = 0;
    G8(0x00868554) = 0;
    G8(0x00874b64) = 0;
    G8(0x00874b65) = 0;

    G32(0x009559f0) = G32(0x00961b98);
    c.eax = G32(0x00961b94);
    G32(0x009559f4) = c.eax;
}

// Kerb profiles 0 and 1 (four distances, four heights each), the slots that use them, and the kerb ramps.
static inline void SetDefaultKerbProfiles() {
    G32(0x0087059c) = 0;
    G32(0x008705a0) = 0;
    G32(0x008705a4) = 1;
    G32(0x008705a8) = 1;
    G32(0x00870598) = 2;
    G32(0x00868598) = 0;
    G32(0x0086859c) = 0x6e;
    G32(0x008685a0) = 0x12c;
    G32(0x008685a4) = 0x320;
    G32(0x0086c598) = 0;
    G32(0x0086c59c) = 0x12;
    G32(0x0086c5a0) = 0x1a;
    G32(0x0086c5a4) = 0;
    G32(0x008685a8) = 0;
    G32(0x008685ac) = 0xb2;
    G32(0x008685b0) = 0x164;
    G32(0x008685b4) = 0x358;
    G32(0x0086c5a8) = 0;
    G32(0x0086c5ac) = 0xe;
    G32(0x0086c5b0) = 0x18;
    G32(0x0086c5b4) = 0;
    G16(0x00852c7c) = 0;
    G16(0x00852c7e) = 0x4000;
    G16(0x00852c80) = 0;
    G16(0x00852c82) = 0x4000;
    G16(0x00852c84) = 0xfffe;
    G16(0x00852c86) = 0xfffe;
    G16(0x00852c88) = 0xfffe;
    G16(0x00852c8a) = 0xfffe;
}

// Copies the header at esi into the build state; esi ends behind the header.
static inline void ReadHeader(gp4::Regs& c) {
    const TrackDataHeader_00553f72* header =
        reinterpret_cast<const TrackDataHeader_00553f72*>(static_cast<uintptr_t>(c.esi));

    const uint32_t heading = static_cast<uint32_t>(header->Heading00) << 16;
    g_nTrackBuild_HeadingAngle = heading;
    const uint16_t across = static_cast<uint16_t>(header->Heading00 + 0x4000u);
    G16(0x00871c74) = across;
    G16(0x00871c76) = across;
    g_nTrackBuild_GradientAngle = static_cast<uint32_t>(header->Gradient02) << 16;
    g_anTrackSeg_TempCentreXYZ_3[0] = static_cast<uint32_t>(static_cast<int32_t>(header->StartX04)) << 11;
    g_anTrackSeg_TempCentreXYZ_3[1] = static_cast<uint32_t>(static_cast<int32_t>(header->StartHeight06)) << 8;
    c.eax = static_cast<uint32_t>(static_cast<int32_t>(header->StartZ08)) << 11;
    g_anTrackSeg_TempCentreXYZ_3[2] = c.eax;

    const uint16_t width = header->Width0a;
    g_wTrackBuild_CurWidth_Seg60 = width;
    g_wTrackBuild_CurWidth_Seg62 = width;
    SetAx(c, width + 0x50u);
    g_wTrackBuild_CurWidthPlus50 = static_cast<uint16_t>(c.eax);
    gp4::call_regs(0x0055acf0, c);              // TrackFeatGen_ResetAllStates

    G16(0x007c2eba) = header->PoleSide0c;
    const uint16_t flags = header->Flags0e;
    g_wTrackHdr_FlagsWord0E = flags;
    G16(0x006f6dc0) = flags;
    const uint8_t pitSide = (g_wTrackHdr_FlagsWord0E & 2u) != 0u ? 0x80u : 0u;
    SetAx(c, (flags & 0xff00u) | pitSide);
    g_bTrack_PitSideSignFlag = pitSide;
    G16(0x008705f8) = header->Word10;
    G16(0x0088f5d0) = header->ListCount12;
    c.esi += sizeof(TrackDataHeader_00553f72);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00553f72
// Builds the main track and the pit lane from the track data at esi (behind the file header) and sets up
// everything that depends on the track: resets the build state, reads the header, builds the main segment
// array (0x160-byte records from [0x00891504]) and joins its end to its start, replays the racing line, builds
// the pit lane from its own command stream [0x00868510] three records behind the main segments, joins it to
// the main track, then reads the camera records and derives shading, palettes and the pit marks. More than
// 0x32 blocks of 32 main segments, or a segment array reaching 0x00922060, is an assertion (int3).
// The registers flow from one step to the next; CF is clear on return.
// Test input: a circular track of 257 segments (heading step 0x100) in three sections with the pit joins 0x87 / 0x86,
// a racing line of radius word 5215 (0x145f30 / 0x100), a pit lane of 96 segments with the marks 0x9b, 0x9f, 0x96,
// 0x88, 0x97, 0xa0, 0x9e and one camera record. The three performance-table durations and the reference time step
// are shortened. The lap simulation 0x0040ce15 and the palette builder 0x0051b74c (both pushal/popal, no
// arguments) are stubbed: their memory effects are not run. The int3 paths (track too long) are not exercised.
// (after gp4-decomp's note, deoka31)
void __cdecl InitialiseRaceSession(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    ResetBuildState(c);
    c.ecx = 0x80u;
    gp4::call_regs(0x00559008, c);              // TrackTex_CopyDefaultTexRecords
    SetDefaultKerbProfiles();
    g_nTrackBuild_RefreshMarkInterval = 0x28;
    g_nTrackBuild_RefreshMarkCountdown = g_nTrackBuild_RefreshMarkInterval;
    gp4::call_regs(0x0051b458, c);              // Pal_BuildHsvPaletteFromRampRecords
    G16(0x00934dd8) = 0;
    G16(0x008911f6) = 0x2000;                   // sun azimuth and elevation
    G16(0x008911f8) = 0x2000;
    gp4::call_regs(0x00553f31, c);              // Light_RecalcSunVectorsIfAngleChanged
    G32(0x00965a2c) = 1;
    G32(0x0073d208) = 0;
    for (uint32_t i = 0; i < 0x10u; ++i) {
        GP4_ARRAY(uint16_t, 0x00811aa8)[i] = 0xffff;
    }
    c.edi = 0x00811ac8u;
    c.ecx = 0;

    ReadHeader(c);
    gp4::call_regs(0x0055a4fc, c);              // TrackHdr_ReadList12_ESI
    gp4::call_regs(0x0040cd8b, c);              // TrackCfg_LoadForCurrentTrack

    // Main track
    g_wTrack_MainSegLastIndex = 0;
    g_wTrack_PitSegLastIndex = 0;
    g_bTrackSpeed_ProcessPitLane = 0;
    g_dwTrackBuild_CurSegFlags = 0x703;
    G8(0x0087061b) = 0xaa;
    G8(0x0087061a) = 0x3d;
    G8(0x00870619) = 0x95;
    G8(0x00870618) = 0x88;
    g_nTrackBuild_PrevHeadingAngle = g_nTrackBuild_HeadingAngle;
    g_wTrackBuild_SegmentCounter = 0;
    c.edi = g_dwTrackSeg_MainFirstSegPtr;
    gp4::call_regs(0x005560cc, c);              // TrackBuild_BuildSegmentArray_3Pass
    gp4::call_regs(0x0055753f, c);              // TrackProfile_AddRingClosingKeyCopyOfKey0
    c.eflags |= gp4::flags::CF;
    gp4::call_regs(0x00557587, c);              // TrackProfile_FillNextKeyIndices_CFring
    const uint32_t racingLineStream = c.esi;

    const uint16_t lastIndex = static_cast<uint16_t>(g_wTrackBuild_SegmentCounter - 1u);
    g_wTrack_MainSegLastIndex = lastIndex;
    const uint16_t lastBlock = static_cast<uint16_t>(lastIndex >> 5);
    g_wTrack_MainSegLastBlock32Index = lastBlock;
    SetAx(c, lastBlock);
    if (static_cast<int16_t>(lastBlock) > 0x32) {
        __debugbreak();
    }
    c.edi -= 0x160u;
    if (c.edi >= 0x00922060u) {
        __debugbreak();
    }
    g_dwTrackSeg_MainLastSegPtr = c.edi;
    g_dwTrackJoin_EndSegPtr = c.edi;
    g_dwTrackJoin_LastSegPtr = c.edi;
    g_dwTrackJoin_FirstSegPtr = g_dwTrackSeg_MainFirstSegPtr;
    g_dwTrackJoin_BeforeLastSegPtr = c.edi - 0x160u;
    g_dwTrackJoin_TargetSegPtr = g_dwTrackSeg_MainFirstSegPtr;
    g_dwTrackSeg_MainLastSegOffsetFromBase = g_dwTrackSeg_MainLastSegPtr - 0x008943a0u;
    c.edi = g_dwTrackSeg_MainLastSegPtr + 0x420u;
    g_dwTrackSeg_PitFirstSegPtr = c.edi;
    gp4::call_regs(0x00557dc7, c);              // TrackSeg_CalcLastMainSegHorizLength
    gp4::call_regs(0x00559411, c);              // TrackJoin_CalcClosingErrorEndToTarget
    gp4::call_regs(0x00559560, c);              // TrackJoin_SpreadClosingErrorIfRelativeMode
    gp4::call_regs(0x00559411, c);
    gp4::call_regs(0x005593ae, c);              // TrackJoin_ClearBits80_40BeforeLastAndMarkTarget
    gp4::call_regs(0x0055a889, c);              // TrackSeg20_SpreadSeg16From3C_Forward
    gp4::call_regs(0x0055a91f, c);              // TrackSeg20_SpreadSeg17From3C_Backward
    gp4::call_regs(0x0040afb2, c);              // Timing_PlaceLapAndSplitLines
    gp4::call_regs(0x0055a9b5, c);              // TrackSeg_MarkMainFirstSegNodeFlag92_8
    c.esi = racingLineStream;
    g_dwTrackData_AfterMainCmdStreamPtr = c.esi;
    RunCommand41(c);
    gp4::call_regs(0x0040abc1, c);              // RacingLine_BuildIntoSegments_FromTrackData_ESI
    c.esi = c.eax;
    RunCommand41(c);
    gp4::call_regs(0x0040ce15, c);              // TrackSpeed_PrecomputeAllAtRefTimeStep
    gp4::call_regs(0x0055482b, c);              // TrackSeg_CopyMainRingGuardSegs
    gp4::call_regs(0x0055acf0, c);              // TrackFeatGen_ResetAllStates

    // Pit lane
    g_bTrackSpeed_ProcessPitLane = 1;
    gp4::call_regs(0x005596fd, c);              // PitLane_PrepareBuildFromEntryJoin
    g_wTrackBuild_MainSegCount = g_wTrackBuild_SegmentCounter;
    c.edi = g_dwTrackSeg_PitFirstSegPtr;
    g_wTrackBuild_SegmentCounter = 0;
    c.esi = g_dwTrackData_PitLaneCmdStreamPtr;
    c.eax = g_nTrackProfile_LastKeyIndex + 1u;
    g_nTrackProfile_FirstKeyOfPitArray = c.eax;
    gp4::call_regs(0x005560cc, c);              // TrackBuild_BuildSegmentArray_3Pass
    c.eflags &= ~gp4::flags::CF;
    gp4::call_regs(0x00557587, c);              // TrackProfile_FillNextKeyIndices_CFring
    const uint32_t cameraRecords = c.esi;

    c.edi -= 0x160u;
    if (c.edi >= 0x00922060u) {
        __debugbreak();
    }
    g_dwTrackSeg_PitLastSegPtr = c.edi;
    const uint32_t pitBytes = c.edi - g_dwTrackSeg_PitFirstSegPtr;
    c.ebp = 0x160u;
    c.eax = pitBytes / 0x160u;
    c.edx = pitBytes % 0x160u;
    g_wTrack_PitSegLastIndex = static_cast<uint16_t>(c.eax);
    g_dwTrackJoin_EndSegPtr = c.edi;
    g_dwTrackJoin_LastSegPtr = c.edi;
    g_dwTrackJoin_FirstSegPtr = g_dwTrackSeg_PitFirstSegPtr;
    c.edi -= 0x160u;
    g_dwTrackJoin_BeforeLastSegPtr = c.edi;
    g_dwTrackJoin_TargetSegPtr = g_pTrackSeg_PitExitJoin;
    gp4::call_regs(0x00559411, c);              // TrackJoin_CalcClosingErrorEndToTarget
    gp4::call_regs(0x00559560, c);              // TrackJoin_SpreadClosingErrorIfRelativeMode
    gp4::call_regs(0x00559411, c);
    gp4::call_regs(0x005561d3, c);              // PitLane_SetSeg48SideBitsByZoneAndMarks96_97
    gp4::call_regs(0x00554817, c);              // TrackJoin_CopyTargetSegOverEndSeg
    g_dwTrackJoin_TargetSegPtr = g_dwTrackJoin_EndSegPtr;
    gp4::call_regs(0x005593ae, c);              // TrackJoin_ClearBits80_40BeforeLastAndMarkTarget
    gp4::call_regs(0x005593ef, c);              // PitLane_ClearBits80_40AtFirstSeg
    gp4::call_regs(0x0040ce6e, c);

    g_bTrackBuild_AbsCoordMode = 0xff;
    c.eax = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g_bTrackBuild_AbsCoordMode)));
    gp4::call_regs(0x00408095, c);              // CarWall_SetUseSegLineAnglesFlag_AL
    gp4::call_regs(0x0040b060, c);              // Timing_MarkPitLaneLapLineSegs
    gp4::call_regs(0x0055a9c3, c);              // TrackSeg_MarkPitJunctionNodesFlag92_8
    gp4::call_regs(0x00559571, c);              // PitLane_CopyMainSegBeforeEntryJoinToGuard
    gp4::call_regs(0x00559591, c);              // PitLane_MatchEndSegsToJoinSegs
    gp4::call_regs(0x0055a9f8, c);              // PitLane_CalcMainPerPitSegRatio
    gp4::call_regs(0x005599c3, c);              // PitLink_BuildMainPitSeg44Links
    gp4::call_regs(0x00559c37, c);              // PitLink_FindZoneMainSegsAndMarkPitRoadSegs
    gp4::call_regs(0x0040adc2, c);              // PitLane_MarkPitJoinZoneSegFlags
    gp4::call_regs(0x00559b91, c);              // PitBox_MarkBits8_9AtFirstBoxPlus27Segs
    gp4::call_regs(0x0055aa77, c);              // PitLane_SetBoxAreaFromMarks96_97Clamped
    gp4::call_regs(0x0055aaa6, c);              // PitBox_MarkBoxSegObjectsAndRandomTeamValues
    gp4::call_regs(0x00558cf6, c);              // PitMarks_SetDefaultsForUnreadSegPtrs

    // Cameras, then everything derived from both segment runs
    c.esi = cameraRecords;
    gp4::call_regs(0x0055ab0e, c);              // TrackCam_ParseCameraRecords_ESI
    gp4::call_regs(0x0055acb9, c);              // TrackData_ReadBytes16TwiceToNoReaderTables_ESI
    g_dwTrackData_AfterCamSectionPtr = c.esi;
    gp4::call_regs(0x005560b5, c);              // FlagPost_ClearTable
    G8(0x0066fe38) = 0;
    RunCommand41(c);
    gp4::call_regs(0x00555903, c);              // TrackSeg_CalcBoundaryAndCornerDataAllSegs
    gp4::call_regs(0x00555b28, c);              // TrackSeg_CalcLineAnglesAllSegs
    gp4::call_regs(0x0055652b, c);              // TrackFeat_SelectBits9_8_MainAndPitSegs
    gp4::call_regs(0x005565bf, c);              // TrackFeat_AssertBitPairsExclusive_MainAndPitSegs
    gp4::call_regs(0x005551e9, c);              // TrackShade_PrecalcMainTrackAndPitLane
    RunCommand41(c);
    gp4::call_regs(0x0055482b, c);              // TrackSeg_CopyMainRingGuardSegs
    G8(0x00874b6c) = 0xff;
    G8(0x00874b6d) = 0xff;
    G8(0x00874b6e) = 0xff;
    RunCommand41(c);
    gp4::call_regs(0x0051b74c, c);              // Pal_BuildRgbPaletteAndColourTables
    RunCommand41(c);
    G8(0x0066d88d) = 0;
    gp4::call_regs(0x0051efa6, c);              // StartLights_SetLampTexturesByLitCount
    gp4::call_regs(0x00550dbf, c);              // PitLine_CalcZoneEndPoints_NoReader
    gp4::call_regs(0x005547e6, c);              // PitLane_MarkApproachSegsBeforePitEntry
    gp4::call_regs(0x0055b806, c);              // TrackTex_CalcTileRepeatBits_AllSegs
    g_dwPitSeg_FirstPlus4SegPtr = g_dwTrackSeg_PitFirstSegPtr + 0x580u;
    c.eax = g_dwTrackSeg_PitLastSegPtr - 0x580u;
    g_dwPitSeg_LastMinus4SegPtr = c.eax;
    gp4::cdecl_<0x004bcb50, void>();            // D3D_DesignateDryTrackAreas, between pushal and popal
    gp4::call_regs(0x0040cdc3, c);              // TrackCfg_ApplySegDataAfterTrackBuild

    c.eflags &= ~gp4::flags::CF;
    *r = c;
}
GP4_IMPL(0x00553f72, InitialiseRaceSession, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32, esi:ptr[0x40]:bytes) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf); model=0x531f9c+0x55acf0+0x559008+0x51b458+0x553f31+0x55a4fc+0x40cd8b+0x5560cc+0x55753f+0x557587+0x557dc7+0x559411+0x559560+0x5593ae+0x55a889+0x55a91f+0x40afb2+0x55a9b5+0x40abc1+0x40ce15+0x55482b+0x5596fd+0x5561d3+0x554817+0x5593ef+0x40ce6e+0x408095+0x40b060+0x55a9c3+0x559571+0x559591+0x55a9f8+0x5599c3+0x559c37+0x40adc2+0x559b91+0x55aa77+0x55aaa6+0x558cf6+0x55ab0e+0x55acb9+0x5560b5+0x555903+0x555b28+0x55652b+0x5565bf+0x5551e9+0x51b74c+0x51efa6+0x550dbf+0x5547e6+0x55b806+0x4bcb50+0x40cdc3; gfields={0x00891504:u32{=0x8943a0}, 0x007ad7f8:u32{=0,0x400,0xffffffff}, 0x007ad814:u8, 0x00868510:u32, 0x00866f04:u32, 0x00871c80:u32[0..100], 0x00961b94:u32, 0x00961b98:u32, 0x00875640*8/2:u16}")
