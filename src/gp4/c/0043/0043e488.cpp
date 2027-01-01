#include <gp4/gp4.h>

enum { kSegmentSize = 0x160, kOne = 0x4000, kFirstSegments = 0x2c0, kExtraSegments = 100 };
static const uint32_t kReferenceCar = 0x0066fef0;  // carDynamicDataArray
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_MainLastSegOffsetFromBase GP4_GLOBAL(uint32_t, 0x00866ec4)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_nRefLap_YawUse GP4_GLOBAL(int32_t, 0x006040d8)
#define g_nRefLap_PrevYawUse GP4_GLOBAL(int32_t, 0x006040dc)
#define g_nRefLap_Speed GP4_GLOBAL(int32_t, 0x006040e0)
#define g_nRefLap_PrevSpeed GP4_GLOBAL(int32_t, 0x006040e4)
#define g_nRefLap_SegFrac GP4_GLOBAL(int32_t, 0x006040e8)
#define g_nRefLap_PrevSegFrac GP4_GLOBAL(int32_t, 0x006040ec)
#define g_dwRefLap_SegPtr GP4_GLOBAL(uint32_t, 0x006040f0)
#define g_dwRefLap_PrevSegPtr GP4_GLOBAL(uint32_t, 0x006040f4)
#define g_nRefLap_Throttle GP4_GLOBAL(int32_t, 0x006040f8)
#define g_nRefLap_PrevThrottle GP4_GLOBAL(int32_t, 0x006040fc)
#define g_nRefLap_Brake GP4_GLOBAL(int32_t, 0x00604100)
#define g_nRefLap_PrevBrake GP4_GLOBAL(int32_t, 0x00604104)
#define g_nRefLap_SegsDone GP4_GLOBAL(int32_t, 0x00604108)

// The segment after this one: the main track is a ring, the pit lane stays at its last segment.
static uint32_t NextSegment(uint32_t segment)
{
    segment += kSegmentSize;
    if (segment < g_dwTrackSeg_MainLastSegPtr) return segment;
    if (segment < g_dwTrackSeg_PitFirstSegPtr) return segment - g_dwTrackSeg_MainLastSegOffsetFromBase;
    if (segment < g_dwTrackSeg_PitLastSegPtr) return segment;
    return g_dwTrackSeg_PitLastSegPtr - kSegmentSize;
}

static int32_t Between(int32_t from, int32_t to, int32_t part)
{
    return static_cast<int32_t>((static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(to) - static_cast<uint32_t>(from))) * part) >> 14) + from;
}

// Drives the reference car round the main track once and notes yaw, speed and throttle or brake for every segment.
// FUNCTION: GP4 0x0043e488
void __cdecl RefLap_DriveMainLapAndRecordSegs(gp4::Regs* caller)  // keeps every register
{
    GP4_GLOBAL(uint8_t, 0x00622426) = 0;      // g_bCarPerfTab_UseHeavyVariant
    GP4_GLOBAL(uint32_t, 0x00622434) = 20;    // g_nCornerSpeed_MaxIterations
    const uint32_t start = g_dwTrackSeg_MainFirstSegPtr + kFirstSegments;
    GP4_GLOBAL(uint32_t, 0x0066d820) = 0;     // playerDynamicData
    gp4::Regs r = *caller;
    r.esi = kReferenceCar;
    r.edi = start;
    gp4::call_regs(0x00409162, r);  // Car_ClearAndSetDefaults
    r.ecx = 0;
    r.eax = GP4_FIELD(int16_t, start, 0x16);
    r.edx = GP4_FIELD(int16_t, start, 0x18);
    gp4::call_regs(0x004094e3, r);  // Car_PlaceOnSegAndInitTrackState_ESI_EDI
    gp4::call_regs(0x0044109d, r);  // CarPerfTab_PrepareRefCar0_RetESI
    const uint32_t car = r.esi;
    GP4_FIELD(uint32_t, car, 0x1a0) = kOne;
    GP4_FIELD(uint16_t, car, 0x62) = 12000;
    GP4_FIELD(uint16_t, car, 0xa0) = kOne;
    GP4_FIELD(uint16_t, car, 0x72) = 1;
    GP4_FIELD(uint8_t, car, 0x7b) |= 2;
    GP4_FIELD(uint8_t, car, 0xfe) |= 0x20;
    GP4_FIELD(uint8_t, car, 0xce) &= 0xfe;
    GP4_FIELD(uint32_t, car, 0x1b8) = GP4_FIELD(uint32_t, car, 0x1c);
    g_dwRefLap_PrevSegPtr = GP4_FIELD(uint32_t, car, 0x1c);
    g_nRefLap_PrevYawUse = 0;
    g_nRefLap_PrevSpeed = 0;
    g_nRefLap_PrevSegFrac = 0;
    g_nRefLap_PrevThrottle = 0;
    g_nRefLap_PrevBrake = 0;
    g_nRefLap_SegsDone = 0;
    do {
        uint32_t reached;
        do {
            r.esi = car;
            gp4::call_regs(0x0043e26c, r);  // RefLap_StepCarOnRacingLine_ESI
            g_nRefLap_SegFrac = GP4_FIELD(int16_t, car, 0x66);
            g_nRefLap_Speed = GP4_FIELD(int16_t, car, 0x9a);
            g_nRefLap_Throttle = GP4_FIELD(int16_t, car, 0xee);
            g_nRefLap_Brake = GP4_FIELD(int16_t, car, 0x24a);
            int32_t divisor = GP4_FIELD(int32_t, car, 0x284);
            if (divisor == 0) divisor = 1;
            int32_t remainder;
            g_nRefLap_YawUse = gp4::idiv64(static_cast<int64_t>(GP4_FIELD(int32_t, car, 0xac)) << 14, divisor, &remainder);
            reached = GP4_FIELD(uint32_t, car, 0x1c);
            g_dwRefLap_SegPtr = reached;
        } while (reached == g_dwRefLap_PrevSegPtr);

        int32_t passed = 0;
        uint32_t segment = g_dwRefLap_PrevSegPtr;
        do {
            segment = NextSegment(segment);
            passed++;
        } while (segment != reached);
        g_nRefLap_SegsDone += passed;

        int32_t distance = passed * kOne + g_nRefLap_SegFrac;
        if (g_nRefLap_PrevSegFrac != 0) distance += kOne - g_nRefLap_PrevSegFrac;
        segment = g_dwRefLap_PrevSegPtr;
        for (int32_t i = 0; i < passed; i++) {
            int32_t along = i * kOne;
            if (g_nRefLap_PrevSegFrac != 0) along += kOne - g_nRefLap_PrevSegFrac;
            const int32_t part = static_cast<int32_t>(static_cast<uint32_t>(along) << 14) / distance;
            GP4_FIELD(int16_t, segment, 0xcc) = static_cast<int16_t>(Between(g_nRefLap_PrevYawUse, g_nRefLap_YawUse, part));
            GP4_FIELD(int16_t, segment, 0xca) = static_cast<int16_t>(Between(g_nRefLap_PrevSpeed, g_nRefLap_Speed, part));
            const int32_t throttle = Between(g_nRefLap_PrevThrottle, g_nRefLap_Throttle, part);
            const int32_t brake = Between(g_nRefLap_PrevBrake, g_nRefLap_Brake, part);
            GP4_FIELD(int16_t, segment, 0xce) = static_cast<int16_t>(throttle);
            if (brake != 0) GP4_FIELD(int16_t, segment, 0xce) = static_cast<int16_t>(-brake);
            segment = NextSegment(segment);
        }
        g_nRefLap_PrevYawUse = g_nRefLap_YawUse;
        g_nRefLap_PrevSpeed = g_nRefLap_Speed;
        g_nRefLap_PrevSegFrac = g_nRefLap_SegFrac;
        g_dwRefLap_PrevSegPtr = g_dwRefLap_SegPtr;
        g_nRefLap_PrevThrottle = g_nRefLap_Throttle;
        g_nRefLap_PrevBrake = g_nRefLap_Brake;
    } while (GP4_GLOBAL(uint16_t, 0x00868558) + kExtraSegments >= g_nRefLap_SegsDone);  // g_wTrack_MainSegLastIndex
    gp4::call_regs(0x0043e8bc, r);  // RefLap_CalcLineMarkLevels_Main
}
GP4_IMPL(0x0043e488, RefLap_DriveMainLapAndRecordSegs, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); gfields={0x0066d820:u32{=0,1,1,1}, 0x00891504:u32{=0x8943a0}, 0x00866ecc:u32{=0x89ef80}, 0x00866ec4:u32{=0x6e0}, 0x00891500:u32{=0x89f0e0}, 0x00866ef8:u32{=0x89ef80}, 0x00868558:u16[0..19], 0x0066ff0c:u32{=0x89e8a0,0x89ea00,0x89eb60,0x89ecc0,0x89ee20}, 0x00894676:u32}; corr={0x0066ff0c:const_if_zero[0x0066d820,8995744], 0x00891500:const_if_zero[0x0066d820,8995744], 0x00866ecc:const_if_zero[0x0066d820,8995744]}; model=0x409162+0x4094e3+0x44109d+0x43e26c+0x43e8bc")
